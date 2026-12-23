//
// Created by luka on 18/12/26.
//

#ifndef CONFIGURABLECODEC_CODEC_H
#define CONFIGURABLECODEC_CODEC_H
#include <ranges>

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
    // Measured in 2^x bytes. Total space is 2^2^x;
    int block_size;
    Serialisation serialiser_;
    vector<Compressor> compressors_;
    Signer signer_;
    vector<Cipher> ciphers_;
    Parity parity_;
    Pizzafier pizzafier_;
    Transmitter transmitter_;


    explicit ConfigurableCodec(const int block_size) {
        this->block_size = block_size;
    }

    void code() {
        const vector<uint8_t> serialised_data = serialiser_.serialise();

        vector<uint8_t> compressed_data = serialised_data;

        for (auto compressor : compressors_) {
            compressed_data = compressor.compress(compressed_data);
        }

        const vector<uint8_t> signature = signer_.sign(compressed_data);

        vector<uint8_t> encrypted_data = compressed_data;

        for (auto cipher : ciphers_) {
            encrypted_data = cipher.encrypt(encrypted_data);
        }

        const vector<uint8_t> channel_data = parity_.add_parity(encrypted_data);

        const vector<vector<uint8_t>> packets = pizzafier_.write_slices(channel_data);
        const vector<uint8_t> header = pizzafier_.write_header(packets, signature);

        transmitter_.send(header);

        for (int i = 0; i < pizzafier_.count_potential_slices(channel_data); i++) {
            transmitter_.send(packets[i]);
        }
    }

    enum stage decode(const vector<vector<uint8_t>>& packets) {
        if (!pizzafier_.check_integrity(packets)) {
            return RECEIVING;
        }

        const vector<uint8_t> channel_data = pizzafier_.reduce(packets);

        if (!signer_.check_signature(pizzafier_.get_signature(pizzafier_.get_header(packets)), channel_data)) {
            return SIGNING;
        }

        if (!parity_.check_parity(channel_data)) {
            return ERROR_HANDLING;
        }

        const vector<uint8_t> encrypted_data = parity_.remove_parity(channel_data);

        vector<uint8_t> decrypted_data = encrypted_data;

        for (auto cipher : ciphers_ | views::reverse) {
            decrypted_data = cipher.decrypt(decrypted_data);
        }

        vector<uint8_t> decompressed_data = decrypted_data;

        for (auto compressor : compressors_ | views::reverse) {
            decompressed_data = compressor.decompress(decompressed_data);
        }

        serialiser_.deserialise(decompressed_data);

        return COMPLETE;
    }
};


#endif //CONFIGURABLECODEC_CODEC_H
