#include "rsa.h"
#include <iostream>
#include <string>

int main() {
    uint64 p, q, e, n, d;
    bool done = false;
    while (!done) {
        std::cout << "Enter p q e: ";
        std::cin >> p >> q >> e;
        try {
            generate_keys(p, q, e, n, d);
            done = true;
        } catch (const std::invalid_argument &ex) {
            std::cout << ex.what() << std::endl;
        }
    }
    int k = block_size(n);
    std::cout << "Public key: n = " << n << ", e = " << e << std::endl;
    std::cout << "Private key: d = " << d << std::endl;
    std::cout << "Block size: " << k << " letters" << std::endl;

    std::string message;
    std::cin.ignore();
    std::cout << "Message: ";
    std::getline(std::cin, message);

    std::string cleaned;
    for (char c : message) {
        if (isalpha((unsigned char)c)) {
            cleaned += (char)toupper((unsigned char)c);
        }
    }
    while (cleaned.size() % k != 0) {
        cleaned += 'X';
    }
    std::cout << "Cleaned: " << cleaned << std::endl;

    std::cout << "Plaintext blocks:";
    for (size_t i = 0; i < cleaned.size(); i += k) {
        uint64 M = 0;
        for (int j = 0; j < k; j++) {
            M = M * 100 + (cleaned[i + j] - 'A');
        }
        std::cout << " " << M;
    }
    std::cout << std::endl;

    std::string cipher = encrypt_text(message, n, e);
    std::cout << "Ciphertext: " << cipher << std::endl;
    std::cout << "Decrypted: " << decrypt_text(cipher, n, d) << std::endl;
    return 0;
}
