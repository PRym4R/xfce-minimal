/*
 *  Copyright (c) 2024 Brian Tarricone <brian@tarricone.org>
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software Foundation,
 *  Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA
 */

#ifndef __XFDESKTOP_KEYBOARD_SHORTCUTS_H__
#define __XFDESKTOP_KEYBOARD_SHORTCUTS_H__

#include <libxfce4ui/libxfce4ui.h>

G_BEGIN_DECLS

typedef void (*ShortcutActionFixupFunc)(XfceGtkActionEntry *entry);

typedef enum {
    XFCE_DESKTOP_ACTION_RELOAD,
    XFCE_DESKTOP_ACTION_RELOAD_ALT_1,
    XFCE_DESKTOP_ACTION_RELOAD_ALT_2,
    XFCE_DESKTOP_ACTION_POPUP_PRIMARY_MENU,
    XFCE_DESKTOP_ACTION_POPUP_PRIMARY_MENU_ALT_1,
    XFCE_DESKTOP_ACTION_POPUP_SECONDARY_MENU,
    XFCE_DESKTOP_ACTION_POPUP_SECONDARY_MENU_ALT_1,
    XFCE_DESKTOP_ACTION_NEXT_BACKGROUND,
} XfceDesktopActions;



void xfdesktop_keyboard_shortcuts_init(void);
void xfdesktop_keyboard_shortcuts_save(void);
void xfdesktop_keyboard_shortcuts_shutdown(void);

XfceGtkActionEntry *xfdesktop_get_desktop_actions(ShortcutActionFixupFunc fixup_func,
                                                  gsize *n_actions);


G_END_DECLS

#endif /* __XFDESKTOP_KEYBOARD_SHORTCUTS_H__ */
