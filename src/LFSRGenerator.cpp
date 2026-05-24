#include "LFSRGenerator.h"
#include <stdexcept>

// Конструктор. Устанавливает LFSR в начальное состояние
LFSRGenerator::LFSRGenerator(const std::string& initialState) {
    resetState(initialState);
}

// Расчитывает значение функции обратной связи (для первого разряда)
int LFSRGenerator::computeFeedbackBit() const {
    int feedback = 0;
    for (int bitN : feedbackBitsN) {
        feedback ^= (registerState >> bitN) & 1;
    }
    return feedback;
}

// Получает следующий бит
bool LFSRGenerator::getNextBit() {
    // Расчитываем значение для нулевого бита
    int feedbackBit = computeFeedbackBit();
    // Берём старший бит (33-й)
    bool outputBit = (registerState >> (REGISTER_SIZE - 1)) & 1;

    // Сдвигаем влево
    registerState <<= 1;
    // Устанавливаем нулевой бит в значение обратной связи
    registerState |= feedbackBit;
    // Очищаем биты >33
    registerState &= (1ULL << REGISTER_SIZE) - 1;

    return outputBit;
}

// Генерирует биты ключа
std::string LFSRGenerator::generateKey(size_t length) {
    std::string key;
    key.reserve(length);

    for (size_t i = 0; i < length; i++) {
        key += (getNextBit() ? '1' : '0');
    }

    return key;
}

// Установка начального состояния 
void LFSRGenerator::resetState(const std::string& initialState) {
    if (initialState.length() != REGISTER_SIZE) {
        throw std::invalid_argument("Initial state must be exactly " +
            std::to_string(REGISTER_SIZE) + " bits");
    }

    registerState = 0;
    for (size_t i = 0; i < REGISTER_SIZE; i++) {
        if (initialState[i] == '1') {
            registerState |= (1ULL << (REGISTER_SIZE - 1 - i));
        }
        else if (initialState[i] != '0') {
            throw std::invalid_argument("Initial state must contain only 0 and 1");
        }
    }
}