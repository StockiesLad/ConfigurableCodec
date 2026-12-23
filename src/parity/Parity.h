//
// Created by luka on 21/12/26.
//

#ifndef CONFIGURABLECODEC_ERRORCONTROLLER_H
#define CONFIGURABLECODEC_ERRORCONTROLLER_H
#include <cstdint>
#include <vector>

using namespace std;

class Parity {
public:
    virtual ~Parity() = default;

    virtual vector<uint8_t> add_parity(vector<uint8_t> data);

    // Only returns false if there are unfixable errors.
    virtual bool check_parity(vector<uint8_t> data);

    virtual vector<uint8_t> remove_parity(vector<uint8_t> data);
};


#endif //CONFIGURABLECODEC_ERRORCONTROLLER_H