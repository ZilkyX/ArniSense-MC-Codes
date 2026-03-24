#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

// Data packet structure
typedef struct __attribute__((packed)) {
    uint8_t playerID;   
    uint8_t nodeID;       
    uint8_t hitLocation; 
} Data;

class Receiver {
public:
    Receiver();
    void begin();
    void setCallback(void (*cb)(const Data& pkt));

private:
    static Receiver* instance;

    void (*userCallback)(const Data& pkt) = nullptr;

    static void onDataRecvStatic(const esp_now_recv_info *info,
                                 const uint8_t *data,
                                 int len);

    void handleData(const uint8_t *data, int len);
};
