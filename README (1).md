# RSA Project

Build and run the tests:

    g++ -std=c++17 -O2 rsa.cpp test_rsa.cpp -o test_rsa
    ./test_rsa

Build and run the demo:

    g++ -std=c++17 -O2 rsa.cpp demo.cpp -o demo
    ./demo

Build and run the key breaker:

    g++ -std=c++17 -O2 rsa.cpp break_key.cpp -o break_key
    ./break_key

Output of break_key:

p = 1000003
q = 1000033
d = 983264276609
Message: NUMBERTHEORYISFUNX
