#pragma once

#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>
#include <X11/cursorfont.h>

#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>

#include "io.hpp"

using namespace std;

/**
 * ### Window Manager
 * @brief As the name says it manage all the windows and it events.
 * @param verbose A `bool` value that tells if the WM can print informations in the console.
 * @note The messages printed in the console are in a big quantity!
 */
class WindowManager {
    private:
        // base values
        // base variables
        unordered_map<Window, Window> windows;
        Display* display;
        Window root;
        bool verbose;

        // values for moving windows
        Window moving_window = None;

        int start_x = 0;
        int start_y = 0;

        int window_x = 0;
        int window_y = 0;

        // base values for resizing windows
        bool resizing = false;
        int start_width = 0;
        int start_height = 0;

        // cursors
        Cursor normal_cursor = XCreateFontCursor(display, XC_left_ptr);
        Cursor move_cursor = XCreateFontCursor(display, XC_fleur);
        Cursor resize_cursor = XCreateFontCursor(display, XC_bottom_right_corner);

        /**
         * ## Add Window
         * @brief receives a window and add it to the list of managed windows.
         * @param window The window to be added.
         * @return void
         */
        void add_window(Window& window) {
            windows[window] = window;
        }

        /**
         * ## Remove Window
         * @brief Receives a window UUID (basically the own window) and removes it from the list.
         * @param window The window to be removed.
         * @note All windows that are NOT in the list will NOT be managed!
         * @return void
         */
        void remove_window(Window& uuid) {
            auto it = windows.find(uuid);

            if (it == windows.end()) {
                return;
            }

            windows.erase(uuid);
        }

        /**
         * ## Close Focused Window Peacefully
         * @brief As the name says, it try to close the focused window the most peacefully way.
         * @param display The current XDisplay.
         * @param root The root of the XDisplay.
         * @return A `bool` value that represents if it supports this function, or if it was closed.
         */
        bool close_focused_window_peacefully() {
            Window focused;
            int revert;

            XGetInputFocus(display, &focused, &revert);

            if (focused == None || focused == PointerRoot || focused == root) {
                return false;
            }

            Atom wm_protocols = XInternAtom(
                display,
                "WM_PROTOCOLS",
                false
            );

            Atom wm_delete = XInternAtom(
                display,
                "WM_DELETE_WINDOW",
                false
            );

            Atom* protocols;
            int count;

            if (XGetWMProtocols(display, focused, &protocols, &count)) {
                bool supports_delete = false;

                for (int i = 0; i < count; i++) {
                    if (protocols[i] == wm_delete) {
                        supports_delete = true;
                        break;
                    }
                }

                XFree(protocols);

                if (supports_delete) {
                    XEvent event{};

                    event.xclient.type = ClientMessage;
                    event.xclient.window = focused;
                    event.xclient.message_type = wm_protocols;
                    event.xclient.format = 32;
                    event.xclient.data.l[0] = wm_delete;
                    event.xclient.data.l[1] = CurrentTime;

                    XSendEvent(
                        display,
                        focused,
                        false,
                        NoEventMask,
                        &event
                    );

                    XFlush(display);
                    return true;
                } else {
                    return false;
                }
            }
            return false;
        }

        /**
         * ## Close Window Brutally
         * @brief As the name says, it practically kills brutally the focused window.
         * @param display the current XDisplay.
         * @param root the current root of XDisplay.
         * @note using this bad boy here may delete unsaved changes on your app ;)
         * @return void
         */
        void close_window_brutally() {
            Window window;
            int reverts;

            XGetInputFocus(display, &window, &reverts);

            if (window == None) {
                return;
            }

            XDestroyWindow(display, window);
        }

    public:
        WindowManager(Display* display, Window* root, bool verbose = false): verbose(verbose), display(display), root(*root) {}

