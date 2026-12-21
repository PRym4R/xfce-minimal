/* SPDX-License-Identifier: LGPL-2.1-or-later */
#include "launcher-dialog.h"
#include <glib/gi18n.h>

enum { NAME, LOCATION, N_COLUMNS };

static void
add_item (GtkFileChooserButton *chooser, GtkTreeView *view)
{
  GtkListStore *store = GTK_LIST_STORE (gtk_tree_view_get_model (view));
  GFile *file = gtk_file_chooser_get_file (GTK_FILE_CHOOSER (chooser));
  if (!file)
    return;
  GarconMenuItem *item = garcon_menu_item_new (file);
  if (item)
    {
      gchar *uri = g_file_get_uri (file);
      gtk_list_store_insert_with_values (store, NULL, -1, NAME,
                                         garcon_menu_item_get_name (item), LOCATION, uri, -1);
      g_free (uri);
      g_object_unref (item);
    }
  else
    {
      GtkWidget *error = gtk_message_dialog_new (GTK_WINDOW (gtk_widget_get_toplevel (GTK_WIDGET (view))),
                                                GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR,
                                                GTK_BUTTONS_CLOSE, "%s", _("Invalid application entry"));
      g_signal_connect (error, "response", G_CALLBACK (gtk_widget_destroy), NULL);
      gtk_widget_show (error);
    }
  g_object_unref (file);
  gtk_file_chooser_unselect_all (GTK_FILE_CHOOSER (chooser));
}

static void
remove_item (GtkButton *button, GtkTreeView *view)
{
  GtkTreeIter iter;
  GtkTreeModel *model;
  if (gtk_tree_selection_get_selected (gtk_tree_view_get_selection (view), &model, &iter))
    gtk_list_store_remove (GTK_LIST_STORE (model), &iter);
}

static void
free_value (gpointer value)
{
  g_value_unset (value);
  g_free (value);
}

static void
response (GtkDialog *dialog, gint action, LauncherPlugin *plugin)
{
  if (action == GTK_RESPONSE_ACCEPT)
    {
      GtkTreeModel *model = g_object_get_data (G_OBJECT (dialog), "items");
      GtkTreeIter iter;
      GPtrArray *items = g_ptr_array_new_with_free_func (free_value);
      for (gboolean valid = gtk_tree_model_get_iter_first (model, &iter);
           valid; valid = gtk_tree_model_iter_next (model, &iter))
        {
          GValue *value = g_new0 (GValue, 1);
          gtk_tree_model_get_value (model, &iter, LOCATION, value);
          g_ptr_array_add (items, value);
        }
      g_object_set (plugin, "items", items, NULL);
      g_ptr_array_unref (items);
    }
  gtk_widget_destroy (GTK_WIDGET (dialog));
}

void
launcher_dialog_show (LauncherPlugin *plugin)
{
  g_return_if_fail (LAUNCHER_IS_PLUGIN (plugin));
  GObject **active = launcher_plugin_get_settings_dialog_pointer (plugin);
  if (*active)
    {
      gtk_window_present (GTK_WINDOW (*active));
      return;
    }

  GtkWidget *dialog = gtk_dialog_new_with_buttons (_("Launcher"), NULL, 0,
                                                  _("_Cancel"), GTK_RESPONSE_CANCEL,
                                                  _("_Save"), GTK_RESPONSE_ACCEPT, NULL);
  *active = G_OBJECT (dialog);
  g_signal_connect (dialog, "destroy", G_CALLBACK (gtk_widget_destroyed), active);
  g_signal_connect_object (plugin, "destroy", G_CALLBACK (gtk_widget_destroy), dialog, G_CONNECT_SWAPPED);
  g_signal_connect_object (dialog, "response", G_CALLBACK (response), plugin, 0);
  gtk_window_set_default_size (GTK_WINDOW (dialog), 400, 340);
  GtkWidget *box = gtk_dialog_get_content_area (GTK_DIALOG (dialog));
  gtk_container_set_border_width (GTK_CONTAINER (box), 12);
  gtk_box_set_spacing (GTK_BOX (box), 8);
  gtk_box_pack_start (GTK_BOX (box), gtk_label_new (_("Drag applications to reorder them.")), FALSE, FALSE, 0);

  GtkListStore *store = gtk_list_store_new (N_COLUMNS, G_TYPE_STRING, G_TYPE_STRING);
  GtkWidget *view = gtk_tree_view_new_with_model (GTK_TREE_MODEL (store));
  g_object_set_data_full (G_OBJECT (dialog), "items", store, g_object_unref);
  gtk_tree_view_insert_column_with_attributes (GTK_TREE_VIEW (view), -1, _("Applications"),
                                              gtk_cell_renderer_text_new (), "text", NAME, NULL);
  gtk_tree_view_set_reorderable (GTK_TREE_VIEW (view), TRUE);
  gtk_tree_view_set_tooltip_column (GTK_TREE_VIEW (view), LOCATION);
  GtkWidget *scroll = gtk_scrolled_window_new (NULL, NULL);
  gtk_container_add (GTK_CONTAINER (scroll), view);
  gtk_box_pack_start (GTK_BOX (box), scroll, TRUE, TRUE, 0);

  GPtrArray *items;
  g_object_get (plugin, "items", &items, NULL);
  GSList *list = launcher_plugin_get_items (plugin);
  guint i = 0;
  for (GSList *li = list; li && i < items->len; li = li->next, ++i)
    gtk_list_store_insert_with_values (store, NULL, -1, NAME, garcon_menu_item_get_name (li->data),
                                       LOCATION, g_value_get_string (g_ptr_array_index (items, i)), -1);
  g_slist_free_full (list, g_object_unref);
  g_ptr_array_unref (items);

  GtkWidget *chooser = gtk_file_chooser_button_new (_("Add an application"), GTK_FILE_CHOOSER_ACTION_OPEN);
  GtkFileFilter *filter = gtk_file_filter_new ();
  gtk_file_filter_add_pattern (filter, "*.desktop");
  gtk_file_chooser_set_filter (GTK_FILE_CHOOSER (chooser), filter);
  gtk_file_chooser_set_current_folder (GTK_FILE_CHOOSER (chooser), "/usr/share/applications");
  g_signal_connect (chooser, "file-set", G_CALLBACK (add_item), view);
  GtkWidget *row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
  gtk_box_pack_start (GTK_BOX (row), gtk_label_new (_("Add")), FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (row), chooser, TRUE, TRUE, 0);
  GtkWidget *remove = gtk_button_new_with_mnemonic (_("_Remove"));
  g_signal_connect (remove, "clicked", G_CALLBACK (remove_item), view);
  gtk_box_pack_start (GTK_BOX (row), remove, FALSE, FALSE, 0);
  gtk_box_pack_start (GTK_BOX (box), row, FALSE, FALSE, 0);
  gtk_widget_show_all (dialog);
}
