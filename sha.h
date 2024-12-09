#pragma once
#include <windows.h>
#include <wincrypt.h>
#include <iostream>
#pragma comment(lib, "advapi32.lib") // Required for CryptoAPI

void computeSHA256(const char* data, size_t dataLen, char* outputHash) 
{
    HCRYPTPROV hProv = 0;
    HCRYPTHASH hHash = 0;
    unsigned char hash[32]; // SHA-256 outputs 256 bits = 32 bytes
    DWORD hashLen = 32;

    // Acquire a cryptographic provider context
    if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
    {
        std::cerr << "Error acquiring cryptographic context." << std::endl;
        return;
    }

    // Create a hash object
    if (!CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash))
    {
        std::cerr << "Error creating hash object." << std::endl;
        CryptReleaseContext(hProv, 0);
        return;
    }

    // Hash the data
    if (!CryptHashData(hHash, reinterpret_cast<const unsigned char*>(data), dataLen, 0))
    {
        std::cerr << "Error hashing data." << std::endl;
        CryptDestroyHash(hHash);
        CryptReleaseContext(hProv, 0);
        return;
    }

    // Retrieve the hash value
    if (!CryptGetHashParam(hHash, HP_HASHVAL, hash, &hashLen, 0)) 
    {
        std::cerr << "Error retrieving hash value." << std::endl;
        CryptDestroyHash(hHash);
        CryptReleaseContext(hProv, 0);
        return;
    }

    // Convert the hash to a hex string
    const char hexDigits[] = "0123456789abcdef";
    for (DWORD i = 0; i < hashLen; ++i) {
        outputHash[i * 2] = hexDigits[(hash[i] >> 4) & 0xF];
        outputHash[i * 2 + 1] = hexDigits[hash[i] & 0xF];
    }
    outputHash[hashLen * 2] = '\0'; // Null-terminate the string

    // Clean up
    CryptDestroyHash(hHash);
    CryptReleaseContext(hProv, 0);
}