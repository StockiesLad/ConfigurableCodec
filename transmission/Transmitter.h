//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_TRANSMITTER_H
#define CONFIGURABLECODEC_TRANSMITTER_H
#include <functional>


class Transmitter {
public:
    virtual ~Transmitter();

    virtual void send(std::byte *packets);

    virtual void listen(std::function<std::byte *()> consumer);
};


#endif //CONFIGURABLECODEC_TRANSMITTER_H
