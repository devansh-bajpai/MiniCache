sudo apt install libsodium-dev
g++ -std=c++17 -pthread -Iinclude src/*.cpp -o minicache -lsodium