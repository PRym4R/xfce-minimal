#ifndef __PANEL_PLUGIN_EXTERNAL_H__
#define __PANEL_PLUGIN_EXTERNAL_H__
#include <gtk/gtk.h>
#include "libxfce4panel/libxfce4panel.h"
G_BEGIN_DECLS
#define PANEL_TYPE_PLUGIN_EXTERNAL (panel_plugin_external_get_type())
G_DECLARE_DERIVABLE_TYPE (PanelPluginExternal, panel_plugin_external, PANEL, PLUGIN_EXTERNAL, GtkBox)
struct _PanelPluginExternalClass { GtkBoxClass __parent__; };
static inline gboolean panel_plugin_external_pointer_is_outside (gpointer p){(void)p; return TRUE;}
static inline gboolean panel_plugin_external_get_embedded (gpointer p){(void)p; return TRUE;}
static inline GPid panel_plugin_external_get_pid (PanelPluginExternal *p){(void)p; return 0;}
static inline void panel_plugin_external_set_opacity (PanelPluginExternal *p, gdouble o){(void)p;(void)o;}
static inline void panel_plugin_external_set_background_color (PanelPluginExternal *p, const GdkRGBA *c){(void)p;(void)c;}
static inline void panel_plugin_external_set_background_image (PanelPluginExternal *p, const gchar *img){(void)p;(void)img;}
static inline void panel_plugin_external_set_geometry (PanelPluginExternal *p, GdkRectangle *g){(void)p;(void)g;}
static inline void panel_plugin_external_queue_add (PanelPluginExternal *p, const gchar *s){(void)p;(void)s;}
G_END_DECLS
#endif
