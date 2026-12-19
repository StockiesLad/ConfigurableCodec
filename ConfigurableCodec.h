//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_CODEC_H
#define CONFIGURABLECODEC_CODEC_H
#include "compression/Compressor.h"
#include "encryption/Encrypter.h"
#include "packet/Pizzafier.h"
#include "serialisation/Serialiser.h"
#include "signature/Signer.h"
#include "transmission/Transmitter.h"

class ConfigurableCodec {
public:
    int number_of_compressors;
    Serialiser serialiser_;
    Compressor *compressor_;
    Signer signer_;
    Encrypter encrypter_;
    Pizzafier pizzafier_;
    Transmitter transmitter_;

    void code() {
        std::byte *serialised_data = serialiser_.serialise();

        std::byte *compressed_data = serialised_data;

        for (int i = 0; i < number_of_compressors; i++) {
            compressed_data = compressor_->compress(compressed_data);
        }

        std::byte *signature = signer_.sign(compressed_data);

        std::byte *encrypted_data = encrypter_.encrypt(compressed_data);

        std::byte **packets = pizzafier_.write_slices(encrypted_data);
        std::byte *header = pizzafier_.write_header(packets, signature);

        transmitter_.send(header);

        for (int i = 0; i < pizzafier_.count_potential_slices(encrypted_data); i++) {
            transmitter_.send(packets[i]);
        }
    }

    void decode();
};


#endif //CONFIGURABLECODEC_CODEC_H
