/*
 * Configuração física específica do robô.
 *
 * Responsabilidades:
 * - definir a pinagem (GPIOs de motores, sensores, botões, LEDs);
 * - configurar barramentos compartilhados (I2C, SPI, ADC);
 * - inicializar hardware usado por mais de um driver.
 *
 * Não colocar aqui lógica de controle, estratégia de combate nem
 * drivers de sensores/motores (esses implementam as interfaces).
 */
#pragma once

#include <stdint.h>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_err.h"

/* Barramento I2C compartilhado entre ESP32 e TCA9548A. */
#define BOARD_I2C_PORT I2C_NUM_0
#define BOARD_I2C_SDA_GPIO GPIO_NUM_23
#define BOARD_I2C_SCL_GPIO GPIO_NUM_22
#define BOARD_I2C_SPEED_HZ 400000

/* Endereço do multiplexador (A0..A2 em GND) e dos sensores. */
#define BOARD_TCA9548A_ADDR 0x70
#define BOARD_VL53L1X_ADDR 0x29

/* Canais do TCA9548A onde cada VL53L1X está ligado. */
#define BOARD_MUX_CANAL_SENSOR_ESQUERDO 0
#define BOARD_MUX_CANAL_SENSOR_FRONTAL 1
#define BOARD_MUX_CANAL_SENSOR_DIREITO 2

// TODO: Definir as constantes de pinagem (ex.: BOARD_PIN_MOTOR_LEFT_PWM) quando o esquemático for fechado.

/* Inicializa o hardware compartilhado da placa (barramento I2C + TCA9548A). */
esp_err_t board_init(void);

/* Retorna o barramento I2C compartilhado, já criado por board_init(). */
i2c_master_bus_handle_t board_i2c_bus(void);

/* Seleciona um canal (0..7) do TCA9548A. Desliga os demais canais. */
esp_err_t board_mux_selecionar_canal(uint8_t canal);
