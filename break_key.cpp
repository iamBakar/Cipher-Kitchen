#include "rsa.h"
#include <iostream>

int main() {
    uint64 n = 1000036000099ULL;
    uint64 e = 65537;
    std::string ciphertext = "0614157364221 0502078796304 0031583460315";

    uint64 p = 2;
    while (n % p != 0) {
        p++;
    }
    uint64 q = n / p;
    uint64 phi = (p - 1) * (q - 1);
    uint64 d = mod_inverse(e, phi);

    std::cout << "p = " << p << std::endl;
    std::cout << "q = " << q << std::endl;
    std::cout << "d = " << d << std::endl;
    std::cout << "Message: " << decrypt_text(ciphertext, n, d) << std::endl;
    return 0;
}
