//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_SIGNER_H
#define CONFIGURABLECODEC_SIGNER_H


class Signer {
public:
    virtual ~Signer() = default;

    virtual vector<uint8_t> sign(vector<uint8_t> data);

    virtual bool *check_signature(vector<uint8_t> signature, vector<uint8_t> data);
};


#endif //CONFIGURABLECODEC_SIGNER_H
