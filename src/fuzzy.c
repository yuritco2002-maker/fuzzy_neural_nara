#include <math.h>
#include "fuzzy.h"

/* O triângulo de esquerda/direita vale 0 em exatamente -90/+90 graus,
   então o ângulo é limitado um pouco antes disso. */
#define ANG_LIMITE 89.9f
#define GRAUS_POR_RAD 57.2957795f

/* Evita laço longo demais na defuzzyficação se dx for muito pequeno */
#define MAX_AMOSTRAS 1000

/* Índices dos conjuntos */
enum { LENTO = 0, NORMAL = 1, RAPIDO = 2, PARADO = 3 };   /* velocidade */
enum { PERTO = 0, MEDIO = 1, LONGE = 2 };                 /* distância  */
enum { ESQUERDA = 0, MEIO = 1, DIREITA = 2 };             /* ângulo     */

typedef struct {
    int motor_esq;
    int motor_dir;
    int distancia;
    int angulo;
    int saida_esq;
    int saida_dir;
} regra_t;

#define N_REGRAS 27

/* Tabela de regras:
   motor esq., motor dir., distância, ângulo -> saída esq., saída dir. */
static const regra_t regras[N_REGRAS] = {
    /* Lento | Lento */
    {LENTO,  LENTO,  PERTO, DIREITA,  PARADO, LENTO },
    {LENTO,  LENTO,  PERTO, MEIO,     PARADO, PARADO},
    {LENTO,  LENTO,  PERTO, ESQUERDA, LENTO,  PARADO},
    {LENTO,  LENTO,  MEDIO, DIREITA,  LENTO,  NORMAL},
    {LENTO,  LENTO,  MEDIO, MEIO,     LENTO,  LENTO },
    {LENTO,  LENTO,  MEDIO, ESQUERDA, NORMAL, LENTO },
    {LENTO,  LENTO,  LONGE, DIREITA,  NORMAL, RAPIDO},
    {LENTO,  LENTO,  LONGE, MEIO,     NORMAL, NORMAL},
    {LENTO,  LENTO,  LONGE, ESQUERDA, RAPIDO, NORMAL},
    /* Normal | Normal */
    {NORMAL, NORMAL, MEDIO, DIREITA,  LENTO,  NORMAL},
    {NORMAL, NORMAL, MEDIO, MEIO,     LENTO,  LENTO },
    {NORMAL, NORMAL, MEDIO, ESQUERDA, NORMAL, LENTO },
    {NORMAL, NORMAL, PERTO, DIREITA,  PARADO, LENTO },
    {NORMAL, NORMAL, PERTO, MEIO,     PARADO, PARADO},
    {NORMAL, NORMAL, PERTO, ESQUERDA, LENTO,  PARADO},
    {NORMAL, NORMAL, LONGE, DIREITA,  NORMAL, RAPIDO},
    {NORMAL, NORMAL, LONGE, MEIO,     NORMAL, NORMAL},
    {NORMAL, NORMAL, LONGE, ESQUERDA, RAPIDO, NORMAL},
    /* Rápido | Rápido */
    {RAPIDO, RAPIDO, LONGE, DIREITA,  NORMAL, RAPIDO},
    {RAPIDO, RAPIDO, LONGE, MEIO,     RAPIDO, RAPIDO},
    {RAPIDO, RAPIDO, LONGE, ESQUERDA, RAPIDO, NORMAL},
    {RAPIDO, RAPIDO, MEDIO, DIREITA,  LENTO,  NORMAL},
    {RAPIDO, RAPIDO, MEDIO, MEIO,     NORMAL, NORMAL},
    {RAPIDO, RAPIDO, MEDIO, ESQUERDA, NORMAL, LENTO },
    {RAPIDO, RAPIDO, PERTO, DIREITA,  PARADO, LENTO },
    {RAPIDO, RAPIDO, PERTO, MEIO,     PARADO, PARADO},
    {RAPIDO, RAPIDO, PERTO, ESQUERDA, LENTO,  PARADO}
};

