//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_ENCRYPTER_H
#define CONFIGURABLECODEC_ENCRYPTER_H
#include <cstdint>

using namespace std;

class Cipher {
public:
    virtual ~Cipher() = default;

    virtual vector<uint8_t> encrypt(vector<uint8_t> data);

    virtual vector<uint8_t> decrypt(vector<uint8_t> data);
};


#endif //CONFIGURABLECODEC_ENCRYPTER_H
