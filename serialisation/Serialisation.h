//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_SERIALISER_H
#define CONFIGURABLECODEC_SERIALISER_H
#include <cstddef>

// Provides the data for a codec. This can be from any source. And of any type.
class Serialisation {
public:
    virtual ~Serialisation() = default;

    virtual std::byte *serialise();

    // The returning data must be sent somewhere else.
    // Nobody knows what data is being serialised/deserialised.
    virtual void *deserialise();

};


#endif //CONFIGURABLECODEC_SERIALISER_H