/* ------------------------------------------------------------------------- */
/* Funções de pertinência e operadores                                       */
/* ------------------------------------------------------------------------- */

float triangulo(float a, float b, float c, float x) {

    if (x <= a || x >= c) {
        return 0.0;

    } else if (x == b) {
        return 1.0;

    } else if (x < b) {
        return (x - a) / (b - a);

    } else {
        return (c - x) / (c - b);
    }
}

float trapezio(float a, float b, float x){
    if (x >= b) {
        return 0.0;
    } else if (x <= a) {
        return 1.0;
    } else {
        return (b - x)/(b - a);
    }
}

float trapezio_invertido(float a, float b, float x){
    if (x <= a) {
        return 0.0;
    } else if (x >= b) {
        return 1.0;
    } else {
        return (x - a)/(b - a);
    }
}

float minimo(float a, float b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

float maximo(float a, float b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

/* ------------------------------------------------------------------------- */
/* Conjuntos de saída                                                        */
/* ------------------------------------------------------------------------- */

/* "Parado" é um triângulo centrado em 0 (de -a a +a). A defuzzyficação
   considera também a faixa negativa, então, quando só "parado" está ativo,
   o centroide cai exatamente em 0. */
float saida_parado(float a, float v) {
    return triangulo(-a, 0.0f, a, v);
}

float saida_lento(float a, float b, float v) {
    return trapezio(a, b, v);
}

float saida_normal(float a, float b, float c, float v) {
    return triangulo(a, b, c, v);
}

float saida_rapido(float b, float c, float v) {
    return trapezio_invertido(b, c, v);
}

float saida(int conjunto, float a, float b, float c, float v){
    if (conjunto == PARADO) {
        return saida_parado(a, v);
    }

    /* Lento / normal / rápido não existem para velocidade negativa */
    if (v < 0.0f) {
        return 0.0f;
    }

    if (conjunto == LENTO) {
        return saida_lento(a, b, v);

    } else if (conjunto == NORMAL) {
        return saida_normal(a, b, c, v);

    } else {
        return saida_rapido(b, c, v);
    }
}

/* Conjuntos do ângulo:
   esquerda: triângulo -90 a 0, pico em -45
   meio:     triângulo -45 a 45, pico em 0
   direita:  triângulo 0 a 90, pico em 45 */
float pertinencia_angulo(int conjunto, float ang) {
    if (conjunto == ESQUERDA) {
        return triangulo(-90.0f, -45.0f, 0.0f, ang);

    } else if (conjunto == MEIO) {
        return triangulo(-45.0f, 0.0f, 45.0f, ang);

    } else {
        return triangulo(0.0f, 45.0f, 90.0f, ang);
    }
}

/* ------------------------------------------------------------------------- */
/* Defuzzyficação (centroide) de uma roda                                    */
/*   forca[s] = grau de ativação do conjunto de saída s (0..1)               */
/* ------------------------------------------------------------------------- */
static float defuzzifica(const float forca[4], float a, float b, float c, float dx) {
    float inicio = -a;                 /* a faixa negativa só serve ao "parado" */
    float fim = c;

    int n = (dx > 0.0f) ? (int)((fim - inicio) / dx) + 1 : MAX_AMOSTRAS;
    if (n < 2) n = 2;
    if (n > MAX_AMOSTRAS) n = MAX_AMOSTRAS;
    float passo = (fim - inicio) / (float)(n - 1);

    float numerador = 0.0f;
    float denominador = 0.0f;

    for (int i = 0; i < n; i++) {
        float x = inicio + passo * (float)i;
        float agregada = 0.0f;

        for (int s = 0; s < 4; s++) {
            if (forca[s] <= 0.0f) continue;
            agregada = maximo(agregada, minimo(forca[s], saida(s, a, b, c, x)));
        }

        numerador += x * agregada;
        denominador += agregada;
    }

    /* Nenhuma regra ativa -> roda parada (condição segura) */
    if (denominador <= 0.0f) {
        return 0.0f;
    }

    float v = numerador / denominador;
    if (v < 0.0f) v = 0.0f;
    if (v > c) v = c;
    return v;
}

/* ------------------------------------------------------------------------- */
/* Sistema fuzzy                                                             */
/* ------------------------------------------------------------------------- */
saida_fuzzy_t fuzzy(float a, float b, float c, float d, float e, float f,
                    float dx,
                    float v_esq, float v_dir, float dist, float angulo) {

    if (angulo >  ANG_LIMITE) angulo =  ANG_LIMITE;
    if (angulo < -ANG_LIMITE) angulo = -ANG_LIMITE;

    /* ---------- Fuzzyficação ---------- */
    float motor_esq[3] = {
        trapezio(a, b, v_esq),
        triangulo(a, b, c, v_esq),
        trapezio_invertido(b, c, v_esq)
    };
    float motor_dir[3] = {
        trapezio(a, b, v_dir),
        triangulo(a, b, c, v_dir),
        trapezio_invertido(b, c, v_dir)
    };
    float distancia[3] = {
        trapezio(d, e, dist),
        triangulo(d, e, f, dist),
        trapezio_invertido(e, f, dist)
    };
    float ang_in[3] = {
        pertinencia_angulo(ESQUERDA, angulo),
        pertinencia_angulo(MEIO,     angulo),
        pertinencia_angulo(DIREITA,  angulo)
    };

    /* ---------- Inferência ----------
       Força de cada regra = mínimo dos antecedentes. Regras com o mesmo
       conjunto de saída são combinadas com máximo, o que equivale a
       agregar todas as regras e é bem mais barato para a defuzzyficação. */
    float forca_esq[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float forca_dir[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    for (int r = 0; r < N_REGRAS; r++) {
        float alfa = minimo(
            minimo(motor_esq[regras[r].motor_esq], motor_dir[regras[r].motor_dir]),
            minimo(distancia[regras[r].distancia], ang_in[regras[r].angulo])
        );

        forca_esq[regras[r].saida_esq] = maximo(forca_esq[regras[r].saida_esq], alfa);
        forca_dir[regras[r].saida_dir] = maximo(forca_dir[regras[r].saida_dir], alfa);
    }

    /* ---------- Defuzzyficação ---------- */
    saida_fuzzy_t s;
    s.esquerda = defuzzifica(forca_esq, a, b, c, dx);
    s.direita  = defuzzifica(forca_dir, a, b, c, dx);
    return s;
}

/* ------------------------------------------------------------------------- */
/* Extração do obstáculo a partir do LaserScan                               */
/* ------------------------------------------------------------------------- */
obstaculo_t lidar_obstaculo(const float *ranges, int n,
                            float angle_min, float angle_inc,
                            float range_min, float range_max,
                            float sinal, float offset_graus,
                            float setor_graus, float dist_livre) {

    obstaculo_t o;
    o.distancia = dist_livre;
    o.angulo = 0.0f;
    o.valido = 0;

    /* Se a mensagem não trouxer limites coerentes, só descarta inf/NaN/<=0 */
    int usa_limites = (range_max > range_min);

    for (int i = 0; i < n; i++) {
        float r = ranges[i];

        if (!isfinite(r) || r <= 0.0f) continue;
        if (usa_limites && (r < range_min || r > range_max)) continue;

        float ang = sinal * (angle_min + angle_inc * (float)i) * GRAUS_POR_RAD
                    + offset_graus;
        while (ang >  180.0f) ang -= 360.0f;
        while (ang < -180.0f) ang += 360.0f;

        if (fabsf(ang) > setor_graus) continue;

        if (!o.valido || r < o.distancia) {
            o.distancia = r;
            o.angulo = ang;
            o.valido = 1;
        }
    }

    return o;
}