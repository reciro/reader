#define _XOPEN_SOURCE 700

#include <errno.h>
#include <ftw.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#ifndef USE_FDS
#define USE_FDS 15
#endif

#define EVENT_SIZE (sizeof(struct inotify_event))
#define BUF_LEN (1024 * (EVENT_SIZE + 16))

#define DIRECTORY_MASK IN_MODIFY | IN_CREATE | IN_DELETE | IN_DELETE_SELF
#define NTIMES 2048 // The number of threads that we can track

typedef struct {
    int fd;
    int wd;
} ptr_thread_data;

void* watch(void* thread_data)
{
    ptr_thread_data ptr = *(ptr_thread_data*)thread_data;
    int fd = ptr.fd;
    int wd = ptr.wd;
    while (1) {
        int length;
        char buffer[BUF_LEN];

        int i = 0;

        length = read(fd, buffer, BUF_LEN);

        if (length < 0) {
            perror("read");
        }

        while (i < length) {
            printf("length: %d bits\n", length);
            struct inotify_event* event = (struct inotify_event*)&buffer[i];
            if (event->len) {
                if (event->mask & IN_CREATE) {
                    if (event->mask & IN_ISDIR) {
                        printf("The directory '%s' was created.\n", event->name);
                    } else {
                        printf("The file '%s' was created.\n", event->name);
                    }
                } else if (event->mask & IN_DELETE) {
                    if (event->mask & IN_ISDIR) {
                        printf("The directory '%s' was deleted.\n", event->name);
                    } else {
                        printf("The file '%s' was deleted.\n", event->name);
                    }
                } else if (event->mask & IN_MODIFY) {
                    if (event->mask & IN_ISDIR) {
                        printf("The directory '%s' was modified.\n", event->name);
                    } else {
                        printf("The file '%s' was modified.\n", event->name);
                    }
                }
            }
            i += EVENT_SIZE + event->len;
        }
    }
    (void)inotify_rm_watch(fd, wd);
    (void)close(fd);
}

int print_entry(const char* filepath, const struct stat* info,
    const int typeflag, struct FTW* pathinfo)
{

    if (typeflag == FTW_SL) {
        char* target;
        size_t maxlen = 1023;
        ssize_t len;

        while (1) {

            target = malloc(maxlen + 1);
            if (target == NULL)
                return ENOMEM;

            len = readlink(filepath, target, maxlen);
            if (len == (ssize_t)-1) {
                const int saved_errno = errno;
                free(target);
                return saved_errno;
            }
            if (len >= (ssize_t)maxlen) {
                free(target);
                maxlen += 1024;
                continue;
            }

            target[len] = '\0';
            break;
        }

        printf(" %s -> %s\n", filepath, target);
        free(target);

    } else if (typeflag == FTW_SLN)
        printf(" %s (dangling symlink)\n", filepath);
    else if (typeflag == FTW_F)
        printf(" %s\n", filepath);
    else if (typeflag == FTW_D || typeflag == FTW_DP)
        printf(" DIR %s/\n", filepath);
    else if (typeflag == FTW_DNR)
        printf(" %s/ (unreadable)\n", filepath);
    else
        printf(" %s (unknown)\n", filepath);

    return 0;
}

int print_directory_tree(const char* const dirpath)
{
    int result;

    /* Invalid directory path? */
    if (dirpath == NULL || *dirpath == '\0')
        return errno = EINVAL;

    result = nftw(dirpath, print_entry, USE_FDS, FTW_PHYS);
    if (result >= 0)
        errno = result;

    return errno;
}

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

    int fd;
    fd = inotify_init();
    if (fd < 0)
        perror("inotify_init()");

    // loop through `root_path` and find all subdirectories of `root_path`
    // -> Repeat for all subdirectories of `root_path` to search for `path`

    // pthread_t* tid = malloc(NTIMES * sizeof(pthread_t));
    for (int i = 0; i < 2; i++) {
        int wd;
        wd = inotify_add_watch(fd, root_path, DIRECTORY_MASK);
        ptr_thread_data ptr;
        ptr.fd = fd;
        ptr.wd = wd;
        // watch(&ptr);

        // for (int i = 0; i < NTIMES; i++)
        //     pthread_create(&tid[i], NULL, watch, &ptr);
        // for (int i = 0; i < NTIMES; i++)
        //     pthread_join(tid[i], NULL);
    }

    return 0;
}
