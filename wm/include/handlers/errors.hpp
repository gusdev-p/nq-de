#pragma once

#include <X11/Xlib.h>

#include <iostream>

/**
 * ## X Error Handler
 * @brief Handles basic errors in the X Server.
 * @param display The current XDisplay.
 * @param error The error to be handled.
 * @return 0
 */
int x_error_handler(Display* display, XErrorEvent* error) {
    if (error->error_code == BadAccess) {
        std::cerr << "Another WM is already running :(" << std::endl;
    }

    return 0;
}