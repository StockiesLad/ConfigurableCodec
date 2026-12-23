//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_SERIALISER_H
#define CONFIGURABLECODEC_SERIALISER_H
#include <cstdint>
#include <vector>

using namespace std;

// Provides the data for a codec. This can be from any source. And of any type.
class Serialisation {
public:
    virtual ~Serialisation() = default;

    virtual vector<uint8_t> serialise();

    // The returning data must be sent somewhere else.
    // Nobody knows what data is being serialised/deserialised.
    virtual void deserialise(vector<uint8_t>data);

};


#endif //CONFIGURABLECODEC_SERIALISER_H
