//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_ENCRYPTER_H
#define CONFIGURABLECODEC_ENCRYPTER_H


class Encrypter {
public:
    virtual ~Encrypter() = default;

    virtual std::byte *encrypt(std::byte *data);
};


#endif //CONFIGURABLECODEC_ENCRYPTER_H
