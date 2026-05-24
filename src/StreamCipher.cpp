#include "StreamCipher.h"
#include <iostream>

// Чтение файла
std::vector<unsigned char> StreamCipher::readFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<unsigned char> buffer(size);
    if (file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        file.close();
        return buffer;
    }

    file.close();
    throw std::runtime_error("Cannot read file: " + filename);
}

// Запись в файл
void StreamCipher::writeFile(const std::string& filename, const std::vector<unsigned char>& data) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot write to file: " + filename);
    }

    file.write(reinterpret_cast<const char*>(data.data()), data.size());
    file.close();
}

// Преобразует байты в строку с их двоичным представлением (строка содержит нули и единицы)
std::string StreamCipher::bytesToBinaryString(const std::vector<unsigned char>& data) {
    std::string binaryString;
    for (unsigned char byte : data) {
        for (int i = 7; i >= 0; i--) {
            binaryString += ((byte >> i) & 1) ? '1' : '0';
        }
    }
    return binaryString;
}

// Преобразование строки с числом в двоичной СС в байты
std::vector<unsigned char> StreamCipher::binaryStringToBytes(const std::string& binaryString) {
    std::vector<unsigned char> result;
    for (size_t i = 0; i < binaryString.length(); i += 8) {
        unsigned char byte = 0;
        for (size_t j = 0; j < 8 && (i + j) < binaryString.length(); j++) {
            if (binaryString[i + j] == '1') {
                byte |= (1 << (7 - j));
            }
        }
        result.push_back(byte);
    }
    return result;
}

// Шифрование
std::vector<unsigned char> StreamCipher::encrypt(const std::vector<unsigned char>& plaintext,
    const std::string& keyStream) {
    std::vector<unsigned char> ciphertext;
    ciphertext.reserve(plaintext.size());

    size_t keyLength = keyStream.length();
    size_t bitIndex = 0;

    for (unsigned char byte : plaintext) {
        unsigned char encryptedByte = 0;
        for (int i = 7; i >= 0; i--) {
            int plainBit = (byte >> i) & 1;
            int keyBit = (bitIndex < keyLength) ? (keyStream[bitIndex] - '0') : 0;
            int encryptedBit = plainBit ^ keyBit;
            encryptedByte |= (encryptedBit << i);
            bitIndex++;
        }
        ciphertext.push_back(encryptedByte);
    }

    return ciphertext;
}

// Дешифрование. Выполняется так же, как и шифрование (XOR)
std::vector<unsigned char> StreamCipher::decrypt(const std::vector<unsigned char>& ciphertext,
    const std::string& keyStream) {
    return encrypt(ciphertext, keyStream);
}