        /**
         * ## Handle Event
         * @brief Handles the specified event for the window specified.
         * @param display The current XDisplay.
         * @param event The event to be handled.
         * @note if your window is NOT in the list of manager windows, your events will be ignored.
         * @return void
         */
        void handle_event(XEvent* event) {
            switch (event->type) {
                case MapRequest: {
                    Window window = event->xmaprequest.window;
                    int revert;

                    if (verbose) cout << INFO << "New Window!" << endl;
                    if (verbose) cout << INFO << "Window UUID: '" << window << "'" << endl;

                    XMapWindow(display, window);
                    XSetInputFocus(display, window, revert, CurrentTime);
                    add_window(window);
                    if (verbose) cout << SUCCESS << "Window added to the list!" << endl;
                    break;
                }

                case ConfigureRequest: {
                    if (verbose) cout << INFO << "Window configure!" << endl;

                    auto& e = event->xconfigurerequest;

                    if (verbose) cout << WARN << "Even if the window is not in the list, we are configuring this guy here..." << endl;
                    
                    XWindowChanges changes = {
                        .x = e.x,
                        .y = e.y,
                        .width = e.width,
                        .height = e.height,
                        .border_width = e.border_width,
                        .sibling = e.above,
                        .stack_mode = e.detail
                    };
                    
                    
                    if (verbose) cout << INFO << "Window UUID: '" << e.window << "'" << endl;
                    
                    XConfigureWindow(
                        display,
                        e.window,
                        e.value_mask,
                        &changes
                    );

                    if (verbose) cout << SUCCESS << "Window configured!" << endl;
                    
                    break;
                }
                
                case KeyPress: {
                    KeySym key = XLookupKeysym(&event->xkey, 0);

                    if (event->xkey.state & Mod4Mask) {
                        cout << "delete!" << endl;
                        if (key == XK_q || key == XK_F4) {
                            if (!close_focused_window_peacefully()) {
                                if (verbose) cout << WARN << "'close-peacefully': failed miserably :/" << endl;
                                close_window_brutally();
                            }
                        }
                    }
                    break;
                }

                case ButtonPress: {
                    Window window = event->xbutton.subwindow;

                    if (event->xbutton.button == Button3 && window != None && (event->xbutton.state & Mod4Mask)) {
                        moving_window = window;

                        start_x = event->xbutton.x_root;
                        start_y = event->xbutton.y_root;

                        XWindowAttributes attr;
                        XGetWindowAttributes(display, window, &attr);

                        window_x = attr.x;
                        window_y = attr.y;

                        XRaiseWindow(display, window);

                        XGrabPointer(
                            display,
                            window,
                            false,
                            PointerMotionMask | ButtonReleaseMask,
                            GrabModeAsync,
                            GrabModeAsync,
                            None,
                            move_cursor,
                            CurrentTime
                        );
                    }
                    else if (event->xbutton.button == Button1) {
                        Window window = event->xbutton.subwindow;

                        if (window == None) {
                            break;
                        }

                        moving_window = window;
                        resizing = true;

                        start_x = event->xbutton.x_root;
                        start_y = event->xbutton.y_root;

                        XWindowAttributes attr;
                        XGetWindowAttributes(display, window, &attr);

                        start_width = attr.width;
                        start_height = attr.height;

                        XRaiseWindow(display, window);

                        XGrabPointer(
                            display,
                            window,
                            false,
                            PointerMotionMask | ButtonReleaseMask,
                            GrabModeAsync,
                            GrabModeAsync,
                            None,
                            resize_cursor,
                            CurrentTime
                        );
                    }

                    break;
                }

                case ButtonRelease: {
                    if (moving_window != None) {
                        XUngrabPointer(display, CurrentTime);
                        moving_window = None;
                        resizing = false;
                    }

                    break;
                }

                case MotionNotify: {
                    if (moving_window == None) {
                        break;
                    }

                    int dx = event->xmotion.x_root - start_x;
                    int dy = event->xmotion.y_root - start_y;

                    if (resizing) {
                        int width = max(100, start_width + dx);
                        int height = max(100, start_height + dy);

                        XResizeWindow(
                            display,
                            moving_window,
                            width,
                            height
                        );
                    } else {
                        XMoveWindow(
                            display,
                            moving_window,
                            window_x + dx,
                            window_y + dy
                        );
                    }

                    break;
                }

                case DestroyNotify: {
                    if (verbose) cout << INFO << "Window destroy!" << endl;

                    Window window = event->xdestroywindow.window;

                    if (verbose) cout << INFO << "Window UUID: '" << window << "'" << endl;

                    remove_window(window);
                    if (verbose) cout << SUCCESS << "Window removed from the list!" << endl;
                    break;
                }

                default: {
                    if (verbose) cout << WARN << "Unknown event for 'Window Manager' :/" << endl;
                    break;
                }
            }
        }
};