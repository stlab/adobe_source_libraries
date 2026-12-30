/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_WIDGET_ATTRIBUTES_HPP
#define ADOBE_WIDGET_ATTRIBUTES_HPP

#include <adobe/config.hpp>

#include <stlab/enum_ops.hpp>

#include <climits>
#include <cstdint>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

/*!
\defgroup widget_attributes Widget Attributes
\ingroup layout_library
*/

/*!
\ingroup widget_attributes

\brief Semantic theme settings to apply to a widget

\note
    The theme sizes (<code>theme_large_s</code> through <code>theme_mini_s</code>)\
    are mutually exclusive. A theme's adornments can be manipulated via logical
    operations.
*/

// Preserve the public enum's platform-dependent signed values and representation.
// NOLINTBEGIN(bugprone-signed-bitwise)
enum theme_t {
    /// No theme
    theme_none_s = 0,

    /// For dialogs & windows (atypical)
    theme_large_s = 1,
    /// For dialogs & windows
    theme_normal_s = 2,
    /// For palettes
    theme_small_s = 3,
    /// For palettes (atypical)
    theme_mini_s = 4,

    /// Adornment for displaying a label
    theme_adornment_label_s = 1L << 29,
    /// Adornment for displaying a number
    theme_adornment_number_s = 1L << 30,
    /// Adornment for monospacing widget text
    theme_adornment_mono_s = 1L << 31,

    /// Theme mask to obtain widget size
    theme_mask_s = theme_large_s | theme_normal_s | theme_small_s | theme_mini_s,

    /// Theme mask to obtain widget adornments
    theme_adornment_mask_s = theme_adornment_mono_s | theme_adornment_number_s |
        theme_adornment_label_s,

    /// Default theme
    theme_default_s = theme_normal_s
};
// NOLINTEND(bugprone-signed-bitwise)

/**************************************************************************************************/

auto stlab_enable_bitmask_enum(theme_t) -> std::true_type;

/**************************************************************************************************/

/*!
\ingroup widget_attributes

\brief Standard keyboard state modifiers

\note
    These are typically used by controls to specify alternate
    namings when various modifiers are held down to denote different
    behaviors
*/

enum modifiers_t : std::uint32_t {
    /// No modifiers
    modifiers_none_s = 0,

    /// Left-shift key (if applicable)
    modifiers_left_shift_s = 1U << 0U,

    /// Right-shift key (if applicable)
    modifiers_right_shift_s = 1U << 1U,

    /// Left-option (or alt) key (if applicable)
    modifiers_left_option_s = 1U << 2U,

    /// Right-option (or alt) key (if applicable)
    modifiers_right_option_s = 1U << 3U,

    /// Left-control key (if applicable)
    modifiers_left_control_s = 1U << 4U,

    /// Right-control key (if applicable)
    modifiers_right_control_s = 1U << 5U,

    /// Caps lock key
    modifiers_caps_lock_s = 1U << 6U,

    /// Any command key
    modifiers_any_command_s = 1U << 7U,

    /// Any shift key
    modifiers_any_shift_s =
            static_cast<std::underlying_type_t<modifiers_t>>(modifiers_left_shift_s) |
        static_cast<std::underlying_type_t<modifiers_t>>(modifiers_right_shift_s),

    /// Any option (or alt) key (if applicable)
    modifiers_any_option_s =
            static_cast<std::underlying_type_t<modifiers_t>>(modifiers_left_option_s) |
        static_cast<std::underlying_type_t<modifiers_t>>(modifiers_right_option_s),

    /// Any control key (if applicable)
    modifiers_any_control_s =
            static_cast<std::underlying_type_t<modifiers_t>>(modifiers_left_control_s) |
        static_cast<std::underlying_type_t<modifiers_t>>(modifiers_right_control_s),
    modifiers_all_s = UINT_MAX
};

/**************************************************************************************************/

auto stlab_enable_bitmask_enum(modifiers_t) -> std::true_type;

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
