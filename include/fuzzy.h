#ifndef FUZZY_H
#define FUZZY_H

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------------- */
/* Funções de pertinência e operadores                                       */
/* ------------------------------------------------------------------------- */
float triangulo(float a, float b, float c, float x);
float trapezio(float a, float b, float x);
float trapezio_invertido(float a, float b, float x);
float minimo(float a, float b);
float maximo(float a, float b);

/* ------------------------------------------------------------------------- */
/* Conjuntos de saída (velocidade de cada roda)                              */
/* ------------------------------------------------------------------------- */
float saida_parado(float a, float v);
float saida_lento(float a, float b, float v);
float saida_normal(float a, float b, float c, float v);
float saida_rapido(float b, float c, float v);

/* conjunto: 0 = lento, 1 = normal, 2 = rápido, 3 = parado */
float saida(int conjunto, float a, float b, float c, float v);

/* ------------------------------------------------------------------------- */
/* Conjuntos do ângulo do obstáculo (entrada)                                */
/*   conjunto: 0 = esquerda, 1 = meio, 2 = direita                           */
/*   ang em graus; negativo = esquerda, positivo = direita                   */
/* ------------------------------------------------------------------------- */
float pertinencia_angulo(int conjunto, float ang);

/* ------------------------------------------------------------------------- */
/* Sistema fuzzy                                                             */
/* ------------------------------------------------------------------------- */

/* Velocidades de referência das rodas (mesma unidade das entradas, m/s) */
typedef struct {
    float esquerda;
    float direita;
} saida_fuzzy_t;

/*
 * a, b, c    : conjuntos de velocidade (lento / normal / rápido), vale para
 *              as duas rodas (entrada) e para as saídas
 * d, e, f    : conjuntos de distância (perto / médio / longe)
 * dx         : passo da defuzzyficação (mesma unidade da velocidade)
 * v_esq      : velocidade atual da roda esquerda (encoder)
 * v_dir      : velocidade atual da roda direita (encoder)
 * dist       : distância do obstáculo (LiDAR)
 * angulo     : ângulo do obstáculo em graus (LiDAR), negativo = esquerda
 *
 * Retorna a velocidade de referência de cada roda.
 */
saida_fuzzy_t fuzzy(float a, float b, float c, float d, float e, float f,
                    float dx,
                    float v_esq, float v_dir, float dist, float angulo);

/* ------------------------------------------------------------------------- */
/* Extração do obstáculo a partir de um LaserScan                            */
/* ------------------------------------------------------------------------- */

typedef struct {
    float distancia;   /* distância do ponto mais próximo (ou dist_livre) */
    float angulo;      /* ângulo em graus, convenção do fuzzy (esq. < 0)  */
    int   valido;      /* 1 = há obstáculo no setor; 0 = caminho livre    */
} obstaculo_t;

/*
 * Procura o ponto mais próximo dentro do setor frontal [-setor, +setor].
 *
 * ranges, n          : vetor de distâncias do LaserScan (m) e quantidade
 * angle_min, angle_inc: ângulo do 1º ponto e incremento (rad, padrão ROS)
 * range_min/max      : limites válidos do sensor (m)
 * sinal              : -1 converte "ROS (anti-horário +)" para "fuzzy
 *                      (direita +)"; use +1 se o scan já vier no sentido
 *                      horário
 * offset_graus       : correção de montagem do LiDAR (graus)
 * setor_graus        : metade da abertura frontal considerada
 * dist_livre         : distância devolvida quando não há obstáculo
 */
obstaculo_t lidar_obstaculo(const float *ranges, int n,
                            float angle_min, float angle_inc,
                            float range_min, float range_max,
                            float sinal, float offset_graus,
                            float setor_graus, float dist_livre);

#ifdef __cplusplus
}
#endif

#endif