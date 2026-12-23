# MiniCache

MiniCache is a lightweight, Redis-inspired key-value store
built from scratch in C++.

## Self-Hosting

### Prerequisites

- Git
- Docker
- Docker Compose
- OpenSSL

Install OpenSSL if it is not already installed:

```bash
sudo apt update && sudo apt install -y openssl
```

### 1. Clone the repository

```bash
git clone https://github.com/devansh-bajpai/MiniCache.git
cd MiniCache
```

### 2. Generate TLS certificates

Create the directories required for TLS and data persistence.

```bash
mkdir -p certs data
```

Generate a self-signed TLS certificate and private key.

```bash
openssl req -x509 -newkey rsa:2048 -nodes \
    -keyout certs/server.key \
    -out certs/server.crt \
    -days 365 \
    -subj "/CN=localhost" \
    -addext "subjectAltName=DNS:localhost,IP:127.0.0.1"
```

- `server.key`: Private key.
- `server.crt`: TLS certificate containing the public key.

Restrict access to the private key.

```bash
chmod 600 certs/server.key
```

Never share or commit the private key to version control.

### 3. Initialize the administrator

For a fresh installation, run:

```bash
docker compose run --rm minicache --init
```

### 4. Build and start the server

```bash
docker compose up -d --build
```

Check the server status and logs.

```bash
docker compose ps
docker compose logs -f minicache
```

### 5. Connect to the server

MiniCache uses TLS-encrypted TCP connections. Standard
Netcat (`nc`) cannot establish a TLS connection.

Connect using OpenSSL:

```bash
openssl s_client -connect localhost:8080 \
    -CAfile certs/server.crt \
    -verify_hostname localhost \
    -verify_return_error \
    -quiet
```

The generated certificate is intended for localhost.
For remote access, configure the certificate and port
mapping according to your server's hostname or IP address.

### 6. Stop the server

```bash
docker compose down
```

Persistent data is retained in the mounted `data/` directory.

### 7. Rebuild after source code changes

```bash
docker compose up -d --build
```