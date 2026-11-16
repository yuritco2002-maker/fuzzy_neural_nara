#include <stdio.h>
#include <math.h>
#include "fuzzy.h"

/* Limite de entrada do ângulo. Os triângulos de esquerda/direita valem 0 em
   exatamente -90/+90, então a entrada é limitada um pouco antes disso. */
#define ANG_LIMITE 89.9f

/* Índices dos conjuntos (a velocidade de saída usa os mesmos de "saida()") */
enum { LENTO = 0, NORMAL = 1, RAPIDO = 2, PARADO = 3 };
enum { PERTO = 0, MEDIO = 1, LONGE = 2 };
enum { ESQUERDA = 0, MEIO = 1, DIREITA = 2 };

typedef struct {
    int motor_1;
    int motor_2;
    int distancia;
    int angulo;
    int vel_saida;
    int ang_saida;
} regra_t;

#define N_REGRAS 27

/* Tabela de regras: motor 1, motor 2, distância, ângulo -> velocidade, ângulo */
static const regra_t regras[N_REGRAS] = {
    /* Lento | Lento */
    {LENTO,  LENTO,  PERTO, DIREITA,   LENTO,  ESQUERDA},
    {LENTO,  LENTO,  PERTO, MEIO,      PARADO, MEIO},
    {LENTO,  LENTO,  PERTO, ESQUERDA,  LENTO,  DIREITA},
    {LENTO,  LENTO,  MEDIO, DIREITA,   NORMAL, ESQUERDA},
    {LENTO,  LENTO,  MEDIO, MEIO,      LENTO,  MEIO},
    {LENTO,  LENTO,  MEDIO, ESQUERDA,  NORMAL, DIREITA},
    {LENTO,  LENTO,  LONGE, DIREITA,   RAPIDO, ESQUERDA},
    {LENTO,  LENTO,  LONGE, MEIO,      NORMAL, MEIO},
    {LENTO,  LENTO,  LONGE, ESQUERDA,  RAPIDO, DIREITA},
    /* Normal | Normal */
    {NORMAL, NORMAL, MEDIO, DIREITA,   NORMAL, ESQUERDA},
    {NORMAL, NORMAL, MEDIO, MEIO,      LENTO,  MEIO},
    {NORMAL, NORMAL, MEDIO, ESQUERDA,  NORMAL, DIREITA},
    {NORMAL, NORMAL, PERTO, DIREITA,   LENTO,  ESQUERDA},
    {NORMAL, NORMAL, PERTO, MEIO,      PARADO, MEIO},
    {NORMAL, NORMAL, PERTO, ESQUERDA,  LENTO,  DIREITA},
    {NORMAL, NORMAL, LONGE, DIREITA,   RAPIDO, ESQUERDA},
    {NORMAL, NORMAL, LONGE, MEIO,      NORMAL, MEIO},
    {NORMAL, NORMAL, LONGE, ESQUERDA,  RAPIDO, DIREITA},
    /* Rápido | Rápido */
    {RAPIDO, RAPIDO, LONGE, DIREITA,   RAPIDO, ESQUERDA},
    {RAPIDO, RAPIDO, LONGE, MEIO,      RAPIDO, MEIO},
    {RAPIDO, RAPIDO, LONGE, ESQUERDA,  RAPIDO, DIREITA},
    {RAPIDO, RAPIDO, MEDIO, DIREITA,   NORMAL, ESQUERDA},
    {RAPIDO, RAPIDO, MEDIO, MEIO,      NORMAL, MEIO},
    {RAPIDO, RAPIDO, MEDIO, ESQUERDA,  NORMAL, DIREITA},
    {RAPIDO, RAPIDO, PERTO, DIREITA,   LENTO,  ESQUERDA},
    {RAPIDO, RAPIDO, PERTO, MEIO,      PARADO, MEIO},
    {RAPIDO, RAPIDO, PERTO, ESQUERDA,  LENTO,  DIREITA}
};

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

float saida_lento(float a, float b, float v) {
    return trapezio(a, b, v);
}

float saida_normal(float a, float b, float c, float v) {
    return triangulo(a, b, c, v);
}

float saida_rapido(float a, float b, float v) {
    return trapezio_invertido(a, b, v);
}

float saida_parado(float a, float v) {
    return trapezio(0, a, v);
}

