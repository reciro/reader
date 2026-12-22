#include "../src/watch.h"
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/inotify.h>
#include <sys/stat.h>
#include <unistd.h>

int unlink_cb(const char* fpath, const struct stat* sb, int typeflag, struct FTW* ftwbuf)
{
    (void)sb;
    (void)typeflag;
    (void)ftwbuf;
    int rv = remove(fpath);

    if (rv)
        perror(fpath);

    return rv;
}

int rmrf(char* path)
{
    return nftw(path, unlink_cb, 64, FTW_DEPTH | FTW_PHYS);
}

int main(void)
{
    char* arg = "/tmp/watch_reader";
    // TODO: Add more test cases to account for deletion/modifications/moves
    char* file = "/tmp/watch_reader/test_watch_file.txt";

    // Create directory or remove directory if exists
    struct stat st = { 0 };
    if (stat(arg, &st) == -1)
        mkdir(arg, 0700);
    else {
        rmrf(arg);
        mkdir(arg, 0700);
    }

    int fd = inotify_init();
    if (fd < 0)
        perror("inotify_init()");

    int wd;

    pthread_t* tids = malloc(sizeof(pthread_t));

    if ((wd = inotify_add_watch(fd, arg, DIRECTORY_MASK)) < 0)
        perror("inotify_add_watch");

    ptr_check_thread_data* check_ptr = malloc(sizeof(*check_ptr));
    check_ptr->fd = fd;
    check_ptr->tids = tids;
    check_ptr->tid = 1;
    check_ptr->path = arg;
    pthread_create(&tids[0], NULL, check_directory, check_ptr);
    FILE* f = fopen(file, "w");
    WATCH_STATUS* results = (WATCH_STATUS*)watch(fd);

    if (results[0] == FILE_CREATED) {
        printf("Verified file creation; SUCCESS\n");
    }

    pthread_join(tids[0], NULL);

    inotify_rm_watch(fd, wd);
    close(fd);
    fclose(f);

    free(tids);
    free(results);

    return 0;
}
