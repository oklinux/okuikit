CC ?= gcc
PKG_CFLAGS := $(shell pkg-config --cflags x11 xext freetype2)
PKG_LIBS := $(shell pkg-config --libs x11 xext freetype2)
CFLAGS ?= -O2 -g -Wall -Wextra -std=gnu11
CFLAGS += -Iinclude -Isrc $(PKG_CFLAGS)
LDLIBS += $(PKG_LIBS) -lm

# ---------------------------------------------------------------- core
LIB_SRC := src/surface.c src/asset.c src/font.c src/theme.c src/layout.c \
           src/widget.c src/window_x11.c
LIB_OBJ := $(LIB_SRC:src/%.c=build/obj/%.o)
LIB := build/libokuikit.a
STD_OBJ := build/std_obj/ok_std.o

# ------------------------------------------------- GTK3 compat layer
COMPAT_SRC := compat/glib/glib_compat.c compat/gobject/gobject_compat.c compat/gtk_compat.c compat/gtk_builder.c compat/gtk_clipboard.c compat/gtk_style.c compat/gtk_extra.c compat/gtk_text_extra.c compat/gtk_textview_extra.c compat/gtk_icon_extra.c compat/gtk_print_extra.c compat/gtk_recent_extra.c compat/gtk_gesture_extra.c compat/gtk_cell_extra.c compat/gtk_tool_extra.c compat/gtk_menu_extra.c compat/gtk_widget_extra.c compat/gtk_tree_extra.c compat/gtk_file_extra.c compat/gtk_treestore_extra.c compat/gtk_accel_extra.c compat/gtk_container_extra.c compat/gtk_entry_extra.c compat/gtk_notebook_extra.c compat/gtk_scrolled_extra.c compat/gtk_assistant_extra.c compat/gtk_fontpaper_extra.c compat/gtk_drag_extra.c compat/gtk_cellview_extra.c compat/gtk_recentchooser_extra.c compat/gtk_textmore_extra.c compat/gtk_treeview_extra.c compat/gtk_treemodel_extra.c compat/gtk_application_extra.c compat/gtk_image_extra.c compat/gtk_props_extra.c compat/gtk_misc_extra.c compat/gtk_event_extra.c compat/gtk_gltest_extra.c compat/gtk_listflow_extra.c compat/gtk_interfaces_extra.c compat/gtk_more_extra.c compat/gtk_state_extra.c compat/gtk_widgetstate_extra.c compat/gtk_render_extra.c compat/gtk_morestate_extra.c compat/gtk_bindingrc_extra.c compat/gtk_legacy_extra.c \
	compat/gtk_legacy_widgets.c \
	compat/gtk_legacy_actions.c \
	compat/gtk_legacy_style.c \
	compat/gtk_legacy_objects.c \
	compat/gtk_legacy_ctree.c \
	compat/gtk_legacy_ui_extra.c \
	compat/gtk_legacy_final.c compat/gtk_texttag_extra.c compat/cairo_compat.c
COMPAT_OBJ := $(COMPAT_SRC:compat/%.c=build/compat_obj/%.o)
COMPAT_CFLAGS := -Icompat/gtk -Icompat/glib -Icompat/gobject -Icompat -Iinclude $(PKG_CFLAGS) \
                 -Wno-cast-function-type
GTK_LIB := build/libokuikit-gtk.a
GTK_PC := build/pkgconfig/gtk+-3.0.pc
OKGTK_PC := build/pkgconfig/okuikit-gtk.pc

all: $(LIB) $(GTK_LIB) $(GTK_PC) $(OKGTK_PC) \
     build/okuikit-demo build/okde-demo build/formal-demo build/gtk-settings build/gtk-gallery build/gtk-editor build/gtk-containers build/gtk-menus build/gtk-drawing build/gtk-pickers build/gtk-round5 build/gtk-round6 build/gtk-round7 build/gtk-round8 build/gtk-round9 build/gtk-round10 build/gtk-round11

build/obj:
	@mkdir -p build/obj

build/obj/%.o: src/%.c include/okuikit.h src/internal.h | build/obj
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/std_obj/%.o: compat/%.c compat/gtk_internal.h compat/gtk/gtk/gtk.h \
                     compat/glib/glib.h compat/gobject/glib-object.h include/okuikit.h include/okuikit_std.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) -c $< -o $@

