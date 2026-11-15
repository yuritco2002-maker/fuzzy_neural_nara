#include <stdio.h>
#include <math.h>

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
    if (conjunto == 0) {
        return saida_lento(a, b, v);

    } else if (conjunto == 1) {
        return saida_normal(a, b, c, v);

    } else if (conjunto == 2) {
        return saida_rapido(a, b, v);
        
    } else {
        return saida_parado(a, v);
    }
}

float fuzzy(float a, float b, float c, float d, float e, float f, float dx, float v_1, float v_2, float dist) {
    float lento_1 = trapezio(a, b, v_1);
    float normal_1 = triangulo(a, b, c, v_1);
    float rapido_1 = trapezio_invertido(b, c, v_1);
    float lento_2 = trapezio(a, b, v_2);
    float normal_2 = triangulo(a, b, c, v_2);
    float rapido_2 = trapezio_invertido(b, c, v_2);
    float perto = trapezio(d, e, dist);
    float medio = triangulo(d, e, f, dist);
    float longe = trapezio_invertido(e, f, dist);
    float x_saida;
    float dx;
    float numerador = 0.0;
    float denominador = 0.0;
    float motor_1[3] = {lento_1, normal_1, rapido_1};
    float motor_2[3] = {lento_2, normal_2, rapido_2};
    float distancia[3] = {perto, medio, longe};
    int consequente[3][3][3] = {
        {
            {0, 0, 0},
            {0, 0, 0},
            {0, 0, 0}
        },
        {
            {0, 0, 1},
            {0, 1, 1},
            {1, 1, 1}
        },
        {
            {0, 1, 1},
            {1, 1, 2},
            {1, 2, 2}
        }
    };
    for (x_saida = 0.0; x_saida <= c; x_saida += dx) {
        float agregada = 0.0;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                for (int k = 0; k < 3; k++) {
    
                    float alfa = minimo(
                        minimo(motor_1[i], motor_2[j]),
                        distancia[k]
                    );
    
                    int conjunto = consequente[k][i][j];
    
                    float ativacao = minimo(
                        alfa,
                        saida(conjunto, a, b, c, x_saida)
                    );
    
                    agregada = maximo(agregada, ativacao);
                }
            }
        }

        numerador += x_saida * agregada * dx;
        denominador += agregada * dx;
    }

    float velocidade_saida = 0.0;
    if (dist <= f) {
        velocidade_saida = 0.0;
    } else if (denominador > 0.0) {
        velocidade_saida = numerador / denominador;
    }
    return velocidade_saida;
}