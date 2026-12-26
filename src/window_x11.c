#include "internal.h"

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/extensions/XShm.h>
#include <sys/ipc.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct OkWindow {
    Display *dpy;
    int screen;
    Window win;
    Visual *visual;
    int depth;
    GC gc;
    Atom wm_delete;
    int w, h;
    XImage *img;
    int use_shm;
    XShmSegmentInfo shminfo;
    int shmid;
    OkUiContext *ctx;
};

static int alloc_backbuffer(OkWindow *win, int w, int h) {
    win->use_shm = 0;
    win->img = NULL;
    win->shmid = -1;
    memset(&win->shminfo, 0, sizeof(win->shminfo));
    if (XShmQueryExtension(win->dpy)) {
        win->img = XShmCreateImage(win->dpy, win->visual, (unsigned)win->depth, ZPixmap,
                                   NULL, &win->shminfo, (unsigned)w, (unsigned)h);
        if (win->img) {
            win->shmid = shmget(IPC_PRIVATE, (size_t)win->img->bytes_per_line * win->img->height,
                                IPC_CREAT | 0600);
            if (win->shmid >= 0) {
                win->shminfo.shmid = win->shmid;
                win->shminfo.shmaddr = win->img->data = shmat(win->shmid, NULL, 0);
                win->shminfo.readOnly = False;
                if (win->shminfo.shmaddr != (char *)-1 && XShmAttach(win->dpy, &win->shminfo)) {
                    XSync(win->dpy, False);
                    win->use_shm = 1;
                }
            }
            if (!win->use_shm) {
                if (win->shminfo.shmaddr && win->shminfo.shmaddr != (char *)-1)
                    shmdt(win->shminfo.shmaddr);
                if (win->shmid >= 0) shmctl(win->shmid, IPC_RMID, NULL);
                XDestroyImage(win->img);
                win->img = NULL;
            }
        }
    }
    if (!win->use_shm) {
        void *buf = calloc((size_t)w * h, 4);
        if (!buf) return 0;
        win->img = XCreateImage(win->dpy, win->visual, (unsigned)win->depth, ZPixmap, 0,
                                (char *)buf, (unsigned)w, (unsigned)h, 32, 0);
        if (!win->img) { free(buf); return 0; }
    }
    win->w = w; win->h = h;
    ok_surface_init(&win->ctx->surface, w, h, (OkPixel *)win->img->data);
    return 1;
}

static void free_backbuffer(OkWindow *win) {
    if (!win->img) return;
    if (win->use_shm) {
        XShmDetach(win->dpy, &win->shminfo);
        if (win->shminfo.shmaddr) shmdt(win->shminfo.shmaddr);
        if (win->shmid >= 0) shmctl(win->shmid, IPC_RMID, NULL);
        XDestroyImage(win->img);
    } else {
        XDestroyImage(win->img);
    }
    win->img = NULL;
}

