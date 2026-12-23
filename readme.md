sudo apt install libsodium-dev
g++ -std=c++17 -pthread -Iinclude src/*.cpp -o minicache -lsodium

sudo apt install openssl libssl-dev
mkdir -p certs

openssl req -x509 -newkey rsa:2048 -nodes \
-keyout certs/server.key \
-out certs/server.crt \
-days 365 \
-subj "/CN=localhost" \
-addext "subjectAltName=DNS:localhost,IP:127.0.0.1"

chmod 600 certs/server.key

To run:
g++ -std=c++17 -pthread -Iinclude src/*.cpp \
-lsodium -lssl -lcrypto -o minidb

openssl s_client -connect localhost:8080 \
-CAfile certs/server.crt \
-verify_hostname localhost \
-verify_return_error \
-quiet