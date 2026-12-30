#include <M5Unified.h>

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    delay(600);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 20);
    M5.Display.println("StickS3 Starter OK");
    Serial.printf("Booted | Heap=%u | PSRAM=%u\n", ESP.getFreeHeap(), ESP.getFreePsram());
}

void loop() {
    M5.update();
    delay(20);
}
