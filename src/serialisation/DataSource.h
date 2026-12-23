//
// Created by luka on 22/12/26.
//

#ifndef CONFIGURABLECODEC_DATASOURCE_H
#define CONFIGURABLECODEC_DATASOURCE_H

#include "Serialisation.h"

template <typename T>

class DataSource : public Serialisation {
    vector<T> data;

public:
    explicit DataSource(vector<T> data) {
        this->data = data;
    }

    vector<T> getData() {
        return data;
    }

    void setData(vector<T> newData) {
        this->data = newData;
    }
};


#endif //CONFIGURABLECODEC_DATASOURCE_H