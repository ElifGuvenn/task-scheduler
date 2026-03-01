#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "scheduler.h"

Task           *task_head  = NULL;
int             id_counter = 1;
pthread_mutex_t list_mutex = PTHREAD_MUTEX_INITIALIZER;
GtkListStore   *list_store = NULL;

typedef struct {
    GtkTreeRowReference *row_ref;
    char status_text[64];
    char color[20];
} GuiUpdateData;

static gboolean _gui_update_cb(gpointer data) {
    GuiUpdateData *upd  = (GuiUpdateData *)data;
    GtkTreePath   *path = gtk_tree_row_reference_get_path(upd->row_ref);
    GtkTreeIter    iter;
    if (path && gtk_tree_model_get_iter(GTK_TREE_MODEL(list_store), &iter, path)) {
        gtk_list_store_set(list_store, &iter, 4, upd->status_text, 5, upd->color, -1);
        gtk_tree_path_free(path);
    }
    free(upd);
    return G_SOURCE_REMOVE;
}

static void _send_status(Task *task, const char *status, const char *color) {
    GuiUpdateData *upd = malloc(sizeof(GuiUpdateData));
    upd->row_ref = task->row_ref;
    g_strlcpy(upd->status_text, status, sizeof(upd->status_text));
    g_strlcpy(upd->color, color, sizeof(upd->color));
    gdk_threads_add_idle(_gui_update_cb, upd);
}

static void *worker_thread(void *arg) {
    Task *task = (Task *)arg;
    _send_status(task, "CALISIYOR", "#27ae60");
    printf("[WORKER] Starting: %s\n", task->task_name);
    system(task->command);
    printf("[WORKER] Finished: %s\n", task->task_name);
    pthread_mutex_lock(&list_mutex);
    task->next_run   = time(NULL) + task->interval;
    task->is_running = 0;
    pthread_mutex_unlock(&list_mutex);
    _send_status(task, "BEKLIYOR", "#e67e22");
    return NULL;
}

void *scheduler_thread(void *arg) {
    (void)arg;
    while (1) {
        time_t now = time(NULL);
        pthread_mutex_lock(&list_mutex);
        for (Task *t = task_head; t != NULL; t = t->next) {
            if (now >= t->next_run && t->is_running == 0) {
                t->is_running = 1;
                pthread_t tid;
                pthread_create(&tid, NULL, worker_thread, t);
                pthread_detach(tid);
            }
        }
        pthread_mutex_unlock(&list_mutex);
        sleep(1);
    }
    return NULL;
}

void task_add(const char *name, const char *cmd, int start_delay, int interval) {
    Task *t = calloc(1, sizeof(Task));
    t->id          = id_counter++;
    t->start_delay = start_delay;
    t->interval    = interval;
    t->next_run    = time(NULL) + start_delay;
    t->is_running  = 0;
    t->next        = NULL;
    g_strlcpy(t->task_name, name, sizeof(t->task_name));
    g_strlcpy(t->command,   cmd,  sizeof(t->command));

    GtkTreeIter iter;
    gtk_list_store_append(list_store, &iter);
    gtk_list_store_set(list_store, &iter,
                       0, t->id, 1, t->task_name,
                       2, start_delay, 3, interval,
                       4, "BEKLIYOR", 5, "#7f8c8d", -1);

    GtkTreePath *path = gtk_tree_model_get_path(GTK_TREE_MODEL(list_store), &iter);
    t->row_ref = gtk_tree_row_reference_new(GTK_TREE_MODEL(list_store), path);
    gtk_tree_path_free(path);

    pthread_mutex_lock(&list_mutex);
    if (task_head == NULL) {
        task_head = t;
    } else {
        Task *cur = task_head;
        while (cur->next) cur = cur->next;
        cur->next = t;
    }
    pthread_mutex_unlock(&list_mutex);
    printf("[SCHEDULER] Added: [%d] %s\n", t->id, t->task_name);
}