#pragma once

#include <string>
#include <vector>
#include <fstream>

class StreamCipher {
public:
    std::vector<unsigned char> readFile(const std::string& filename);
    void writeFile(const std::string& filename, const std::vector<unsigned char>& data);
    std::string bytesToBinaryString(const std::vector<unsigned char>& data);
    std::vector<unsigned char> binaryStringToBytes(const std::string& binaryString);
    std::vector<unsigned char> encrypt(const std::vector<unsigned char>& plaintext,
        const std::string& keyStream);
    std::vector<unsigned char> decrypt(const std::vector<unsigned char>& ciphertext,
        const std::string& keyStream);
};