#include <Arduino.h>
#include "camera_task.h"
#include "audio_task.h"
#include "wifi_connect.h"

void setup() {
    Serial.begin(115200);
    connectWiFi();
    initCamera();
    initI2S();
    startCameraTask();
    startAudioTask();
}

void loop() {
    delay(1000);
}
