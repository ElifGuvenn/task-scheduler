#include <gtk/gtk.h>
#include <pthread.h>
#include "scheduler.h"
#include "gui.h"

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    pthread_t scheduler_tid;
    pthread_create(&scheduler_tid, NULL, scheduler_thread, NULL);
    pthread_detach(scheduler_tid);

    gui_load_css();

    GtkWidget *window = gui_build_window();
    gtk_widget_show_all(window);

    gtk_main();

    return 0;
}