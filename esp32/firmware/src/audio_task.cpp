#include "audio_task.h"
#include <Arduino.h>
#include <driver/i2s.h>
#include "secrets.h"
#include <WiFi.h>
#include <WebSocketsClient.h>

extern WebSocketsClient webSocket;

#define I2S_SAMPLE_RATE   16000
#define I2S_SAMPLE_BITS   16
#define I2S_READ_LEN      1024
#define I2S_CHANNEL       I2S_CHANNEL_MONO

#define I2S_WS_PIN  15
#define I2S_BCK_PIN 14
#define I2S_DATA_PIN 32

void initI2S() {
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = I2S_SAMPLE_RATE,
        .bits_per_sample = (i2s_bits_per_sample_t)I2S_SAMPLE_BITS,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S_MSB,
        .intr_alloc_flags = 0,
        .dma_buf_count = 8,
        .dma_buf_len = 64,
        .use_apll = false
    };
    i2s_pin_config_t pin_config;
    pin_config.bck_io_num = I2S_BCK_PIN;
    pin_config.ws_io_num = I2S_WS_PIN;
    pin_config.data_out_num = -1;
    pin_config.data_in_num = I2S_DATA_PIN;

    i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pin_config);
    i2s_zero_dma_buffer(I2S_NUM_0);
}

static void audioLoop(void *param) {
    size_t bytes_read;
    int16_t i2s_data[I2S_READ_LEN];
    while(true) {
        if(WiFi.isConnected()) {
            i2s_read(I2S_NUM_0, (void*)i2s_data, I2S_READ_LEN * sizeof(int16_t), &bytes_read, portMAX_DELAY);
            webSocket.sendBIN((const uint8_t*)i2s_data, bytes_read);
        }
    }
}

void startAudioTask() {
    xTaskCreatePinnedToCore(audioLoop, "audioLoop", 4096, NULL, 1, NULL, 1);
}
