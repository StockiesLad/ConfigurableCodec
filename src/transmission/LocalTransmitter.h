//
// Created by luka on 23/12/26.
//

#ifndef CONFIGURABLECODEC_LOCALTRANSMITTER_H
#define CONFIGURABLECODEC_LOCALTRANSMITTER_H

#include "Transmitter.h"

class LocalTransmitter : public Transmitter {
public:
    void send(vector<uint8_t> packets) override {
        packet_buffer.insert(packet_buffer.end(), packets.begin(), packets.end());
    }

    void listen() override {

    }
};


#endif //CONFIGURABLECODEC_LOCALTRANSMITTER_H