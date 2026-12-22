#ifndef HASH_HEADER
#define HASH_HEADER

#include <stddef.h>
#include <stdio.h>

#define RIGHTROTATE(a, b) (((a) >> (b)) | ((a) << (32 - (b))))
#define LEFTROTATE(a, b) (((a) << (b)) | ((a) >> (32 - (b))))
#define SIG0(a) (RIGHTROTATE(a, 7) ^ (RIGHTROTATE(a, 18) ^ (a >> 3)))
#define SIG1(a) (RIGHTROTATE(a, 17) ^ (RIGHTROTATE(a, 19) ^ (a >> 10)))
#define S1(e) ((RIGHTROTATE(e, 6) ^ (RIGHTROTATE(e, 11) ^ (RIGHTROTATE(e, 25)))))
#define CH(e, f, g) (((e) & (f)) ^ ((~e) & (g)))
#define S0(a) (RIGHTROTATE(a, 2) ^ (RIGHTROTATE(a, 13) ^ (RIGHTROTATE(a, 22))))
#define MAJ(a, b, c) (((a) & (b)) ^ ((a) & (c)) ^ ((b) & (c)))

typedef struct {
    unsigned char data[128]; // Current 64-byte block + padding
    unsigned int datalen; // number of message bytes currently in data
    unsigned long long bitlen; // total message length in bits
    unsigned int hash_states[8]; // the final 8 hash states (h0, h1, etc)
} SHA256_DATA;

typedef enum {
    SUCCESS,
    FAILURE,
} COMPARE_HASH;

// Reads up to 64 bytes from filepath starting at byte `offset` into data->data
size_t get_byte_data(const char* filepath, SHA256_DATA* data, size_t offset);

// initialize the values of the SHA256_DATA struct
void sha256_init(SHA256_DATA* data);

// padding
void sha256_preprocessing(SHA256_DATA* data);

// Streams filepath through the hash
int sha256_processing(SHA256_DATA* data, const char* filepath);

// Memcpy hash to print
void sha256_get_hash(SHA256_DATA* data, unsigned char* hash_ret);

// Converts the byte array into the string of the hash
void sha256_hash_to_string(char* word, SHA256_DATA* data);

// Compares two hashs together
COMPARE_HASH sha256_compare(char* hash_cmp, char* hash_src);

#endif
