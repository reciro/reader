#define _XOPEN_SOURCE 700
#define _DEFAULT_SOURCE

#include "watch.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/inotify.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char** argv)
{
    if (argc != 2) {
        fprintf(stderr, "Please enter directory to monitor\n");
        return 1;
    }

    const char* root_path = argv[1];
    struct stat path_stat;
    stat(root_path, &path_stat);
    int res = S_ISDIR(path_stat.st_mode);
    if (res == 0) {
        fprintf(stderr, "`%s` is not a directory or not a valid path.\n", root_path);
    }

    // int fd = inotify_init1(IN_CLOEXEC);
    int fd = inotify_init();
    if (fd < 0)
        perror("inotify_init()");

    pthread_t* tids = malloc(NTIMES * sizeof(pthread_t));

    int wd;

    // Create thread to add watches for each subdirectories
    while (1) {
        // Add watch on the starting directory
        printf("Added watch on %s\n", root_path);
        if ((wd = inotify_add_watch(fd, root_path, DIRECTORY_MASK)) < 0) {
            perror("inotify_add_watch");
        }
        ptr_check_thread_data* check_ptr = malloc(sizeof(*check_ptr));
        check_ptr->fd = fd;
        check_ptr->tids = tids;
        check_ptr->tid = 1;
        check_ptr->path = root_path;
        pthread_create(&tids[1], NULL, check_directory, check_ptr);
        WATCH_STATUS* results = (WATCH_STATUS*)watch(fd);
        free(results);
    }

    for (int i = 0; i < NTIMES; i++)
        free(&tids[i]);
    free(tids);

    (void)close(fd);

    return 0;
}
