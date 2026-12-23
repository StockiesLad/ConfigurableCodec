//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_TRANSMITTER_H
#define CONFIGURABLECODEC_TRANSMITTER_H
#include <cstdint>
#include <functional>

using namespace std;

class Transmitter {
public:
    virtual ~Transmitter();

    vector<uint8_t> packet_buffer;

    virtual void send(vector<uint8_t> packets);

    virtual vector<std::uint8_t> collect() {
        vector<uint8_t> packets = packet_buffer;
        packet_buffer.clear();
        return packets;
    }

    virtual void listen();
};


#endif //CONFIGURABLECODEC_TRANSMITTER_H
