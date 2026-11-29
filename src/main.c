#include "hash.h"
#include <stdio.h>

int main(int argc, char** argv)
{
    if (argc < 2) {
        fprintf(stderr, "Please enter file to hash\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        SHA256_DATA data;
        sha256_init(&data);

        if (sha256_processing(&data, argv[i]) != 0) {
            fprintf(stderr, "failed to read %s\n", argv[i]);
            return 1;
        }
        unsigned char hash[32];
        sha256_get_hash(&data, hash);

        for (int j = 0; j < 32; j++)
            printf("%02x", hash[j]);
        printf("\t%s\n", argv[i]);
    }

    return 0;
}
