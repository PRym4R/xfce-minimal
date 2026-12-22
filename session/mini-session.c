// SPDX-License-Identifier: GPL-2.0-or-later
#include <gtk/gtk.h>
#include <glib-unix.h>
#include <sys/wait.h>

static GMainLoop *loop;
static GPid children[5];
static gboolean asking;
static int status;

#define CAN(name) "<method name='Can" name "'><arg type='b' direction='out'/></method>"
static const char xml[] =
    "<node><interface name='org.xfce.Session.Manager'>"
    "<method name='Logout'><arg type='b'/><arg type='b'/></method>"
    CAN("Shutdown") CAN("Restart") CAN("Suspend") CAN("Hibernate") CAN("HybridSleep")
    "</interface></node>";

static gboolean stop(gpointer data) {
    g_main_loop_quit(loop);
    return G_SOURCE_CONTINUE;
}

static void exited(GPid pid, gint code, gpointer data) {
    GPid *slot = data;
    *slot = 0;
    if (slot == children) {
        status = 1;
        stop(NULL);
    }
}

static void launch(int i, char **args) {
    GError *error = NULL;
    if (!g_spawn_async(NULL, args, NULL, G_SPAWN_SEARCH_PATH | G_SPAWN_DO_NOT_REAP_CHILD,
                       NULL, NULL, &children[i], &error))
        g_error("%s", error->message);
    g_child_watch_add(children[i], exited, &children[i]);
}

static void response(GtkDialog *dialog, gint result, gpointer data) {
    gtk_widget_destroy(GTK_WIDGET(dialog));
    asking = FALSE;
    if (result == GTK_RESPONSE_OK)
        stop(NULL);
}

static void call(GDBusConnection *bus, const char *sender, const char *path,
                 const char *iface, const char *method, GVariant *args,
                 GDBusMethodInvocation *request, gpointer data) {
    if (g_str_has_prefix(method, "Can")) {
        g_dbus_method_invocation_return_value(request, g_variant_new("(b)", FALSE));
        return;
    }
    gboolean prompt, save;
    g_variant_get(args, "(bb)", &prompt, &save);
    g_dbus_method_invocation_return_value(request, NULL);
    if (!prompt) {
        stop(NULL);
    } else if (!asking) {
        asking = TRUE;
        gtk_init(NULL, NULL);
        GtkWidget *dialog = gtk_message_dialog_new(NULL, 0, GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK_CANCEL, "Log out? Unsaved work may be lost.");
        gtk_dialog_set_default_response(GTK_DIALOG(dialog), GTK_RESPONSE_CANCEL);
        g_signal_connect(dialog, "response", G_CALLBACK(response), NULL);
        gtk_widget_show(dialog);
    }
}

static void start(GDBusConnection *bus, const char *name, gpointer data) {
    static const GDBusInterfaceVTable handlers = { .method_call = call };
    GDBusNodeInfo *info = g_dbus_node_info_new_for_xml(xml, NULL);
    if (!info || !g_dbus_connection_register_object(bus, "/org/xfce/SessionManager",
            info->interfaces[0], &handlers, NULL, NULL, NULL))
        g_error("Cannot register session manager");
    launch(0, (char*[]){"xfwm4", NULL});
    launch(1, (char*[]){"xfsettingsd", "--no-daemon", NULL});
    launch(2, (char*[]){"xfdesktop", NULL});
    launch(3, (char*[]){"xfce4-panel", NULL});
    if (g_file_test("/usr/bin/xfce4-screensaver", G_FILE_TEST_IS_EXECUTABLE))
        launch(4, (char*[]){"/usr/bin/xfce4-screensaver", "--no-daemon", NULL});
}

static void lost(GDBusConnection *bus, const char *name, gpointer data) {
    status = 1;
    stop(NULL);
}

int main(void) {
    loop = g_main_loop_new(NULL, FALSE);
    g_unix_signal_add(SIGTERM, stop, NULL);
    g_unix_signal_add(SIGHUP, stop, NULL);
    g_bus_own_name(G_BUS_TYPE_SESSION, "org.xfce.SessionManager",
                   G_BUS_NAME_OWNER_FLAGS_DO_NOT_QUEUE, NULL, start, lost, NULL, NULL);
    g_main_loop_run(loop);
    GDBusConnection *bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    if (bus) g_dbus_connection_flush_sync(bus, NULL, NULL);
    for (int i = 4; i >= 0; --i)
        if (children[i] > 0) kill(children[i], SIGTERM);
    for (int n = 0; n < 100; n++) {
        pid_t p = waitpid(-1, NULL, WNOHANG);
        if (p < 0) break;
        if (!p) g_usleep(20000);
    }
    return status;
}
