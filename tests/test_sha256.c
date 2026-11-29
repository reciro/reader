#include "../src/hash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{

    char* files[2] = { "./src/hash.c", "./src/hash.h" };

    for (int i = 0; i < 2; i++) {
        SHA256_DATA data;
        sha256_init(&data);

        if (sha256_processing(&data, files[i]) != 0) {
            fprintf(stderr, "failed to read %s\n", files[i]);
            continue;
        }

        unsigned char hash[32];
        sha256_get_hash(&data, hash);

        char our_hash[32 * 2 + 1];
        for (size_t i = 0; i < 32; i++) {
            sprintf(&our_hash[i * 2], "%02x", hash[i]);
        }
        our_hash[32 * 2] = '\0';

        char hashsum_cmd[1024];
        sprintf(hashsum_cmd, "sha256sum %s", files[i]);

        FILE* fp = popen(hashsum_cmd, "r");
        if (fp == NULL) {
            fprintf(stderr, "Failed to run command `%s`\n", hashsum_cmd);
            return 1;
        }
        char path[1035];

        if (fgets(path, sizeof(path), fp) != NULL) {
            printf("Comparing %s: ", files[i]);
            char* actual_hash = strtok(path, " ");
            if (strcmp(actual_hash, our_hash) == 0)
                printf("SUCCESS\n");
            else
                printf("FAILED\n");
        }

        pclose(fp);
    }
}
