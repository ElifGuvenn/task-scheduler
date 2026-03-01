#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <gtk/gtk.h>
#include <pthread.h>
#include <time.h>

typedef struct Task {
    int          id;
    char         task_name[100];
    char         command[256];
    int          start_delay;
    int          interval;
    time_t       next_run;
    int          is_running;
    GtkTreeRowReference *row_ref;
    struct Task *next;
} Task;

extern Task           *task_head;
extern int             id_counter;
extern pthread_mutex_t list_mutex;
extern GtkListStore   *list_store;

void  task_add(const char *name, const char *cmd, int start_delay, int interval);
void *scheduler_thread(void *arg);

#endif
