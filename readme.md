This is a lightweight version of Redis, built in C++

How to host it yourself?
- Clone the respository
`git clone git@github.com:devansh-bajpai/MiniCache.git`

- Install required libraries
`sudo apt install libsodium-dev openssl libssl-dev`

- Create directory to store TLS certificates
`mkdir -p certs`

- Creates `server.key` (Private Key) and `server.crt` (Public Key)
```bash
openssl req -x509 -newkey rsa:2048 -nodes \
-keyout certs/server.key \
-out certs/server.crt \
-days 365 \
-subj "/CN=localhost" \
-addext "subjectAltName=DNS:localhost,IP:127.0.0.1"
```

- Private Key is confidential, keep it safe
- chmod 600 gives only owner the read and write access
```chmod 600 certs/server.key```

- Compile the code and link with libraries
```bash
g++ -std=c++17 -pthread -Iinclude src/*.cpp \
-lsodium -lssl -lcrypto -o minicache
```
```./minicache```

- To connect with the server using openssl, nc won't work as it sends plain text over TCP
```bash
openssl s_client -connect localhost:8080 \
-CAfile certs/server.crt \
-verify_hostname localhost \
-verify_return_error \
-quiet
```