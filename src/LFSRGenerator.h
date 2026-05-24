#pragma once

#include <string>

class LFSRGenerator {
private:
    static const int REGISTER_SIZE = 34;
    uint64_t registerState;

    // Характеристический многочлен для размера 34: x^34 + x^15 + x^14 + x + 1
    // Коэффициенты для обратной связи: биты 33, 14, 13, 0
    int feedbackBitsN[4] = { 33, 14, 13, 0 };

    int computeFeedbackBit() const;

public:
    LFSRGenerator(const std::string& initialState);
    bool getNextBit();
    std::string generateKey(size_t length);
    void resetState(const std::string& initialState);
};