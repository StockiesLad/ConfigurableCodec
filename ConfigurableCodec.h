//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_CODEC_H
#define CONFIGURABLECODEC_CODEC_H
#include "compression/Compressor.h"
#include "cipher/Cipher.h"
#include "parity/Parity.h"
#include "packet/Pizzafier.h"
#include "serialisation/Serialisation.h"
#include "signature/Signer.h"
#include "transmission/Transmitter.h"

enum stage {
    SERIALISATION,
    COMPRESSION,
    SIGNING,
    ENCRYPTION,
    DECRYPTION,
    PIZZAFICATION,
    CHEESIFICATION,
    ERROR_CODING,
    ERROR_HANDLING,
    SENDING,
    RECEIVING,
    COMPLETE
};

class ConfigurableCodec {
public:
    int number_of_compressors;
    int number_of_ciphers;
    Serialisation serialiser_;
    Compressor *compressors_;
    Signer signer_;
    Cipher *ciphers_;
    Parity parity_;
    Pizzafier pizzafier_;
    Transmitter transmitter_;

    void code() {
        const vector<uint8_t> serialised_data = serialiser_.serialise();

        vector<uint8_t> compressed_data = serialised_data;

        for (int i = 0; i < number_of_compressors; i++) {
            Compressor compressor = compressors_[i];
            compressed_data = compressor.compress(compressed_data);
        }

        vector<uint8_t> signature = signer_.sign(compressed_data);

        vector<uint8_t> encrypted_data = compressed_data;

        for (int i = 0; i < number_of_ciphers; i++) {
            Cipher cipher = ciphers_[i];
            encrypted_data = cipher.encrypt(encrypted_data);
        }

        vector<uint8_t> channel_data = parity_.add_parity(encrypted_data);

        vector<vector<uint8_t>> packets = pizzafier_.write_slices(channel_data);
        vector<uint8_t> header = pizzafier_.write_header(packets, signature);

        transmitter_.send(header);

        for (int i = 0; i < pizzafier_.count_potential_slices(channel_data); i++) {
            transmitter_.send(packets[i]);
        }
    }

    enum stage decode(const vector<vector<uint8_t>>& packets) {
        if (!pizzafier_.check_integrity(packets)) {
            return RECEIVING;
        }

        vector<uint8_t> channel_data = pizzafier_.reduce(packets);

        if (!signer_.check_signature(pizzafier_.get_signature(pizzafier_.get_header(packets)), channel_data)) {
            return SIGNING;
        }

        if (!parity_.check_parity(channel_data)) {
            return ERROR_HANDLING;
        }

        vector<uint8_t> encrypted_data = parity_.remove_parity(channel_data);

        vector<uint8_t> decrypted_data = encrypted_data;

        for (int i = number_of_ciphers; i > 0; i--) {
            Cipher cipher = ciphers_[i];
            decrypted_data = cipher.decrypt(decrypted_data);
        }

        vector<uint8_t> decompressed_data = decrypted_data;

        for (int i = number_of_compressors; i > 0; i--) {
            Compressor compressor = compressors_[i];
            decompressed_data = compressor.decompress(decompressed_data);
        }

        serialiser_.deserialise(decompressed_data);

        return COMPLETE;
    }
};


#endif //CONFIGURABLECODEC_CODEC_H
