#include <gtk/gtk.h>
static GtkWidget *plugin, *chooser, *remove_btn, *view;
static void find(GtkWidget *w,gpointer data){
 if(!plugin && strstr(G_OBJECT_TYPE_NAME(w),"Launcher") && g_object_class_find_property(G_OBJECT_GET_CLASS(w),"items"))plugin=w;
 if(GTK_IS_FILE_CHOOSER_BUTTON(w))chooser=w;
 if(GTK_IS_TREE_VIEW(w))view=w;
 if(GTK_IS_BUTTON(w)&&!g_strcmp0(gtk_button_get_label(GTK_BUTTON(w)),"_Remove"))remove_btn=w;
 if(GTK_IS_CONTAINER(w))gtk_container_forall(GTK_CONTAINER(w),find,NULL);
}
static int count(void){
 GPtrArray *a;g_object_get(plugin,"items",&a,NULL);int n=a->len;g_ptr_array_unref(a);return n;
}
static gboolean test(gpointer data){
 GList *wins=gtk_window_list_toplevels();
 for(GList *l=wins;l;l=l->next)find(l->data,NULL);
 g_list_free(wins);
 g_assert_nonnull(plugin);
 g_print("TEST start %d\n",count());
 if(g_getenv("VERIFY")){g_assert_cmpint(count(),==,1);g_print("TEST restart passed\n");return FALSE;}
 for(int i=0;i<2;i++){
 g_signal_emit_by_name(plugin,"configure-plugin");
 wins=gtk_window_list_toplevels();
 for(GList *l=wins;l;l=l->next)if(!g_strcmp0(gtk_window_get_title(l->data),"Launcher"))find(l->data,NULL);
 g_list_free(wins);
 g_assert_nonnull(chooser);
 GtkWidget *d=gtk_widget_get_toplevel(chooser);
 for(int j=0;j<2;j++){
 g_assert(gtk_file_chooser_set_filename(GTK_FILE_CHOOSER(chooser),j?"/usr/share/applications/python3.13.desktop":"/usr/share/applications/vim.desktop"));
 g_signal_emit_by_name(chooser,"file-set");
 }
 GtkTreeModel *m=g_object_get_data(G_OBJECT(d),"items");
 g_assert_cmpint(gtk_tree_model_iter_n_children(m,NULL),==,2);
 int order[]={1,0};gtk_list_store_reorder(GTK_LIST_STORE(m),order);
 GtkTreeIter iter;gtk_tree_model_get_iter_first(m,&iter);
 gtk_tree_selection_select_iter(gtk_tree_view_get_selection(GTK_TREE_VIEW(view)),&iter);
 gtk_button_clicked(GTK_BUTTON(remove_btn));
 g_assert_cmpint(gtk_tree_model_iter_n_children(m,NULL),==,1);
 gtk_dialog_response(GTK_DIALOG(d),i?GTK_RESPONSE_ACCEPT:GTK_RESPONSE_CANCEL);
 g_assert_cmpint(count(),==,i);
 g_print("TEST %s passed\n",i?"save":"cancel");
 }
 return FALSE;
}
void gtk_module_init(gint *argc,gchar ***argv){if(!g_strcmp0(g_get_prgname(),"xfce4-panel"))g_timeout_add_seconds(3,test,NULL);}

