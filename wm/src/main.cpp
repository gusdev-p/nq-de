#include <X11/Xlib.h>
#include <X11/cursorfont.h>

#include <iostream>

#include "handlers/errors.hpp"
#include "handlers/grab_keys.hpp"
#include "window_manager.hpp"
#include "io.hpp"

int main(int argc, char **argv) {
    bool verbose = false;

    for (int i = 0; i > argc; i++) {
        std::string param = argv[i];

        if (param == "--verbose" || param == "-v") {
            verbose = true;
            continue;
        }
    }

    Display* display = XOpenDisplay(nullptr);

    if (!display) {
        std::cerr << ERROR << "Failed to open X display :(" << std::endl;
        return 1;
    }

    Cursor cursor = XCreateFontCursor(
        display,
        XC_left_ptr
    );
    
    Window root = DefaultRootWindow(display);
    
    if (verbose) std::cout << SUCCESS << "Connected to X11!" << std::endl;
    if (verbose) std::cout << INFO << "Root Window: " << root << std::endl;

    XDefineCursor(display, root, cursor);

    XSetErrorHandler(x_error_handler);

    XSelectInput(
        display,
        root,
        SubstructureRedirectMask |
        SubstructureNotifyMask |
        KeyPressMask
    );

    grab_keys(display, root);

    XEvent event;

    WindowManager window_manager(display, &root, verbose);

    while (true) {
        XNextEvent(display, &event);
        window_manager.handle_event(&event);
    }
}