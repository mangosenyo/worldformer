#include "camera_task.h"
#include <Arduino.h>
#include "esp_camera.h"
#include "secrets.h"
#include <WiFi.h>
#include <WebSocketsClient.h>

extern WebSocketsClient webSocket;

#define FRAME_INTERVAL_MS 200

static void cameraLoop(void *param) {
    while(true) {
        if(WiFi.isConnected()) {
            camera_fb_t *fb = esp_camera_fb_get();
            if(fb) {
                webSocket.sendBIN((const uint8_t*)fb->buf, fb->len);
                esp_camera_fb_return(fb);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(FRAME_INTERVAL_MS));
    }
}

void initCamera() {
    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sscb_sda = SIOD_GPIO_NUM;
    config.pin_sscb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;

    if(esp_camera_init(&config) != ESP_OK) {
        Serial.println("Camera init failed");
    }
}

void startCameraTask() {
    xTaskCreatePinnedToCore(cameraLoop, "cameraLoop", 4096, NULL, 1, NULL, 0);
}
