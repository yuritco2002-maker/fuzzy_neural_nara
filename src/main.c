#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "fuzzy.h"

void app_main(void) {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float dx;
    float v_1;
    float v_2;
    float dist;
    printff("Primeiro valor da velocidade: \n");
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
    printf("Incremento da fuzzyficação (dica: use valores de 0 a 0.02): \n");
    scanf("%f", &dx);
    printf("Setpoint da velocidade do motor 1: \n");
    scanf("%f", &v_1);
    printf("Setpoint da velocidade do motor 2: \n");
    scanf("%f", &v_2);
    printf("Setpoint da distância : \n");
    scanf("%f", &dist);

    while(1) {
        float velocidade = fuzzy(a, b, c, d, e, f, dx, v_1, v_2, dist);
        printf("Velocidade de referencia: %.4f km/h\n", &velocidade);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}