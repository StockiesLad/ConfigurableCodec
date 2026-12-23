//
// Created by luka on 22/12/26.
//

#ifndef CONFIGURABLECODEC_BYTEHUFFMANCOMPRESSOR_H
#define CONFIGURABLECODEC_BYTEHUFFMANCOMPRESSOR_H

#include <bitset>
#include <cstdint>
#include <map>
#include <set>
#include <vector>

#include "Compressor.h"

using namespace std;

struct BitSymbol {
    bitset<256> code;
    int length = 0;

    void append(const bool bit) {
        code <<= 1;
        code[0] = bit;
        length++;
    }

    void append(const BitSymbol symbol) {
        code <<= symbol.length;
        code |= symbol.code;
        length += symbol.length;
    }

    uint8_t cutByte() {
        length -= 8;
        const auto byte = (code << length);
        return byte.to_ulong();
    }
};
// Todo: seperate table probabilites to compression class.
// Todo: add stop symbol
class ByteStandardHuffmanCompressor : Compressor {
    // TODO: Review to ensure it actually follows correct path.
    // TODO: Write tests
    static BitSymbol find(
        const vector<vector<pair<double, int16_t>>>& graph,
        const pair<double, int16_t>& current,
        const uint16_t byte
    ) {
        int step = 0;

        while (current.second != graph[step][2].second) {
            step++;
        }

        for (int j = 0; j < 2; j++) {
            const pair<double, int16_t> symbol = graph[step][j];

            if (symbol.second < 0) {
                if (BitSymbol code = find(graph, symbol, byte); code.length >= 0) {
                    code.append(j);
                    return code;
                }
            }

            if (symbol.second == byte) {
                return {.code = j};
            }
        }

        return {.code = 0, .length = -1};
    }

    static map<uint8_t, BitSymbol> create(multiset<pair<double, int16_t>> set) {
        map<uint8_t, BitSymbol> table;
        vector<vector<pair<double, int16_t>>> graph;

        int step = 0;
        int node_i = 0;
        while (!set.empty()) {
            vector<pair<double, int16_t>> &bin = graph[step];
            double probability = 0;

            bin[0] = set.begin();
            probability += set.begin()->first;
            set.erase(set.begin());

            bin[1] = set.begin();
            probability += set.begin()->first;
            set.erase(set.begin());

            bin[2] = {probability, node_i++};

            if (set.empty()) {
                break;
            }

            set.insert(bin[2]);

            step++;
        }

        //Todo: Vectorise
        for (uint8_t i = 0; i < 256; i++) {
            table[i] = find(graph, graph[step][2], i);
        }

        return table;
    }

public:
    explicit ByteStandardHuffmanCompressor(const vector<uint8_t>& data)
        : Compressor(data) {
    }

    vector<uint8_t> compress(const vector<uint8_t> &raw_data) override {
        map<uint8_t, double> source;

        for (uint8_t i = 0; i < 256; i++) {
            source[i] = 0;
        }

        for (uint8_t data : raw_data) {
            source[data]++;
        }

        for (uint8_t i = 0; i < 256; i++) {
            source[i] *= 1.0/static_cast<double>(raw_data.size());
        }

        multiset<pair<double, int16_t>> set;

        for (auto [fst, snd] : source) {
            set.insert({snd, fst});
        }

        map<uint8_t, BitSymbol> table = create(set);

        vector<uint8_t> compressed_data;

        BitSymbol buffer = {.code = 0};

        for (uint8_t datum : raw_data) {
            const BitSymbol symbol = table[datum];
            buffer.append(symbol);

            while (buffer.length >= 8) {
                uint8_t byte = buffer.cutByte();
                compressed_data.push_back(byte);
            }
        }

        return compressed_data;

    }

    vector<uint8_t> decompress(const vector<uint8_t> &raw_data) override {
    }

protected:
    vector<pair<vector<uint8_t>, vector<uint8_t>>> getTests() override {
        return {
            { {1, 2, 3, 4, 5}, {0b0'10'110'111, 0b0'11110'11, 0b1110'1111, 0b110}},

        };
    }
};


#endif //CONFIGURABLECODEC_BYTEHUFFMANCOMPRESSOR_H