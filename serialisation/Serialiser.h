//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_SERIALISER_H
#define CONFIGURABLECODEC_SERIALISER_H
#include <cstddef>


class Serialiser {
public:
    virtual ~Serialiser() = default;

    virtual std::byte *serialise();
};


#endif //CONFIGURABLECODEC_SERIALISER_H
