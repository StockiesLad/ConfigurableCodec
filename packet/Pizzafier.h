//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_PIZZAFIER_H
#define CONFIGURABLECODEC_PIZZAFIER_H


class Pizzafier {
public:
    virtual ~Pizzafier();

    virtual u_int16_t count_potential_slices(vector<uint8_t> data);

    virtual vector<vector<uint8_t>> write_slices(vector<uint8_t> data);

    virtual vector<uint8_t> write_header(vector<vector<uint8_t>> packets, vector<uint8_t> signature);

    virtual bool check_integrity(vector<vector<uint8_t>> packets);

    virtual vector<uint8_t> reduce(vector<vector<uint8_t>> packets);

    virtual vector<uint8_t> get_header(vector<vector<uint8_t>> packets);

    virtual vector<uint8_t> get_signature(vector<uint8_t> header);
};


#endif //CONFIGURABLECODEC_PIZZAFIER_H