$(LIB): $(LIB_OBJ) $(COMPAT_OBJ) $(STD_OBJ)
	ar rcs $@ $(STD_OBJ) $(LIB_OBJ) $(COMPAT_OBJ)

build/compat_obj/%.o: compat/%.c compat/gtk_internal.h compat/gtk/gtk/gtk.h \
                       compat/glib/glib.h compat/gobject/glib-object.h include/okuikit.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) -c $< -o $@

$(GTK_LIB): $(LIB_OBJ) $(COMPAT_OBJ) $(STD_OBJ)
	ar rcs $@ $(STD_OBJ) $(LIB_OBJ) $(COMPAT_OBJ)

$(GTK_PC): compat/pkgconfig/gtk+-3.0.pc.in
	@mkdir -p build/pkgconfig
	sed 's|@PREFIX@|$(CURDIR)|g' $< > $@

$(OKGTK_PC): compat/pkgconfig/okuikit-gtk.pc.in
	@mkdir -p build/pkgconfig
	sed 's|@PREFIX@|$(CURDIR)|g' $< > $@

build/okuikit-demo: examples/demo.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

build/okde-demo: examples/okde_demo.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

build/formal-demo: examples/formal_demo.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)

build/gtk-settings: compat/examples/gtk_settings.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_settings.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-gallery: compat/examples/gtk_gallery.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_gallery.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-editor: compat/examples/gtk_editor.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_editor.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-containers: compat/examples/gtk_containers.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_containers.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-menus: compat/examples/gtk_menus.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_menus.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-drawing: compat/examples/gtk_drawing.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_drawing.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-pickers: compat/examples/gtk_pickers.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject \
		compat/examples/gtk_pickers.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-round5: compat/examples/gtk_round5.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject -Icompat \
		compat/examples/gtk_round5.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-round6: compat/examples/gtk_round6.c $(GTK_LIB)
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject -Icompat \
		compat/examples/gtk_round6.c $(GTK_LIB) -o $@ $(LDLIBS)

build/test_core: tests/test_core.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDLIBS)


build/gtk-round7: compat/examples/gtk_round7.c $(GTK_LIB) build/compat_obj/gtk_builder.o
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) \
		compat/examples/gtk_round7.c $(GTK_LIB) -o $@ $(LDLIBS)


build/gtk-round8: compat/examples/gtk_round8.c $(GTK_LIB)
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) \
		compat/examples/gtk_round8.c $(GTK_LIB) -o $@ $(LDLIBS)


build/gtk-round9: compat/examples/gtk_round9.c $(GTK_LIB)
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) \
		compat/examples/gtk_round9.c $(GTK_LIB) -o $@ $(LDLIBS)
build/gtk-round10: compat/examples/gtk_round10.c $(GTK_LIB)
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) \
		compat/examples/gtk_round10.c $(GTK_LIB) -o $@ $(LDLIBS)

build/gtk-round11: compat/examples/gtk_round11.c $(GTK_LIB)
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) \
		compat/examples/gtk_round11.c $(GTK_LIB) -o $@ $(LDLIBS)


build/test_gtk: compat/tests/test_gtk.c $(GTK_LIB)
	@mkdir -p build
	$(CC) $(CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject -Icompat \
		compat/tests/test_gtk.c $(GTK_LIB) -o $@ $(LDLIBS)


build/test_legacy1: compat/tests/test_legacy.c $(GTK_LIB)
	@mkdir -p build
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject -Icompat compat/tests/test_legacy.c $(GTK_LIB) -o $@ $(LDLIBS)

build/test_legacy2: compat/tests/test_legacy2.c $(GTK_LIB)
	@mkdir -p build
	$(CC) $(CFLAGS) $(COMPAT_CFLAGS) -Icompat/gtk -Icompat/glib -Icompat/gobject -Icompat compat/tests/test_legacy2.c $(GTK_LIB) -o $@ $(LDLIBS)

build/test_std: tests/test_std.c $(LIB)
	@mkdir -p build
	$(CC) $(CFLAGS) tests/test_std.c $(LIB) -o $@ $(LDLIBS)

test: build/test_core build/test_std build/test_gtk build/test_legacy1 build/test_legacy2
	./build/test_core
	./build/test_std
	./build/test_gtk
	./build/test_legacy1
	./build/test_legacy2

assets: assets/okuikit.okui

assets/okuikit.okui: assets/raw/*.png tools/build_assets.py
	python3 tools/build_assets.py

clean:
	rm -rf build

.PHONY: all assets clean test
