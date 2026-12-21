#include <gtk/gtk.h>
static GtkWidget *tree,*down,*up,*remove_btn,*add,*props,*catalog;
static void find(GtkWidget *w,gpointer data){
 if(GTK_IS_NOTEBOOK(w)&&gtk_notebook_get_n_pages(GTK_NOTEBOOK(w))==3)
   gtk_notebook_set_current_page(GTK_NOTEBOOK(w),2);
 if(GTK_IS_TREE_VIEW(w)){
   GtkTreeModel *m=gtk_tree_view_get_model(GTK_TREE_VIEW(w));
   if(data)catalog=w;
   else if(m&&gtk_tree_model_get_n_columns(m)==6)tree=w;
 }
 if(GTK_IS_BUTTON(w)&&!data){
   const char *s=gtk_button_get_label(GTK_BUTTON(w));
   if(!g_strcmp0(s,"Move _Down"))down=w;
   if(!g_strcmp0(s,"Move _Up"))up=w;
   if(!g_strcmp0(s,"_Remove"))remove_btn=w;
   if(!g_strcmp0(s,"_Add"))add=w;
   if(!g_strcmp0(s,"_Properties"))props=w;
 }
 if(GTK_IS_CONTAINER(w))gtk_container_foreach(GTK_CONTAINER(w),find,data);
}
static GtkWidget *window_named(const char *part){
 GList *l=gtk_window_list_toplevels();GtkWidget *result=NULL;
 for(GList *i=l;i;i=i->next){
   const char *title=gtk_window_get_title(i->data);
   if(title&&strstr(title,part)&&gtk_widget_get_visible(i->data))result=i->data;
 }
 g_list_free(l);return result;
}
static void select_row(GtkWidget *w,int n){
 GtkTreePath *p=gtk_tree_path_new_from_indices(n,-1);
 gtk_tree_view_set_cursor(GTK_TREE_VIEW(w),p,NULL,FALSE);
 gtk_tree_path_free(p);
}
static gboolean confirm(gpointer data){
 GList *l=gtk_window_list_toplevels();
 for(GList *i=l;i;i=i->next)
  if(GTK_IS_DIALOG(i->data)&&gtk_widget_get_visible(i->data)&&i->data!=data)
   gtk_dialog_response(i->data,GTK_RESPONSE_YES);
 g_list_free(l);return FALSE;
}
static gboolean test(gpointer data){
 GtkWidget *win=window_named("Panel Preferences");
 g_assert_nonnull(win);find(win,NULL);
 g_assert_nonnull(tree);g_assert_nonnull(down);
 GtkTreeModel *m=gtk_tree_view_get_model(GTK_TREE_VIEW(tree));
 int n=gtk_tree_model_iter_n_children(m,NULL);
 g_print("TEST rows %d\n",n);g_assert_cmpint(n,>,2);
 if(g_getenv("REMOVE_PHASE")){
   select_row(tree,n-1);
   g_timeout_add(400,confirm,win);
   gtk_button_clicked(GTK_BUTTON(remove_btn));
   g_assert_cmpint(gtk_tree_model_iter_n_children(m,NULL),==,n-1);
   g_print("TEST removed\n");
   gtk_dialog_response(GTK_DIALOG(win),GTK_RESPONSE_CLOSE);
   return FALSE;
 }
 select_row(tree,0);
 g_assert_false(gtk_widget_get_sensitive(up));
 g_assert_true(gtk_widget_get_sensitive(down));
 gtk_button_clicked(GTK_BUTTON(down));
 g_assert_true(gtk_widget_get_sensitive(up));
 gtk_button_clicked(GTK_BUTTON(up));
 g_assert_false(gtk_widget_get_sensitive(up));
 gtk_button_clicked(GTK_BUTTON(down));
 g_print("TEST moved\n");
 gtk_button_clicked(GTK_BUTTON(add));
 GtkWidget *dlg=window_named("Add New Items");
 g_assert_nonnull(dlg);find(dlg,dlg);g_assert_nonnull(catalog);
 select_row(catalog,0);
 gtk_dialog_response(GTK_DIALOG(dlg),GTK_RESPONSE_OK);
 gtk_dialog_response(GTK_DIALOG(dlg),GTK_RESPONSE_CLOSE);
 g_print("TEST after add %d\n",gtk_tree_model_iter_n_children(m,NULL));
 g_assert_cmpint(gtk_tree_model_iter_n_children(m,NULL),==,n+1);
 gtk_dialog_response(GTK_DIALOG(win),GTK_RESPONSE_CLOSE);
 return FALSE;
}
void gtk_module_init(gint *argc,gchar ***argv){
 if(!g_strcmp0(g_get_prgname(),"xfce4-panel"))g_timeout_add_seconds(6,test,NULL);
}
