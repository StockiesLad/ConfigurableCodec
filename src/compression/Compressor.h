//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_COMPRESSOR_H
#define CONFIGURABLECODEC_COMPRESSOR_H
#include <algorithm>
#include <cstdint>
#include <vector>
#include "../test/TestableTransform.h"

using namespace std;

class Compressor : public TestableTransform {
public:
    vector<u_int8_t> data;

    ~Compressor() override = default;

    explicit Compressor(const vector<u_int8_t>& data) {
        this->data = data;
    }

    virtual vector<u_int8_t> compress(const vector<u_int8_t>& raw_data);

    virtual vector<u_int8_t> decompress(const vector<u_int8_t>& raw_data);

    // Measured in Bytes/Symbol
    virtual int64_t calculateEntropy();

    // In bytes
    virtual __uint128_t getCurrentSize();

protected:
    vector<uint8_t> test_opp(const vector<uint8_t>& raw_data) override {
        return compress(raw_data);
    }

    vector<uint8_t> test_opp_inv(const vector<uint8_t>& raw_data) override {
        return decompress(raw_data);
    }
};

#endif //CONFIGURABLECODEC_COMPRESSOR_H
