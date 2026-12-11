/**
 * @file noblenara_config.h
 * @brief Configuration file for Noblenara Wheelchair Project
 * @details ROS2 Jazzy + micro-ROS on ESP32-WROOM-32
 *
 * Hardware:
 * - ESP32-WROOM-32 DevKit
 * - 2x ZKP3808 Encoders (600 PPR, quadrature = 2400 counts/rev)
 * - MPU6050 IMU
 * - 2x BTS7960 H-Bridge Motor Controllers
 * - Ottobock B400 Wheelchair Base
 */

#ifndef NOBLENARA_CONFIG_H
#define NOBLENARA_CONFIG_H

//=============================================================================
// DIMENSÕES DO ROBÔ - [METROS]
//=============================================================================
#define WHEEL_DIAMETER 0.350
#define WHEEL_RADIUS (WHEEL_DIAMETER / 2.0)
#define WHEEL_LR_DISTANCE 0.51

#define WHEEL_CIRCUMFERENCE (3.14159265359 * WHEEL_DIAMETER)
#define METERS_PER_COUNT (WHEEL_CIRCUMFERENCE / COUNTS_PER_REV)

//=============================================================================
// CONFIGURAÇÕES DO ENCONDER
//=============================================================================
#define ENCODER_LEFT_A 33
#define ENCODER_LEFT_B 32
#define ENCODER_RIGHT_A 34
#define ENCODER_RIGHT_B 35

#define COUNTS_PER_REV 2400
#define ENCODER_PPR 600

//=============================================================================
// CONFIGURAÇÕES DO MOTOR
//=============================================================================
#define PWM_MAX 100
#define PWM_MIN -PWM_MAX

#define MOTOR_LEFT_LPWM 26
#define MOTOR_LEFT_RPWM 25
#define MOTOR_EN 23
#define MOTOR_RIGHT_LPWM 27
#define MOTOR_RIGHT_RPWM 14

#define lK_P 25.0     // P Left
#define lK_I 30.0  // I
#define lK_D 0.0     // D

#define rK_P 25.0     // P Right
#define rK_I 30.0  // I
#define rK_D 0.0     // D

//=============================================================================
// CONFIGURAÇÕES DA BATERIA
//=============================================================================
#define VOLTAGE_RATIO (4.85 * (4.85 / 3.3))
#define VOLTAGE1_PIN 13
#define VOLTAGE2_PIN 12

//=============================================================================
// CONFIGURAÇÕES DO LIDAR (RPLIDAR A2M12) - entrada de distância e ângulo
//=============================================================================
// Alcance do A2M12: 0.2 m a 12 m. Resolução de 0.225° (~1600 pontos/volta).
// O tópico precisa ser reduzido (ex.: 1 ponto a cada 1-3°) para caber no
// micro-ROS: o ESP32 só aceita até LIDAR_MAX_POINTS pontos por scan.
#define LIDAR_TOPIC "/noblenara/closest_obstacle"
#define LIDAR_MAX_POINTS 360
#define LIDAR_FRAME_ID_LEN 32
#define LIDAR_TIMEOUT_MS 500            // sem scan por esse tempo -> cadeira para

// ROS usa ângulo positivo para a ESQUERDA (anti-horário); o fuzzy usa positivo
// para a DIREITA. Por isso o sinal é -1. Se o seu scan já vier no sentido
// horário, troque para 1.0f.
#define LIDAR_ANGLE_SIGN (1.0f)
#define LIDAR_ANGLE_OFFSET_DEG 0.0f     // correção de montagem do LiDAR (graus)
#define LIDAR_SETOR_GRAUS 90.0f         // metade da abertura frontal considerada

//=============================================================================
// CONFIGURAÇÕES DO CONTROLADOR FUZZY
//=============================================================================
// Velocidade das rodas [m/s] (vale para a entrada e para a saída)
//#define FUZZY_VEL_A 0.4f                // lento: pertinência 1 até aqui
//#define FUZZY_VEL_B 0.7f                // normal: pico
//#define FUZZY_VEL_C 1.0f                // rápido: pertinência 1 a partir daqui

#define FUZZY_VEL_A 0.2f                // lento: pertinência 1 até aqui
#define FUZZY_VEL_B 0.5f                // normal: pico
#define FUZZY_VEL_C 1.0f                // rápido: pertinência 1 a partir daqui

// Distância ao obstáculo [m]
//#define FUZZY_DIST_D 3.0f               // perto: pertinência 1 até aqui
//#define FUZZY_DIST_E 5.0f               // médio: pico
//#define FUZZY_DIST_F 7.0f               // longe: pertinência 1 a partir daqui

#define FUZZY_DIST_D 3.0f               // perto: pertinência 1 até aqui
#define FUZZY_DIST_E 6.0f               // médio: pico
#define FUZZY_DIST_F 8.0f               // longe: pertinência 1 a partir daqui
#define FUZZY_DIST_LIVRE 12.0f          // distância usada quando não há obstáculo

#define FUZZY_DX 0.01f                  // passo da defuzzyficação [m/s]

//=============================================================================
// CONFIGURAÇÕES MICRO-ROS
//=============================================================================
// #define MICRO_ROS_AGENT_IP    "192.168.1.100"
#define MICRO_ROS_AGENT_PORT 8888

// Taxas de Publicação (ms)
#define WATCHDOG_PUBLISH_RATE 20
#define BATTERY_PUBLISH_RATE 1000
// Telemetria apos o acionamento dos motores. 20 ms = nominalmente 50 Hz.
#define WHEEL_TELEMETRY_PUBLISH_RATE 20

// ROS2 Topic Names
#define ODOM_TOPIC "/noblenara/odom"
#define IMU_TOPIC "/noblenara/imu/data"
#define CMD_VEL_TOPIC "/noblenara/cmd_vel"
#define BATTERY_TOPIC "/noblenara/battery_status"
#define WHEEL_TELEMETRY_TOPIC "/noblenara/wheel_telemetry"

// ROS2 Service Names
#define SetPID_SERVICE "/noblenara/set_pid"

// Timeout do Robô
#define CMD_TIMEOUT_MS 500

#endif
