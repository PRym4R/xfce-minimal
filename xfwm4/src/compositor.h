/* Lean build: compositor removed entirely. Stubs keep call sites compiling. */
#ifndef INC_COMPOSITOR_H
#define INC_COMPOSITOR_H

#include <X11/Xlib.h>
#include <glib.h>

typedef struct _ScreenInfo ScreenInfo;
typedef struct _DisplayInfo DisplayInfo;
typedef struct _Client Client;
struct _XfwmEventButton;

static inline gboolean compositorIsUsable (DisplayInfo *d) { (void)d; return FALSE; }
static inline gboolean compositorIsActive (ScreenInfo *s) { (void)s; return FALSE; }
static inline void compositorAddWindow (DisplayInfo *d, Window id, Client *c) { (void)d; (void)id; (void)c; }
static inline void compositorSetClient (DisplayInfo *d, Window id, Client *c) { (void)d; (void)id; (void)c; }
static inline void compositorRemoveWindow (DisplayInfo *d, Window id) { (void)d; (void)id; }
static inline void compositorResizeWindow (DisplayInfo *d, Window id, int x, int y, int w, int h) { (void)d; (void)id; (void)x; (void)y; (void)w; (void)h; }
static inline Pixmap compositorGetWindowPixmapAtSize (ScreenInfo *s, Window id, guint *w, guint *h) { (void)s; (void)id; (void)w; (void)h; return None; }
static inline gboolean compositorManageScreen (ScreenInfo *s) { (void)s; return FALSE; }
static inline void compositorUnmanageScreen (ScreenInfo *s) { (void)s; }
static inline void compositorActivateScreen (ScreenInfo *s, gboolean active) { (void)s; (void)active; }
static inline void compositorUpdateScreenSize (ScreenInfo *s) { (void)s; }
static inline void compositorHandleEvent (DisplayInfo *d, XEvent *ev) { (void)d; (void)ev; }
static inline void compositorAddAllWindows (ScreenInfo *s) { (void)s; }
static inline void compositorRebuildScreen (ScreenInfo *s) { (void)s; }
static inline void compositorWindowSetOpacity (DisplayInfo *d, Window id, guint32 opacity) { (void)d; (void)id; (void)opacity; }
static inline void compositorSetVblankMode (ScreenInfo *s, gint mode) { (void)s; (void)mode; }
static inline gint compositorParseVblankMode (const gchar *v) { (void)v; return 0; }
static inline gboolean compositorHandleSetOpacity (DisplayInfo *d, Window id, guint opacity) { (void)d; (void)id; (void)opacity; return FALSE; }
static inline void compositorZoomIn (ScreenInfo *s, void *e) { (void)s; (void)e; }
static inline void compositorZoomOut (ScreenInfo *s, void *e) { (void)s; (void)e; }
#endif
