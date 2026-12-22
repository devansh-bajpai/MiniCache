#include "hashing.h"
#include <sodium.h>
#include <stdexcept>

using namespace std;

string hashPassword(const string &password) {
    char hash[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str(
            hash,
            password.c_str(),
            password.size(),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE
        ) != 0) {
        throw runtime_error("Password hashing failed");
    }

    return string(hash);
}

bool verifyPassword(const string &password, const string &hash) {
    return crypto_pwhash_str_verify(
        hash.c_str(),
        password.c_str(),
        password.size()
    ) == 0;
}