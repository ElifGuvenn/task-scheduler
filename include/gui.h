/**
 * @file gui.h
 * @brief GTK window construction, CSS theming, and event callbacks
 */

#ifndef GUI_H
#define GUI_H

#include <gtk/gtk.h>

/**
 * @brief Load the application CSS stylesheet into the default GTK screen.
 */
void gui_load_css(void);

/**
 * @brief Build and return the main application window (not yet shown).
 * @return Pointer to the fully-constructed GtkWindow widget.
 */
GtkWidget *gui_build_window(void);

#endif /* GUI_H */