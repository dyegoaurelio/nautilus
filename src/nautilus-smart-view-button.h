/*
 * Copyright (C) 2024 The GNOME project contributors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <adwaita.h>
#include <gtk/gtk.h>

#include "nautilus-types.h"

G_BEGIN_DECLS

#define NAUTILUS_TYPE_SMART_VIEW_BUTTON (nautilus_smart_view_button_get_type())

G_DECLARE_FINAL_TYPE (NautilusSmartViewButton, nautilus_smart_view_button, NAUTILUS, SMART_VIEW_BUTTON, AdwBin)

G_END_DECLS
