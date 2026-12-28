#include <iostream>
#include <fstream>
#include <vector>
#include <string>

void xorEncrypt(std::vector<unsigned char>& buf, const std::string& key) {
    size_t keyLen = key.length();
    for (size_t i = 0; i < buf.size(); ++i) {
        buf[i] ^= key[i % keyLen];
    }
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <input_shellcode> <xor_key> <output_file>" << std::endl;
        return 1;
    }

    std::string inputFile = argv[1];
    std::string key = argv[2];
    std::string outputFile = argv[3];

    std::ifstream file(inputFile, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot open input file." << std::endl;
        return 1;
    }

    std::vector<unsigned char> buf((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    if (buf.empty()) {
        std::cerr << "Error: Input shellcode file is empty." << std::endl;
        return 1;
    }

    xorEncrypt(buf, key);

    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error: Cannot create output file." << std::endl;
        return 1;
    }

    outFile.write(reinterpret_cast<char*>(buf.data()), buf.size());
    outFile.close();

    std::cout << "[+] Shellcode encrypted and saved to: " << outputFile << std::endl;

    return 0;
}
