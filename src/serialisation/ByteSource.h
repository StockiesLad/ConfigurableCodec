//
// Created by luka on 22/12/26.
//

#ifndef CONFIGURABLECODEC_BYTESOURCE_H
#define CONFIGURABLECODEC_BYTESOURCE_H

#include <cstdint>

#include "DataSource.h"

using namespace std;

/**
 *  This doesn't generalise. Data type is just bytes so no serialisation
 *  is actually needed.
 */
class ByteSource : DataSource<uint8_t> {
public:
    explicit ByteSource(const vector<uint8_t>& data)
        : DataSource(data) {}

    vector<uint8_t> serialise() override {
        return getData();
    }

    void deserialise(vector<uint8_t> data) override {
        this->setData(data);
    }
};


#endif //CONFIGURABLECODEC_BYTESOURCE_H