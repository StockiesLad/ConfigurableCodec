//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_COMPRESSOR_H
#define CONFIGURABLECODEC_COMPRESSOR_H
#include <algorithm>
#include <vector>


class Compressor {
public:
    virtual ~Compressor() = default;

    std::vector<u_int8_t> data;
    explicit Compressor(const std::vector<u_int8_t> &data) {
        this->data = data;
    }

    virtual std::vector<u_int8_t> compress(const std::vector<u_int8_t> &raw_data);

    virtual std::vector<u_int8_t> decompress(const std::vector<u_int8_t> &raw_data);

    // Measured in Bytes/Symbol
    virtual int64_t calculateEntropy();

    virtual u_long getCurrentSize();
};






#endif //CONFIGURABLECODEC_COMPRESSOR_H
