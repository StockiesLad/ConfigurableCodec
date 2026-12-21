//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_ENCRYPTER_H
#define CONFIGURABLECODEC_ENCRYPTER_H


class Cipher {
public:
    virtual ~Cipher() = default;

    virtual std::byte *encrypt(std::byte *data);

    virtual std::byte *decrypt(std::byte *data);
};


#endif //CONFIGURABLECODEC_ENCRYPTER_H
