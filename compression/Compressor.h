//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_COMPRESSOR_H
#define CONFIGURABLECODEC_COMPRESSOR_H
#include <algorithm>


class Compressor {
public:
    virtual ~Compressor() = default;

    std::byte *data;
    explicit Compressor(std::byte *data) {
        this->data = data;
    }

    virtual std::byte *compress(std::byte *raw_data);

    virtual std::byte *decompress(std::byte *raw_data);


    virtual float *countSymbolProbabilities();

    // Measured in Bits/Symbol
    virtual int64_t calculateEntropy();

    virtual u_long getCurrentSize();
};






#endif //CONFIGURABLECODEC_COMPRESSOR_H
