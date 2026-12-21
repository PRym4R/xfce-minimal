/* No-op thumbnailer for backdrop-only builds; previews fall back to direct loading. */

#include "xfdesktop-thumbnailer.h"
#include "xfdesktop-marshal.h"

struct _XfdesktopThumbnailer {
    GObject parent_instance;
};

G_DEFINE_FINAL_TYPE(XfdesktopThumbnailer, xfdesktop_thumbnailer, G_TYPE_OBJECT)

static void
xfdesktop_thumbnailer_class_init(XfdesktopThumbnailerClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS(klass);

    g_signal_new("thumbnail-ready",
                 G_OBJECT_CLASS_TYPE(object_class),
                 G_SIGNAL_RUN_LAST,
                 0,
                 NULL, NULL,
                 xfdesktop_marshal_VOID__STRING_STRING,
                 G_TYPE_NONE, 2,
                 G_TYPE_STRING, G_TYPE_STRING);
}

static void
xfdesktop_thumbnailer_init(XfdesktopThumbnailer *thumbnailer)
{
    (void)thumbnailer;
}

XfdesktopThumbnailer *
xfdesktop_thumbnailer_new(void)
{
    return g_object_new(XFDESKTOP_TYPE_THUMBNAILER, NULL);
}

gboolean
xfdesktop_thumbnailer_service_available(XfdesktopThumbnailer *thumbnailer)
{
    (void)thumbnailer;
    return FALSE;
}

gboolean
xfdesktop_thumbnailer_is_supported(XfdesktopThumbnailer *thumbnailer,
                                   gchar *file)
{
    (void)thumbnailer;
    (void)file;
    return FALSE;
}

gboolean
xfdesktop_thumbnailer_queue_thumbnail(XfdesktopThumbnailer *thumbnailer,
                                       gchar *file)
{
    (void)thumbnailer;
    (void)file;
    return FALSE;
}

void
xfdesktop_thumbnailer_dequeue_thumbnail(XfdesktopThumbnailer *thumbnailer,
                                        gchar *file)
{
    (void)thumbnailer;
    (void)file;
}

void
xfdesktop_thumbnailer_dequeue_all_thumbnails(XfdesktopThumbnailer *thumbnailer)
{
    (void)thumbnailer;
}

void
xfdesktop_thumbnailer_delete_thumbnail(XfdesktopThumbnailer *thumbnailer,
                                        gchar *src_file)
{
    (void)thumbnailer;
    (void)src_file;
}