OkWindow *ok_window_open_ex(OkUiContext *ctx, int w, int h, const char *title,
                            int borderless) {
    OkWindow *win = calloc(1, sizeof(*win));
    if (!win) return NULL;
    win->ctx = ctx;
    win->dpy = XOpenDisplay(NULL);
    if (!win->dpy) {
        fprintf(stderr, "cannot open X display (set DISPLAY)\n");
        free(win);
        return NULL;
    }
    win->screen = DefaultScreen(win->dpy);
    win->visual = DefaultVisual(win->dpy, win->screen);
    win->depth = DefaultDepth(win->dpy, win->screen);
    win->win = XCreateSimpleWindow(win->dpy, RootWindow(win->dpy, win->screen),
                                   0, 0, (unsigned)w, (unsigned)h, 0, 0, 0);
    if (borderless) {
        Atom motif = XInternAtom(win->dpy, "_MOTIF_WM_HINTS", False);
        unsigned long hints[5] = { 2, 0, 0, 0, 0 }; /* MWM_HINTS_DECORATIONS=0 */
        XChangeProperty(win->dpy, win->win, motif, motif, 32, PropModeReplace,
                        (unsigned char *)hints, 5);
    }
    XSelectInput(win->dpy, win->win,
                 ExposureMask | StructureNotifyMask | KeyPressMask |
                 ButtonPressMask | ButtonReleaseMask | PointerMotionMask |
                 FocusChangeMask);
    win->wm_delete = XInternAtom(win->dpy, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(win->dpy, win->win, &win->wm_delete, 1);
    XStoreName(win->dpy, win->win, title);
    win->gc = XCreateGC(win->dpy, win->win, 0, NULL);
    if (!alloc_backbuffer(win, w, h)) {
        fprintf(stderr, "cannot allocate backbuffer\n");
        XFreeGC(win->dpy, win->gc);
        XDestroyWindow(win->dpy, win->win);
        XCloseDisplay(win->dpy);
        free(win);
        return NULL;
    }
    XMapWindow(win->dpy, win->win);
    XFlush(win->dpy);
    ctx->width = w; ctx->height = h;
    return win;
}

OkWindow *ok_window_open(OkUiContext *ctx, int w, int h, const char *title) {
    return ok_window_open_ex(ctx, w, h, title, 0);
}

void ok_window_move(OkWindow *win, int x, int y) {
    if (!win || !win->dpy || !win->win) return;
    XMoveWindow(win->dpy, win->win, x, y);
    XFlush(win->dpy);
}

void ok_window_get_root_xy(OkWindow *win, int *x, int *y) {
    int rx = 0, ry = 0;
    Window child = 0;
    if (win && win->dpy && win->win) {
        XTranslateCoordinates(win->dpy, win->win, DefaultRootWindow(win->dpy),
                              0, 0, &rx, &ry, &child);
    }
    if (x) *x = rx;
    if (y) *y = ry;
}

void ok_window_present(OkWindow *win) {
    if (!win || !win->img) return;
    if (win->use_shm) {
        XShmPutImage(win->dpy, win->win, win->gc, win->img, 0, 0, 0, 0,
                     (unsigned)win->w, (unsigned)win->h, False);
    } else {
        XPutImage(win->dpy, win->win, win->gc, win->img, 0, 0, 0, 0,
                  (unsigned)win->w, (unsigned)win->h);
    }
    XFlush(win->dpy);
}

static uint32_t x11_utf8_next(const char **ps) {
    const unsigned char *s = (const unsigned char *)*ps;
    if (!*s) return 0;
    uint32_t cp;
    if (s[0] < 0x80) { cp = s[0]; *ps += 1; }
    else if ((s[0] & 0xE0) == 0xC0 && s[1]) {
        cp = ((uint32_t)(s[0] & 0x1F) << 6) | (s[1] & 0x3F);
        *ps += 2;
    } else if ((s[0] & 0xF0) == 0xE0 && s[1] && s[2]) {
        cp = ((uint32_t)(s[0] & 0x0F) << 12) | ((uint32_t)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
        *ps += 3;
    } else {
        cp = s[0];
        *ps += 1;
    }
    return cp;
}

static int window_redraw(OkWindow *win) {
    OkUiContext *ctx = win->ctx;
    if (!ctx->running) return 0;
    ok_ui_render(ctx);
    ok_window_present(win);
    return 1;
}

int ok_window_step(OkWindow *win, int timeout_ms) {
    if (!win || !win->dpy || !win->ctx) return -1;
    OkUiContext *ctx = win->ctx;
    Display *dpy = win->dpy;
    if (XPending(dpy) == 0) {
        if (timeout_ms == 0) return 0;
        int fd = ConnectionNumber(dpy);
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(fd, &fds);
        struct timeval tv;
        struct timeval *ptv = NULL;
        if (timeout_ms > 0) {
            tv.tv_sec = timeout_ms / 1000;
            tv.tv_usec = (timeout_ms % 1000) * 1000;
            ptv = &tv;
        }
        int r = select(fd + 1, &fds, NULL, NULL, ptv);
        if (r <= 0) return 0;
    }
    XEvent ev;
    XNextEvent(dpy, &ev);
    int redraw = 0;
    switch (ev.type) {
        case Expose:
            if (ev.xexpose.count == 0) redraw = 1;
            break;
        case ConfigureNotify: {
            int nw = ev.xconfigure.width, nh = ev.xconfigure.height;
            if (nw != win->w || nh != win->h) {
                free_backbuffer(win);
                if (!alloc_backbuffer(win, nw, nh)) { ctx->running = 0; break; }
                ok_ui_resize(ctx, nw, nh);
                redraw = 1;
            }
            break;
        }
        case MotionNotify:
            ok_ui_pointer_motion(ctx, ev.xmotion.x, ev.xmotion.y);
            redraw = 1;
            break;
        case ButtonPress:
            if (ev.xbutton.button == Button1) {
                ok_ui_pointer_motion(ctx, ev.xbutton.x, ev.xbutton.y);
                ok_ui_pointer_down(ctx, ev.xbutton.x, ev.xbutton.y);
                redraw = 1;
            } else if (ev.xbutton.button == Button4 || ev.xbutton.button == Button5) {
                if (ok_ui_wheel(ctx, ev.xbutton.x, ev.xbutton.y,
                                ev.xbutton.button == Button4 ? -1 : 1))
                    redraw = 1;
            }
            break;
        case ButtonRelease:
            if (ev.xbutton.button == Button1) {
                ok_ui_pointer_up(ctx, ev.xbutton.x, ev.xbutton.y);
                redraw = 1;
            }
            break;
        case KeyPress: {
            char buf[16] = { 0 };
            KeySym ks = 0;
            int n = XLookupString(&ev.xkey, buf, sizeof(buf) - 1, &ks, NULL);
            if (ks == XK_Escape) {
                if (ok_ui_popup_open(ctx)) ok_ui_close_popup(ctx);
                else if (!ctx->on_close_request) ctx->running = 0;
                redraw = 1;
                break;
            }
            if (ks == XK_Tab || ks == XK_ISO_Left_Tab) {
                ok_ui_key_tab(ctx, (ev.xkey.state & ShiftMask) || ks == XK_ISO_Left_Tab);
            } else if (ctx->focused && ctx->focused->on_key) {
                int key = OK_KEY_NONE;
                uint32_t cp = 0;
                switch (ks) {
                    case XK_BackSpace: key = OK_KEY_BACKSPACE; break;
                    case XK_Delete: key = OK_KEY_DELETE; break;
                    case XK_Return: case XK_KP_Enter: key = OK_KEY_RETURN; break;
                    case XK_Left: key = OK_KEY_LEFT; break;
                    case XK_Right: key = OK_KEY_RIGHT; break;
                    case XK_Up: key = OK_KEY_UP; break;
                    case XK_Down: key = OK_KEY_DOWN; break;
                    case XK_Home: key = OK_KEY_HOME; break;
                    case XK_End: key = OK_KEY_END; break;
                    default:
                        if (n > 0) {
                            const char *p = buf;
                            cp = x11_utf8_next(&p);
                            key = OK_KEY_CHAR;
                        }
                        break;
                }
                if (key != OK_KEY_NONE) ctx->focused->on_key(ctx->focused, key, cp);
            } else if (ks == XK_BackSpace) ok_ui_key_backspace(ctx);
            else if (ks == XK_Return || ks == XK_KP_Enter) {
                ok_ui_key_activate(ctx);
            } else if (ks == XK_space && (!ctx->focused || ctx->focused->type != OK_WIDGET_ENTRY)) {
                ok_ui_key_activate(ctx);
            } else if (n > 0) {
                const char *p = buf;
                uint32_t cp = x11_utf8_next(&p);
                if (cp >= 32) ok_ui_key_char(ctx, cp);
            }
            redraw = 1;
            break;
        }
        case ClientMessage:
            if ((Atom)ev.xclient.data.l[0] == win->wm_delete) {
                if (ctx->on_close_request && ctx->on_close_request(ctx)) {
                    /* handler blocked the close */
                } else {
                    ctx->running = 0;
                }
            }
            break;
        default:
            break;
    }
    if (redraw) window_redraw(win);
    return 1;
}

void ok_window_run(OkWindow *win) {
    if (!win) return;
    OkUiContext *ctx = win->ctx;
    ctx->running = 1;
    window_redraw(win);
    while (ctx->running) {
        if (ok_window_step(win, -1) < 0) break;
    }
}

void ok_window_hide(OkWindow *win) {
    if (!win || !win->dpy) return;
    XUnmapWindow(win->dpy, win->win);
    XFlush(win->dpy);
    if (win->ctx) win->ctx->running = 0;
}

void ok_window_show(OkWindow *win) {
    if (!win || !win->dpy) return;
    if (win->ctx) win->ctx->running = 1;
    XMapWindow(win->dpy, win->win);
    XFlush(win->dpy);
}

int ok_window_pending(OkWindow *win) {
    if (!win || !win->dpy) return 0;
    return XPending(win->dpy) > 0;
}

void ok_window_destroy(OkWindow *win) {
    if (!win) return;
    free_backbuffer(win);
    if (win->gc) XFreeGC(win->dpy, win->gc);
    if (win->win) XDestroyWindow(win->dpy, win->win);
    if (win->dpy) XCloseDisplay(win->dpy);
    free(win);
}