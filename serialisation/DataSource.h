//
// Created by luka on 22/12/26.
//

#ifndef CONFIGURABLECODEC_DATASOURCE_H
#define CONFIGURABLECODEC_DATASOURCE_H

#include "Serialisation.h"

template <typename T>

class DataSource : public Serialisation {
    T *data = nullptr;

public:
    explicit DataSource(T *data) {
        this->data = data;
    }

    T *getData() {
        return data;
    }

    void setData(T *newData) {
        this->data = newData;
    }
};


#endif //CONFIGURABLECODEC_DATASOURCE_H