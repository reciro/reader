#include "../src/hash.h"
#include <stdio.h>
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

        char our_hash[32 * 2 + 1];
        sha256_hash_to_string(our_hash, &data);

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
            COMPARE_HASH result = sha256_compare(our_hash, path);
            (result == SUCCESS) ? printf("SUCCESS\n") : printf("FAILURE\n");
        }

        pclose(fp);
    }
}
