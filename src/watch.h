#ifndef WATCH_H
#define WATCH_H

#define _XOPEN_SOURCE 700
#define _DEFAULT_SOURCE

#include <pthread.h>
#include <stdatomic.h>

#define EVENT_SIZE (sizeof(struct inotify_event))
#define BUF_LEN (1024 * (EVENT_SIZE + 16))

#define DIRECTORY_MASK IN_MODIFY | IN_CREATE | IN_DELETE | IN_DELETE_SELF | IN_MOVED_FROM
#define NTIMES 2049 // The number of threads that we can track
#define RESULTS_LIMIT 1024

/// Struct for each individual watch
typedef struct {
    const char* path;
    int fd;
    int wd;
} ptr_watch_thread_data;

/// Struct for each pass of check_directory
typedef struct {
    const char* path;
    int fd;
    atomic_int tid;
    pthread_t* tids;
} ptr_check_thread_data;

/// Enum to handle the different events inotify can watch for
typedef enum {
    FILE_MODIFIED,
    DIRECTORY_MODIFIED,

    FILE_DELETED,
    DIRECTORY_DELETED,

    FILE_CREATED,
    DIRECTORY_CREATED,

    FILE_RENAMED,
    DIRECTORY_RENAMED,
} WATCH_STATUS;

/// Handles and gets the event read from the inotify stream
void* watch(int fd);

/// Traverses through directories and adds a watch to them
void* check_directory(void* thread_data);

#endif
