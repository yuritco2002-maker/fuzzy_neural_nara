#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "fuzzy.h"

void app_main(void) {
    float a, b, c;        /* velocidade: lento / normal / rápido */
    float d, e, f;        /* distância: perto / médio / longe */
    float dx;             /* incremento da defuzzyficação da velocidade */
    float dx_ang;         /* incremento da defuzzyficação do ângulo */
    float v_1, v_2;       /* velocidades dos motores 1 e 2 */
    float dist;           /* distância do obstáculo */
    float angulo;         /* ângulo do obstáculo (-90 a 90) */

    printf("Primeiro valor da velocidade: \n");
    scanf("%f", &a);
    printf("Segundo valor da velocidade: \n");
    scanf("%f", &b);
    printf("Terceiro valor da velocidade: \n");
    scanf("%f", &c);
    printf("Primeiro valor da distância: \n");
    scanf("%f", &d);
    printf("Segundo valor da distância: \n");
    scanf("%f", &e);
    printf("Terceiro valor da distância: \n");
    scanf("%f", &f);
    printf("Incremento da fuzzyficação da velocidade (dica: use valores de 0 a 0.02): \n");
    scanf("%f", &dx);
    printf("Incremento da fuzzyficação do ângulo em graus (dica: use valores de 0.5 a 2): \n");
    scanf("%f", &dx_ang);
    printf("Setpoint da velocidade do motor 1: \n");
    scanf("%f", &v_1);
    printf("Setpoint da velocidade do motor 2: \n");
    scanf("%f", &v_2);
    printf("Setpoint da distância: \n");
    scanf("%f", &dist);
    printf("Ângulo do obstáculo (-90 a 90 graus, negativo = esquerda): \n");
    scanf("%f", &angulo);

    while (1) {
        saida_fuzzy_t saida = fuzzy(a, b, c, d, e, f, dx, dx_ang,
                                    v_1, v_2, dist, angulo);

        printf("Velocidade de referencia: %.4f km/h\n", saida.velocidade);
        printf("Angulo de desvio: %.2f graus\n", saida.angulo);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}