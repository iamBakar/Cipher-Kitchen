# RSA Project: Discrete Structures, Fall 2026

Group: <roll1>, <roll2>

## What this project implements

A small RSA cryptosystem written from scratch in C++17, using only `+ - * / %` on 64-bit unsigned integers. No big-integer or cryptography library is used. Because the moduli are below 2^63, every product that could overflow goes through `mul_mod`.

### Arithmetic building blocks (`rsa.cpp`)

| Function | What it does |
|---|---|
| `mul_mod(a, b, m)` | Computes (a * b) mod m by repeated doubling, so the product never overflows. |
| `mod_exp(b, n, m)` | Fast modular exponentiation (Rosen Algorithm 5), using `mul_mod` for every product. |
| `gcd(a, b)` | Euclidean algorithm. |
| `extended_gcd(a, b, s, t)` | Returns g = gcd(a, b) and finds s, t with g = s*a + t*b. It saves the quotients going forward, then substitutes backward. |
| `mod_inverse(a, m)` | Inverse of a modulo m in the range 0 to m - 1. Throws `std::invalid_argument("no inverse")` when gcd(a, m) is not 1. |
| `is_prime(n)` | Trial division up to the square root of n, written as `d <= n / d` to avoid overflow. |

### RSA

| Function | What it does |
|---|---|
| `generate_keys(p, q, e, n, d)` | Checks that p and q are distinct primes and that 1 < e < (p-1)(q-1) with gcd(e, (p-1)(q-1)) = 1. Then sets n = p*q and d = e^-1 mod (p-1)(q-1). Throws `std::invalid_argument` on bad input. |
| `encrypt(M, n, e)` | Returns M^e mod n. Throws if M >= n. |
| `decrypt(C, n, d)` | Returns C^d mod n. Throws if C >= n. |

### Text encryption

Letters are encoded A = 00, B = 01, ..., Z = 25, following Rosen.

- `block_size(n)` finds the largest k such that the k-letter block ZZ...Z (2525...25) is less than n.
- `encrypt_text` keeps only letters, converts them to upper case, pads with `X` to a multiple of k, turns each k-letter group into a number, encrypts it, and writes each ciphertext block with as many digits as n (with leading zeros), separated by single spaces.
- `decrypt_text` reads the numbers, decrypts each, and turns each back into k letters. It throws if a two-digit value is above 25, which means the key is wrong. Padding `X` letters are kept.

### Programs

- `test_rsa.cpp` runs every assert from the project sheet and prints `All tests passed`.
- `demo.cpp` is an interactive program. It asks for p, q and e, asks again if `generate_keys` throws, prints the keys and block size, then encrypts a typed message and decrypts it again.
- `break_key.cpp` breaks the toy key from B10: it factors n by trial division, computes (p-1)(q-1) and the private key, and decrypts the published ciphertext using the functions in `rsa.cpp`.

## Files

- `rsa.h`, `rsa.cpp`: the library (B0 to B8)
- `test_rsa.cpp`: tests (B9)
- `demo.cpp`: demo program (B9)
- `break_key.cpp`: key-breaking program (B10)
- `computations.pdf`: Part A, handwritten and scanned

## Compile and run

Tests:

    g++ -std=c++17 -O2 rsa.cpp test_rsa.cpp -o test_rsa
    ./test_rsa

Demo:

    g++ -std=c++17 -O2 rsa.cpp demo.cpp -o demo
    ./demo

Key breaker:

    g++ -std=c++17 -O2 rsa.cpp break_key.cpp -o break_key
    ./break_key

## Sample demo run

    Enter p q e: 43 59 13
    Public key: n = 2537, e = 13
    Private key: d = 937
    Block size: 2 letters
    Message: Stop!
    Cleaned: STOP
    Plaintext blocks: 1819 1415
    Ciphertext: 2081 2182
    Decrypted: STOP

## Output of break_key

    p = 1000003
    q = 1000033
    d = 983264276609
    Message: NUMBERTHEORYISFUNX

The message reads "NUMBER THEORY IS FUN" followed by one padding `X`.

The attack works only because n is small. Trial division needs about 10^6 steps for this n, but about 10^308 steps for a real 2048-bit key.

## Sources

Rosen, Discrete Mathematics and Its Applications, sections 4.1 to 4.4 and 4.6, and the course lecture slides on number theory for RSA. No other sources were used.
