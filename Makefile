CC ?= gcc
PKG_CFLAGS := $(shell pkg-config --cflags x11 xext freetype2)
PKG_LIBS := $(shell pkg-config --libs x11 xext freetype2)
CFLAGS ?= -O2 -g -Wall -Wextra -std=gnu11
CFLAGS += -Iinclude -Isrc $(PKG_CFLAGS)
LDLIBS += $(PKG_LIBS) -lm

LIB_SRC := src/surface.c src/asset.c src/font.c src/theme.c src/layout.c \
           src/widget.c src/window_x11.c
LIB_OBJ := $(LIB_SRC:src/%.c=build/obj/%.o)
LIB := build/libokuikit.a

all: $(LIB) build/okuikit-demo build/okde-demo build/formal-demo

build/obj:
	@mkdir -p build/obj

build/obj/%.o: src/%.c include/okuikit.h src/internal.h | build/obj
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(LIB_OBJ)
	ar rcs $@ $(LIB_OBJ)

build/okuikit-demo: examples/demo.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

build/okde-demo: examples/okde_demo.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

build/formal-demo: examples/formal_demo.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

build/test_core: tests/test_core.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

test: build/test_core
	./build/test_core

assets: assets/okuikit.okui

assets/okuikit.okui: assets/raw/*.png tools/build_assets.py
	python3 tools/build_assets.py

clean:
	rm -rf build

.PHONY: all assets clean test