//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_TRANSMITTER_H
#define CONFIGURABLECODEC_TRANSMITTER_H
#include <functional>


class Transmitter {
public:
    virtual ~Transmitter();

    virtual void send(vector<uint8_t> packets);

    virtual void listen(function<vector<uint8_t> ()> consumer);
};


#endif //CONFIGURABLECODEC_TRANSMITTER_H
