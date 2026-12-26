# minigui-x11

A small, source-compatible subset of the MiniGUI 5.x API implemented directly
on **Xlib**, intended as an X11 backend for WebKitHBD's HBD port.

- Depends only on **libX11** (plus libc). No MiniGUI, GTK, GLib, Cairo, or
  okuikit runtime dependency is required by this layer.
- C and C++ headers (`extern "C"`) that match the MiniGUI idioms used by HBD.
- `HWND` is the native X11 `Window` id, so `eglCreateWindowSurface()` in HBD's
  EGL code can consume it directly on an X11 EGL platform.
- Software-rendered window backbuffers with `BITBLT`/`FillBox` GDI, X11 event
  translation, timers, cursors, popup menus, and `MiniGUI.cfg` lookups.
- Cairo ARGB32 backing stores loaded via `CreateMemDCFromMyBitmap()` are
  composited as premultiplied alpha; `FillBox()` uses straight alpha.

## Layout

```
include/minigui/{common,minigui,gdi,window,control}.h
include/cairo/cairo-minigui.h     # empty compatibility stub
src/mg_window.c                   # windows, event loop, timers, focus/capture
src/mg_gdi.c                      # ARGB32 DCs, window backbuffer, XPutImage
src/mg_misc.c                     # cursors, popup menus, MiniGUI.cfg parser
tests/test_mg_x11.c               # live Xvfb integration test
tests/test_hbd_api_surface.cpp    # compile-only HBD idiom probe
tests/run_tests.sh                # starts a private Xvfb display
tools/make-cairohbd-shim.sh       # lets FindCairoHBD accept system Cairo
```

## Build and test

```sh
make
make test
```

`make test` starts a private `Xvfb` display, creates windows through the
MiniGUI API, verifies real X11 paint output, synthetic mouse/key input,
coordinate conversion, timers, memory DC blitting, cursors, menus and config
parsing.

Install into a staging prefix (for HBD's CMake `pkg-config` lookup):

```sh
make install PREFIX=/path/to/minigui-x11-prefix
```

This installs `libminigui-x11.a`, the `libminigui.a`/`libminigui_.a` archive
aliases expected by WebKit's `FindMiniGUI.cmake`, headers, and `minigui.pc`
(version 5.2.0, `runmode=processes`).

## HBD port usage

Point HBD's CMake at the staging prefix and build the HBD port:

```sh
PKG_CONFIG_PATH=/path/to/minigui-x11-prefix/lib/pkgconfig \
cmake -DPORT=HBD ... -B build
```

Verified with WebKitHBD's own `Source/cmake/FindMiniGUI.cmake`: it reports
`minigui` version 5.2.0, runtime mode `processes`, resolves `MiniGUI::MiniGUI`
to `libminigui_.a`, and links a C++ client.

HBD's `CairoHBD` prerequisite is a separately packaged Cairo fork
(`FindCairoHBD.cmake`). HBD's current sources only use standard Cairo API, so
when system Cairo is available it can be exposed to CMake without rebuilding
the fork:

```sh
tools/make-cairohbd-shim.sh /path/to/cairohbd-shim
cmake -DCMAKE_PREFIX_PATH=/path/to/cairohbd-shim -DPORT=HBD ... -B build
```

This creates only `lib/libcairohbd.so -> system libcairo`, and FindCairoHBD
resolves system Cairo headers from the normal include path.

### Implemented surface (derived from HBD's MiniGUI references)

- **Types/constants**: `HWND`, `HDC`, `HCURSOR`, `HMENU`, `RECT`, `POINT`,
  `MSG`, `WNDCLASS`, `MAINWINCREATE`, `MENUITEMINFO`, `MYBITMAP`, `GAL_Color`,
  `gal_pixel`, `LRESULT`, `WPARAM`, `LPARAM`, `DWORD`, `LINT`, `COLOR_*`,
  `PIXEL_*`, `WS_*`, `WS_EX_*`, `MSG_*`, `KS_*`, `SCANCODE_*`, `IDC_*`,
  `SB_*`, `TPM_*`, `MFT_*`, `MIIM_*`, `MFS_*`, `MYBMP_*`.
- **Input semantics**: normal mouse `lParam` carries client coordinates;
  while captured, `lParam` carries screen coordinates and `wParam` includes
  `KS_CAPTURED`, matching MiniGUI 5.x and HBD's `ScreenToClient()` handling.
  Key status bits (`KS_*`) follow MiniGUI 5.x numbering; scan codes use
  stable private enum values compared symbolically by HBD.
- **Windows/messages**: `RegisterWindowClass`, `UnregisterWindowClass`,
  `CreateWindow`, `CreateWindowEx`, `CreateMainWindow`, `DestroyWindow`,
  `DestroyMainWindow`, `ShowWindow`, `MoveWindow`, `UpdateWindow`,
  `InvalidateRect`, `GetUpdateRect`, `GetClientRect`, `GetWindowRect`,
  `GetScreenRect`, `ClientToScreen`, `ScreenToClient`, `IsWindowVisible`,
  `IsRectEmpty`, style accessors, additional-data accessors, focus/capture
  APIs, `SendMessage`, `PostMessage`, `GetMessage`, `PeekMessage`,
  `TranslateMessage`, `DispatchMessage`, `WaitMessage`, `PostQuitMessage`,
  `SetTimer`, `KillTimer`, `GetTickCount`, `GetShiftKeyStatus`,
  `IsKeyInDownState`, `Default*Proc`.
- **GDI**: `BeginPaint`, `EndPaint`, `GetDC`, `ReleaseDC`,
  `CreateMemDCFromMyBitmap`, `CreateMemDC`, `DeleteMemDC`, `RGBA2Pixel`,
  `SetBrushColor`, `GetBrushColor`, `FillBox`, `BitBlt`, `SetTextColor`,
  `SetBkColor`, `SetBkMode`.
- **Misc**: `GetSystemCursor`, `LoadCursorFromPNGMem`, `SetCursor`,
  `DestroyCursor`, `CreatePopupMenu`, `InsertMenuItem`, `TrackPopupMenu`,
  `DestroyMenu`, `GetValueFromEtcFile`, `GetMgEtcValue`,
  `GetMgEtcIntValue`, `ETCFILEPATH`.

## Known limits / next steps

- Custom cursor PNG memory is mapped to the arrow cursor; system cursors are
  real X11 font cursors.
- `LoadCursorFromPNGMem` does not decode PNGs yet; `MSG_SETCURSOR` is sent on
  pointer motion so HBD's cursor handler can still install system cursors.
- Text rendering (`TextOut`/`DrawText`) and full font APIs are not implemented;
  HBD's current HBD port does not reference them.
- Popup menus are drawn with the X11 core font (`XDrawString`).
- `MG_CFG_PATH`/standard `MiniGUI.cfg` locations are honored, but the X11
  screen geometry comes from Xlib rather than the configured virtual mode.
- Text input is XLookupString-based Latin-1; XIM/IME composition is not wired
  yet.
- HBD also requires other WebKit build dependencies; this layer replaces the
  MiniGUI dependency, and system Cairo can stand in for `CairoHBD` via the
  shim script above.