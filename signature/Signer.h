//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_SIGNER_H
#define CONFIGURABLECODEC_SIGNER_H


class Signer {
public:
    virtual ~Signer() = default;

    virtual std::byte *sign(std::byte *data);

    virtual bool *check_signature(std::byte *signature, std::byte *data);
};


#endif //CONFIGURABLECODEC_SIGNER_H
