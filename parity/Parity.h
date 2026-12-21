//
// Created by luka on 21/12/26.
//

#ifndef CONFIGURABLECODEC_ERRORCONTROLLER_H
#define CONFIGURABLECODEC_ERRORCONTROLLER_H
#include <cstddef>


class Parity {
public:
    virtual ~Parity() = default;

    virtual std::byte *add_parity(std::byte *data);

    // Only returns false if there are unfixable errors.
    virtual bool check_parity(std::byte *data);

    virtual std::byte *remove_parity(std::byte *data);
};


#endif //CONFIGURABLECODEC_ERRORCONTROLLER_H