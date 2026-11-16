#ifndef FUZZY_H
#define FUZZY_H

float triangulo(float a, float b, float c, float x);
float trapezio(float a, float b, float x);
float trapezio_invertido(float a, float b, float x);
float minimo(float a, float b);
float maximo(float a, float b);

/* Conjuntos de saída da velocidade */
float saida_lento(float a, float b, float v);
float saida_normal(float a, float b, float c, float v);
float saida_rapido(float a, float b, float v);
float saida_parado(float a, float v);
float saida(int conjunto, float a, float b, float c, float v);

/* Conjuntos de saída do ângulo: 0 = esquerda, 1 = meio, 2 = direita */
float saida_angulo(int conjunto, float ang);

/*
 * a, b, c      : parâmetros dos conjuntos de velocidade (lento/normal/rápido)
 * d, e, f      : parâmetros dos conjuntos de distância (perto/médio/longe)
 * dx           : incremento da defuzzificação da velocidade
 * dx_ang       : incremento da defuzzificação do ângulo (graus)
 * v_1, v_2     : velocidades atuais dos motores 1 e 2
 * dist         : distância até o obstáculo
 * angulo       : ângulo do obstáculo (-90 a 90 graus; negativo = esquerda)
 * Retorna uma saida_fuzzy_t com:
 *   velocidade : velocidade de referência
 *   angulo     : ângulo de desvio em graus (negativo = esquerda)
 */
typedef struct {
    float velocidade;
    float angulo;
} saida_fuzzy_t;

saida_fuzzy_t fuzzy(float a, float b, float c, float d, float e, float f,
                    float dx, float dx_ang,
                    float v_1, float v_2, float dist, float angulo);

#endif