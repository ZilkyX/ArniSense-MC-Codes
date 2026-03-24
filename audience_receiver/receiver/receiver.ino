#include "Receiver.h"

Receiver receiver;

void setup() {
    receiver.begin();

    receiver.setCallback([](const Data& pkt) {
    });
}

void loop() {
}
