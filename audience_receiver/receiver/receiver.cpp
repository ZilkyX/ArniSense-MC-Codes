#include "Receiver.h"

Receiver* Receiver::instance = nullptr;

Receiver::Receiver() {
    instance = this;
}

void Receiver::begin() {
    Serial.begin(115200);
    delay(200);

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    if (esp_now_init() != ESP_OK) {
        return;
    }

    esp_now_register_recv_cb(onDataRecvStatic);

}

void Receiver::setCallback(void (*cb)(const Data& pkt)) {
    userCallback = cb;
}

void Receiver::onDataRecvStatic(const esp_now_recv_info *info,
                                const uint8_t *data,
                                int len) {
    if (instance) {
        instance->handleData(data, len);
    }
}

void Receiver::handleData(const uint8_t *data, int len) {
    if (len != sizeof(Data)) return;

    const Data* pkt =
        reinterpret_cast<const Data*>(data);

    Serial.printf(
        "{\"player\":%d,\"node\":%d,\"location\":%d}\n",
        pkt->playerID,
        pkt->nodeID,
        pkt->hitLocation
    );

    if (userCallback) {
        userCallback(*pkt);
    }
}
