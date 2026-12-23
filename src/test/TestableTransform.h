//
// Created by luka on 23/12/26.
//

#ifndef CONFIGURABLECODEC_TESTABLE_H
#define CONFIGURABLECODEC_TESTABLE_H
#include <cstdint>
#include <cstdio>
#include <format>
#include <print>
#include <string>
#include <vector>
#include <typeinfo>
#include <bits/valarray_after.h>

using namespace std;

enum ModuleState {
    UNREGISTERED,
    VALID,
    BROKEN

};

class TestableTransform {
protected:
    virtual vector<uint8_t> test_opp(const vector<uint8_t>& raw_data);
    virtual vector<uint8_t> test_opp_inv(const vector<uint8_t>& raw_data);
    virtual vector<pair<vector<uint8_t>, vector<uint8_t>>> getTests();
public:
    ModuleState state = UNREGISTERED;

    virtual ~TestableTransform() = default;

    void test() {
        vector<pair<vector<std::uint8_t>, vector<uint8_t>>> tests = getTests();

        bool failed = false;

        for (const auto& [input, output] : tests) {
            vector<uint8_t> result = test_opp(input);
            if (result != output) {
                failed = true;

                const string gave = format("{}", input);
                const string expected = format("{}", output);
                const string got = format("{}", result);

                println(
                    R"(Test opp "{}" failed for input "{}" to produce "{}" and instead got "{}")",
                    typeid(*this).name(),
                    gave,
                    expected,
                    got
                );
            } else if (vector<uint8_t> identity = test_opp_inv(result); identity != input) {
                failed = true;

                const string gave = format("{}", input);
                const string got = format("{}", identity);

                println(
                   R"(Test opp inv "{}" failed for input "{}" to get itself and instead got "{}")",
                   typeid(*this).name(),
                   gave,
                   got
               );
            }

        }

        state = failed ? BROKEN : VALID;
    }

    [[nodiscard]] bool isValid() const {
        return state == VALID;
    }
};


#endif //CONFIGURABLECODEC_TESTABLE_H