float saida(int conjunto, float a, float b, float c, float v){
    if (conjunto == LENTO) {
        return saida_lento(a, b, v);

    } else if (conjunto == NORMAL) {
        return saida_normal(a, b, c, v);

    } else if (conjunto == RAPIDO) {
        return saida_rapido(b, c, v);

    } else {
        return saida_parado(a, v);
    }
}

/* Conjuntos do ângulo (usados na entrada e na saída):
   esquerda: triângulo -90 a 0, pico em -45
   meio:     triângulo -45 a 45, pico em 0
   direita:  triângulo 0 a 90, pico em 45 */
float saida_angulo(int conjunto, float ang) {
    if (conjunto == ESQUERDA) {
        return triangulo(-90.0f, -45.0f, 0.0f, ang);

    } else if (conjunto == MEIO) {
        return triangulo(-45.0f, 0.0f, 45.0f, ang);

    } else {
        return triangulo(0.0f, 45.0f, 90.0f, ang);
    }
}

saida_fuzzy_t fuzzy(float a, float b, float c, float d, float e, float f,
                    float dx, float dx_ang,
                    float v_1, float v_2, float dist, float angulo) {

    /* Evita laço infinito se o incremento for inválido */
    if (dx <= 0.0f)     dx = c / 200.0f;
    if (dx_ang <= 0.0f) dx_ang = 1.0f;

    /* Limita o ângulo de entrada */
    if (angulo >  ANG_LIMITE) angulo =  ANG_LIMITE;
    if (angulo < -ANG_LIMITE) angulo = -ANG_LIMITE;

    /* ---------- Fuzzyficação ---------- */
    float motor_1[3] = {
        trapezio(a, b, v_1),
        triangulo(a, b, c, v_1),
        trapezio_invertido(b, c, v_1)
    };
    float motor_2[3] = {
        trapezio(a, b, v_2),
        triangulo(a, b, c, v_2),
        trapezio_invertido(b, c, v_2)
    };
    float distancia[3] = {
        trapezio(d, e, dist),
        triangulo(d, e, f, dist),
        trapezio_invertido(e, f, dist)
    };
    float ang_in[3] = {
        saida_angulo(ESQUERDA, angulo),
        saida_angulo(MEIO,     angulo),
        saida_angulo(DIREITA,  angulo)
    };

    /* ---------- Inferência: força de cada regra (mínimo dos antecedentes) ---------- */
    float alfa[N_REGRAS];
    for (int r = 0; r < N_REGRAS; r++) {
        alfa[r] = minimo(
                      minimo(motor_1[regras[r].motor_1], motor_2[regras[r].motor_2]),
                      minimo(distancia[regras[r].distancia], ang_in[regras[r].angulo])
                  );
    }

    /* ---------- Defuzzyficação da velocidade (centroide) ---------- */
    float num_vel = 0.0f;
    float den_vel = 0.0f;

    for (float x = 0.0f; x <= c; x += dx) {
        float agregada = 0.0f;

        for (int r = 0; r < N_REGRAS; r++) {
            if (alfa[r] <= 0.0f) continue;

            float ativacao = minimo(alfa[r], saida(regras[r].vel_saida, a, b, c, x));
            agregada = maximo(agregada, ativacao);
        }

        num_vel += x * agregada * dx;
        den_vel += agregada * dx;
    }

    /* ---------- Defuzzyficação do ângulo (centroide) ---------- */
    float num_ang = 0.0f;
    float den_ang = 0.0f;

    for (float y = -90.0f; y <= 90.0f; y += dx_ang) {
        float agregada = 0.0f;

        for (int r = 0; r < N_REGRAS; r++) {
            if (alfa[r] <= 0.0f) continue;

            float ativacao = minimo(alfa[r], saida_angulo(regras[r].ang_saida, y));
            agregada = maximo(agregada, ativacao);
        }

        num_ang += y * agregada * dx_ang;
        den_ang += agregada * dx_ang;
    }

    /* ---------- Saídas ---------- */
    float vel = 0.0f;
    float ang = 0.0f;

    /* Parada de emergência: obstáculo dentro da região em que "perto" vale 1 */
    if (dist <= d) {
        vel = 0.0f;
    } else if (den_vel > 0.0f) {
        vel = num_vel / den_vel;
    }

    if (den_ang > 0.0f) {
        ang = num_ang / den_ang;
    }

    saida_fuzzy_t resultado = { vel, ang };
    return resultado;
}
