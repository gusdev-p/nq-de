#pragma once

#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>

/**
 * ## Grab Keys
 * @brief init the event listeners for mouse buttons and keys pressed.
 * @param display The current XDisplay.
 * @param root The current root of the XDisplay.
 * @return void
 */
void grab_keys(Display* display, Window root) {
    XGrabButton( // super + mouse right button (move window)
        display,
        Button3, // mouse right button
        Mod4Mask, // Super (generically, windows key)
        root,
        false,
        ButtonPressMask,
        GrabModeAsync,
        GrabModeAsync,
        None,
        None
    );

    XGrabButton( // Super + mouse left button (resize window)
        display,
        Button1, // mouse left button
        Mod4Mask, // super
        root,
        false,
        ButtonPressMask,
        GrabModeAsync,
        GrabModeAsync,
        None,
        None
    );

    KeyCode q = XKeysymToKeycode(display, XK_q);
    KeyCode f4 = XKeysymToKeycode(display, XK_F4);

    XGrabKey( // super + q (kill window)
        display,
        q, // q, obviously
        Mod4Mask, // super
        root,
        true,
        GrabModeAsync,
        GrabModeAsync
    );

    XGrabKey( // super + f4 (alternative kill window)
        display,
        f4,
        Mod4Mask, // super
        root,
        true,
        GrabModeAsync,
        GrabModeAsync
    );
}