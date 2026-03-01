#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "scheduler.h"

static const char *APP_CSS =
    "window { font-family: 'Ubuntu', Sans-Serif; font-size: 14px; background-color: #f0f2f5; }"
    "headerbar { min-height: 48px; background-color: #2c3e50; }"
    "box { padding: 15px; }"
    ".card { background-color: #ffffff; border-radius: 12px; border: 1px solid #dcdcdc; margin-bottom: 20px; padding: 20px; }"
    "button { background-image: none; background-color: #2980b9; color: white; border-radius: 6px; padding: 8px 16px; font-weight: bold; border: none; }"
    "button:hover { background-color: #3498db; }"
    "button:active { background-color: #1f618d; }"
    "entry { border: 1px solid #bdc3c7; border-radius: 6px; padding: 8px; background-color: #fafafa; min-height: 30px; }"
    "entry:disabled { background-color: #eec5c5; color: #7f8c8d; }"
    "label { color: #34495e; font-weight: 600; }"
    "treeview { background-color: #ffffff; border: 1px solid #dcdcdc; font-size: 13px; }"
    "treeview:selected { background-color: #3498db; color: white; }";

#define NUM_PRESET_TASKS 5

static const char *TASK_LABELS[NUM_PRESET_TASKS] = {
    "Dosya Listele (ls -l)",
    "Tarih ve Saat (date)",
    "3 Sn Bekle (Simulasyon)",
    "Diski Kontrol Et (df -h)",
    "MANUEL KOMUT GIR..."
};

static const char *TASK_COMMANDS[NUM_PRESET_TASKS] = {
    "ls -l", "date", "sleep 3", "df -h", ""
};

#define MANUAL_TASK_INDEX 4

static GtkWidget *combo_tasks;
static GtkWidget *entry_custom_command;
static GtkWidget *entry_start;
static GtkWidget *entry_interval;

static void on_combo_changed(GtkComboBox *combo, gpointer user_data) {
    (void)user_data;
    gboolean manual = (gtk_combo_box_get_active(combo) == MANUAL_TASK_INDEX);
    gtk_widget_set_sensitive(entry_custom_command, manual);
    if (manual)
        gtk_widget_grab_focus(entry_custom_command);
    else
        gtk_entry_set_text(GTK_ENTRY(entry_custom_command), "");
}

static void on_add_clicked(GtkWidget *btn, gpointer user_data) {
    (void)btn;
    (void)user_data;

    int idx = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_tasks));
    const char *start_str = gtk_entry_get_text(GTK_ENTRY(entry_start));
    const char *int_str   = gtk_entry_get_text(GTK_ENTRY(entry_interval));

    if (idx < 0 || strlen(start_str) == 0 || strlen(int_str) == 0) return;

    char final_name[100];
    char final_cmd[256];

    if (idx == MANUAL_TASK_INDEX) {
        const char *custom = gtk_entry_get_text(GTK_ENTRY(entry_custom_command));
        if (strlen(custom) == 0) return;
        g_strlcpy(final_cmd, custom, sizeof(final_cmd));
        g_snprintf(final_name, sizeof(final_name), "Ozel: %s", custom);
    } else {
        g_strlcpy(final_cmd,  TASK_COMMANDS[idx], sizeof(final_cmd));
        g_strlcpy(final_name, TASK_LABELS[idx],   sizeof(final_name));
    }

    task_add(final_name, final_cmd, atoi(start_str), atoi(int_str));

    gtk_entry_set_text(GTK_ENTRY(entry_start),    "");
    gtk_entry_set_text(GTK_ENTRY(entry_interval),  "");
    if (idx == MANUAL_TASK_INDEX)
        gtk_entry_set_text(GTK_ENTRY(entry_custom_command), "");
}

void gui_load_css(void) {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, APP_CSS, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_USER);
    g_object_unref(provider);
}

GtkWidget *gui_build_window(void) {
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(window), 750, 650);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "Gorev Zamanlayici");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header), "EG-NK-HD");
    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(card), "card");
    gtk_box_pack_start(GTK_BOX(vbox), card, FALSE, FALSE, 0);

    GtkWidget *lbl_title = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(lbl_title), "<span size='large' weight='bold'>Yeni Gorev Olustur</span>");
    gtk_box_pack_start(GTK_BOX(card), lbl_title, FALSE, FALSE, 5);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 15);
    gtk_box_pack_start(GTK_BOX(card), grid, FALSE, FALSE, 0);

    combo_tasks = gtk_combo_box_text_new();
    for (int i = 0; i < NUM_PRESET_TASKS; i++)
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_tasks), TASK_LABELS[i]);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_tasks), 0);
    g_signal_connect(combo_tasks, "changed", G_CALLBACK(on_combo_changed), NULL);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Gorev Sec:"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), combo_tasks, 1, 0, 2, 1);

    entry_custom_command = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_custom_command), "Orn: touch dosya.txt");
    gtk_widget_set_sensitive(entry_custom_command, FALSE);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Ozel Komut:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), entry_custom_command, 1, 1, 2, 1);

    entry_start = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_start), "0");
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Baslangic (sn):"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), entry_start, 1, 2, 1, 1);

    entry_interval = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_interval), "5");
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Siklik (sn):"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), entry_interval, 1, 3, 1, 1);

    GtkWidget *btn = gtk_button_new_with_label("+ Gorev Ekle");
    GtkWidget *align = gtk_alignment_new(1, 0, 0, 0);
    g_signal_connect(btn, "clicked", G_CALLBACK(on_add_clicked), NULL);
    gtk_container_add(GTK_CONTAINER(align), btn);
    gtk_grid_attach(GTK_GRID(grid), align, 0, 4, 3, 1);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(scroll), GTK_SHADOW_IN);
    gtk_box_pack_start(GTK_BOX(vbox), scroll, TRUE, TRUE, 0);

    list_store = gtk_list_store_new(6, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);

    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    GtkCellRenderer *r;

    r = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "ID", r, "text", 0, NULL);
    r = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "GOREV ADI", r, "text", 1, NULL);
    r = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "GECIKME (sn)", r, "text", 2, NULL);
    r = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "SIKLIK (sn)", r, "text", 3, NULL);
    r = gtk_cell_renderer_text_new();
    g_object_set(r, "weight", PANGO_WEIGHT_BOLD, NULL);
    GtkTreeViewColumn *col_status =
        gtk_tree_view_column_new_with_attributes("DURUM", r, "text", 4, "foreground", 5, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), col_status);

    gtk_container_add(GTK_CONTAINER(scroll), tree);

    return window;
}
