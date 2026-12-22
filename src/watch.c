#include "watch.h"

#include <dirent.h>
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include <sys/types.h>
#include <unistd.h>

void* watch(int fd)
{
    WATCH_STATUS* results = malloc(1024 * sizeof(WATCH_STATUS));

    int length;
    char buffer[BUF_LEN];

    int i = 0;

    length = read(fd, buffer, BUF_LEN);

    if (length < 0)
        perror("read");

    int rename_flag = 0;
    char prev_name[256];

    int index = 0;
    while (i < length) {
        struct inotify_event* event = (struct inotify_event*)&buffer[i];
        if (event->len) {
            const char* type = (event->mask & IN_ISDIR) ? "directory" : "file";
            if (event->mask & IN_CREATE) {
                printf("The %s '%s' was created.\n", type, event->name);
                results[index] = (event->mask & IN_ISDIR) ? DIRECTORY_CREATED : FILE_CREATED;
            } else if (event->mask & IN_DELETE) {
                printf("The %s '%s' was deleted.\n", type, event->name);
                results[index] = (event->mask & IN_ISDIR) ? DIRECTORY_DELETED : FILE_DELETED;
            } else if (event->mask & IN_MODIFY) {
                printf("The %s '%s' was modified.\n", type, event->name);
                results[index] = (event->mask & IN_ISDIR) ? DIRECTORY_MODIFIED : FILE_MODIFIED;
            } else if (event->mask & IN_MOVE) {
                // NOTE: We do not track file/directory moves properly, we treat moves to
                // different directories as a new move so we do not know the previous location
                // TODO: Use inotify_event.cookie to associate two events to check MOVE_FROM to MOVE_TO
                // which allows us to track previous and new location
                // of the file/directory
                // TODO: Get the full path to the new file/directory

                if (rename_flag) {
                    printf("%s '%s' was renamed from '%s'.\n",
                        type, event->name, prev_name);
                } else {
                    printf("%s '%s' was moved.\n", type, event->name);
                    memcpy(prev_name, event->name, sizeof(prev_name));
                }
                results[index] = (event->mask & IN_ISDIR) ? DIRECTORY_RENAMED : FILE_RENAMED;

                rename_flag = !rename_flag;
            }
        }
        index++;
        i += EVENT_SIZE + event->len;
    }
    return (void*)results;
}

void* check_directory(void* thread_data)
{
    ptr_check_thread_data ptr = *(ptr_check_thread_data*)thread_data;
    free(thread_data);
    int fd = ptr.fd;
    const char* current_path = ptr.path;
    atomic_int tid = ptr.tid;
    pthread_t* tids = ptr.tids;
    DIR* dir;
    struct dirent* ent;
    // printf("Current path: %s\n", current_path);
    if ((dir = opendir(current_path)) != NULL) {
        /* print all the files and directories within directory */
        while ((ent = readdir(dir)) != NULL) {
            if (ent->d_type == DT_DIR && strcmp(ent->d_name, ".") != 0
                && strcmp(ent->d_name, "..") != 0) {
                char check_path[1024]; // NOTE: 1024 may not be large enough for large paths)
                strcpy(check_path, current_path);
                strcat(check_path, "/");
                strcat(check_path, ent->d_name);
                int wd;
                if ((wd = inotify_add_watch(fd, check_path, DIRECTORY_MASK)) < 0) {
                    perror("inotify_add_watch");
                } else {
                    printf("Added watch on %s\n", check_path);
                    tid++;

                    // ptr_watch_thread_data* watch_ptr = malloc(sizeof(*watch_ptr));
                    // watch_ptr->fd = fd;
                    // watch_ptr->wd = wd;
                    // watch_ptr->path = strdup(check_path);
                    // pthread_create(&tids[tid], NULL, watch, watch_ptr);

                    ptr_check_thread_data* check_ptr = malloc(sizeof(*check_ptr));
                    check_ptr->fd = fd;
                    check_ptr->tid = tid;
                    check_ptr->path = check_path;
                    check_ptr->tids = tids;
                    check_directory(check_ptr);
                }
            }
        }
        closedir(dir);
    } else {
        /* could not open directory */
        perror("opendir");
    }
    return NULL;
}
