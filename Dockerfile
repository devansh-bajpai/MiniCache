FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    g++ \
    libsodium-dev \
    openssl \
    libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY include/ ./include/
COPY src/ ./src/

RUN g++ -std=c++17 -pthread -Iinclude src/*.cpp \
    -lsodium -lssl -lcrypto -o minicache

RUN mkdir -p data certs

EXPOSE 8080

ENTRYPOINT ["./minicache"]