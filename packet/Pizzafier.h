//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_PIZZAFIER_H
#define CONFIGURABLECODEC_PIZZAFIER_H


class Pizzafier {
public:
    virtual ~Pizzafier();

    virtual u_int16_t count_potential_slices(std::byte *data);

    virtual std::byte **write_slices(std::byte *data);

    virtual std::byte *write_header(std::byte **packets, std::byte *signature);
};


#endif //CONFIGURABLECODEC_PIZZAFIER_H
