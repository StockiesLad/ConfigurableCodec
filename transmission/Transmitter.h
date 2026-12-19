//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_TRANSMITTER_H
#define CONFIGURABLECODEC_TRANSMITTER_H


class Transmitter {
public:
    virtual ~Transmitter();

    virtual void send(std::byte *packets);
};


#endif //CONFIGURABLECODEC_TRANSMITTER_H
