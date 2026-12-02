#include "rsa.h"
#include <vector>
#include <cctype>

uint64 mul_mod(uint64 a, uint64 b, uint64 m) {
    a = a % m;
    b = b % m;
    uint64 result = 0;
    while (b > 0) {
        if (b % 2 == 1) {
            result = (result + a) % m;
        }
        a = (a + a) % m;
        b = b / 2;
    }
    return result;
}

uint64 mod_exp(uint64 b, uint64 n, uint64 m) {
    uint64 x = 1 % m;
    uint64 power = b % m;
    while (n > 0) {
        if (n % 2 == 1) {
            x = mul_mod(x, power, m);
        }
        power = mul_mod(power, power, m);
        n = n / 2;
    }
    return x;
}

uint64 gcd(uint64 a, uint64 b) {
    while (b != 0) {
        uint64 r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long long extended_gcd(long long a, long long b,
                       long long &s, long long &t) {
    std::vector<long long> quotients;
    long long r0 = a;
    long long r1 = b;
    while (r1 != 0) {
        quotients.push_back(r0 / r1);
        long long r = r0 % r1;
        r0 = r1;
        r1 = r;
    }
    long long x = 1;
    long long y = 0;
    for (int i = (int)quotients.size() - 1; i >= 0; i--) {
        long long newY = x - quotients[i] * y;
        x = y;
        y = newY;
    }
    s = x;
    t = y;
    return r0;
}

uint64 mod_inverse(uint64 a, uint64 m) {
    long long s, t;
    long long g = extended_gcd((long long)a, (long long)m, s, t);
    if (g != 1) {
        throw std::invalid_argument("no inverse");
    }
    long long r = s % (long long)m;
    if (r < 0) {
        r += m;
    }
    return r;
}

bool is_prime(uint64 n) {
    if (n < 2) {
        return false;
    }
    for (uint64 d = 2; d <= n / d; d++) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

void generate_keys(uint64 p, uint64 q, uint64 e,
                   uint64 &n, uint64 &d) {
    if (!is_prime(p) || !is_prime(q)) {
        throw std::invalid_argument("p and q must be prime");
    }
    if (p == q) {
        throw std::invalid_argument("p and q must be different");
    }
    uint64 phi = (p - 1) * (q - 1);
    if (e <= 1 || e >= phi || gcd(e, phi) != 1) {
        throw std::invalid_argument("bad e");
    }
    n = p * q;
    d = mod_inverse(e, phi);
}

uint64 encrypt(uint64 M, uint64 n, uint64 e) {
    if (M >= n) {
        throw std::invalid_argument("message block too large");
    }
    return mod_exp(M, e, n);
}

uint64 decrypt(uint64 C, uint64 n, uint64 d) {
    if (C >= n) {
        throw std::invalid_argument("cipher block too large");
    }
    return mod_exp(C, d, n);
}

int block_size(uint64 n) {
    if (25 >= n) {
        throw std::invalid_argument("n is too small");
    }
    uint64 z = 25;
    int k = 1;
    while (k < 9 && z * 100 + 25 < n) {
        z = z * 100 + 25;
        k++;
    }
    return k;
}

std::string encrypt_text(const std::string &text, uint64 n, uint64 e) {
    int k = block_size(n);
    std::string letters;
    for (char c : text) {
        if (isalpha((unsigned char)c)) {
            letters += (char)toupper((unsigned char)c);
        }
    }
    while (letters.size() % k != 0) {
        letters += 'X';
    }
    size_t width = std::to_string(n).length();
    std::string result;
    for (size_t i = 0; i < letters.size(); i += k) {
        uint64 M = 0;
        for (int j = 0; j < k; j++) {
            M = M * 100 + (letters[i + j] - 'A');
        }
        std::string C = std::to_string(encrypt(M, n, e));
        while (C.length() < width) {
            C = "0" + C;
        }
        if (i > 0) {
            result += " ";
        }
        result += C;
    }
    return result;
}

static std::string block_to_letters(uint64 M, int k) {
    std::string letters(k, 'A');
    for (int j = k - 1; j >= 0; j--) {
        uint64 value = M % 100;
        if (value > 25) {
            throw std::invalid_argument("wrong key");
        }
        letters[j] = (char)('A' + value);
        M = M / 100;
    }
    return letters;
}

std::string decrypt_text(const std::string &blocks, uint64 n, uint64 d) {
    int k = block_size(n);
    std::string result;
    uint64 num = 0;
    for (size_t i = 0; i <= blocks.size(); i++) {
        if (i < blocks.size() && blocks[i] != ' ') {
            num = num * 10 + (blocks[i] - '0');
        } else {
            result += block_to_letters(decrypt(num, n, d), k);
            num = 0;
        }
    }
    return result;
}
