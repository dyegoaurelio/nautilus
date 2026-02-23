/*
 * Copyright (C) 2024 The GNOME project contributors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "nautilus-smart-view-button.h"

#include "nautilus-window-slot.h"

struct _NautilusSmartViewButton
{
    AdwBin parent_instance;

    NautilusWindowSlot *window_slot;
};

G_DEFINE_FINAL_TYPE (NautilusSmartViewButton, nautilus_smart_view_button, ADW_TYPE_BIN);

enum
{
    PROP_0,
    PROP_WINDOW_SLOT,
    N_PROPS
};

static GParamSpec *properties[N_PROPS];

static void
disconnect_slot_signals (NautilusSmartViewButton *self)
{
    if (self->window_slot == NULL)
    {
        return;
    }

    g_signal_handlers_disconnect_by_func (self->window_slot,
                                          G_CALLBACK (g_object_notify),
                                          self);
}

static void
nautilus_smart_view_button_set_window_slot (NautilusSmartViewButton *self,
                                            NautilusWindowSlot      *window_slot)
{
    g_return_if_fail (NAUTILUS_IS_SMART_VIEW_BUTTON (self));
    g_return_if_fail (window_slot == NULL || NAUTILUS_IS_WINDOW_SLOT (window_slot));

    if (self->window_slot == window_slot)
    {
        return;
    }

    disconnect_slot_signals (self);

    self->window_slot = window_slot;

    g_object_notify_by_pspec (G_OBJECT (self), properties[PROP_WINDOW_SLOT]);
}

static void
nautilus_smart_view_button_get_property (GObject    *object,
                                         guint       prop_id,
                                         GValue     *value,
                                         GParamSpec *pspec)
{
    NautilusSmartViewButton *self = NAUTILUS_SMART_VIEW_BUTTON (object);

    switch (prop_id)
    {
        case PROP_WINDOW_SLOT:
        {
            g_value_set_object (value, G_OBJECT (self->window_slot));
            break;
        }

        default:
        {
            G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
        }
    }
}

static void
nautilus_smart_view_button_set_property (GObject      *object,
                                         guint         prop_id,
                                         const GValue *value,
                                         GParamSpec   *pspec)
{
    NautilusSmartViewButton *self = NAUTILUS_SMART_VIEW_BUTTON (object);

    switch (prop_id)
    {
        case PROP_WINDOW_SLOT:
        {
            nautilus_smart_view_button_set_window_slot (self, NAUTILUS_WINDOW_SLOT (g_value_get_object (value)));
            break;
        }

        default:
        {
            G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
        }
    }
}

static void
nautilus_smart_view_button_dispose (GObject *obj)
{
    NautilusSmartViewButton *self = NAUTILUS_SMART_VIEW_BUTTON (obj);

    adw_bin_set_child (ADW_BIN (self), NULL);
    gtk_widget_dispose_template (GTK_WIDGET (self), NAUTILUS_TYPE_SMART_VIEW_BUTTON);

    G_OBJECT_CLASS (nautilus_smart_view_button_parent_class)->dispose (obj);
}

static void
nautilus_smart_view_button_finalize (GObject *obj)
{
    NautilusSmartViewButton *self = NAUTILUS_SMART_VIEW_BUTTON (obj);

    if (self->window_slot != NULL)
    {
        g_signal_handlers_disconnect_by_data (self->window_slot, self);
        self->window_slot = NULL;
    }

    G_OBJECT_CLASS (nautilus_smart_view_button_parent_class)->finalize (obj);
}

static void
nautilus_smart_view_button_class_init (NautilusSmartViewButtonClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS (klass);
    GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

    object_class->dispose = nautilus_smart_view_button_dispose;
    object_class->finalize = nautilus_smart_view_button_finalize;
    object_class->get_property = nautilus_smart_view_button_get_property;
    object_class->set_property = nautilus_smart_view_button_set_property;

    properties[PROP_WINDOW_SLOT] = g_param_spec_object ("window-slot",
                                                        NULL, NULL,
                                                        NAUTILUS_TYPE_WINDOW_SLOT,
                                                        G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

    g_object_class_install_properties (object_class, N_PROPS, properties);

    gtk_widget_class_set_template_from_resource (widget_class,
                                                 "/org/gnome/nautilus/ui/nautilus-smart-view-button.ui");
}

static void
nautilus_smart_view_button_init (NautilusSmartViewButton *self)
{
    gtk_widget_init_template (GTK_WIDGET (self));
}
