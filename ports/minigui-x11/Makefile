# minigui-x11: MiniGUI 5.x subset for HBD (WebKit) over pure Xlib
PREFIX ?= /usr/local
LIBDIR ?= $(PREFIX)/lib
INCLUDEDIR ?= $(PREFIX)/include
PKGCONFIGDIR ?= $(LIBDIR)/pkgconfig
DESTDIR ?=

CC ?= gcc
CXX ?= g++
AR ?= ar
CFLAGS ?= -O2 -g -Wall -Wextra -std=gnu11 -fPIC
CXXFLAGS ?= -O2 -g -Wall -std=gnu++17
CPPFLAGS += -Iinclude
LDLIBS += -lX11

SRC := src/mg_window.c src/mg_gdi.c src/mg_misc.c
OBJ := $(patsubst src/%.c,build/%.o,$(SRC))
LIB := build/libminigui-x11.a
SHLIB := build/libminigui-x11.so

all: $(LIB) $(SHLIB) build/minigui.pc

build:
	mkdir -p build

build/%.o: src/%.c include/minigui/common.h src/mg_x11_internal.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LIB): $(OBJ)
	$(AR) rcs $@ $(OBJ)

$(SHLIB): $(OBJ)
	$(CC) -shared -Wl,-soname,libminigui-x11.so -o $@ $(OBJ) $(LDLIBS)

build/minigui.pc: minigui.pc.in | build
	sed -e 's|@PREFIX@|$(PREFIX)|g' \
	    -e 's|@LIBDIR@|$(LIBDIR)|g' \
	    -e 's|@INCLUDEDIR@|$(INCLUDEDIR)|g' $< > $@

build/test_mg_x11: $(LIB) tests/test_mg_x11.c
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_mg_x11.c $(LIB) $(LDLIBS) -o $@

build/test_hbd_api_surface.o: tests/test_hbd_api_surface.cpp include/minigui/common.h | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c tests/test_hbd_api_surface.cpp -o $@

test: $(LIB) build/test_mg_x11 build/test_hbd_api_surface.o
	sh tests/run_tests.sh ./build/test_mg_x11

install: all
	install -d $(DESTDIR)$(LIBDIR) $(DESTDIR)$(INCLUDEDIR)/minigui \
	           $(DESTDIR)$(INCLUDEDIR)/cairo $(DESTDIR)$(PKGCONFIGDIR)
	install -m 644 $(LIB) $(DESTDIR)$(LIBDIR)/libminigui-x11.a
	install -m 755 $(SHLIB) $(DESTDIR)$(LIBDIR)/libminigui-x11.so
	ln -sf libminigui-x11.a $(DESTDIR)$(LIBDIR)/libminigui.a
	ln -sf libminigui-x11.so $(DESTDIR)$(LIBDIR)/libminigui.so
	ln -sf libminigui-x11.a $(DESTDIR)$(LIBDIR)/libminigui_.a
	ln -sf libminigui-x11.so $(DESTDIR)$(LIBDIR)/libminigui_.so
	install -m 644 include/minigui/*.h $(DESTDIR)$(INCLUDEDIR)/minigui/
	install -m 644 include/cairo/cairo-minigui.h $(DESTDIR)$(INCLUDEDIR)/cairo/
	sed -e 's|@PREFIX@|$(PREFIX)|g' \
	    -e 's|@LIBDIR@|$(LIBDIR)|g' \
	    -e 's|@INCLUDEDIR@|$(INCLUDEDIR)|g' minigui.pc.in > $(DESTDIR)$(PKGCONFIGDIR)/minigui.pc
	chmod 644 $(DESTDIR)$(PKGCONFIGDIR)/minigui.pc

clean:
	rm -rf build

.PHONY: all test install clean