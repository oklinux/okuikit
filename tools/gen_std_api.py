#!/usr/bin/env python3
"""Generate the okuikit standard API (~2000 ok_* functions) from the
GTK3 compatibility surface.  The generated layer keeps okuikit's zero
external dependency model while providing GTK-shaped standard APIs.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GTK_H = os.path.join(ROOT, 'compat/gtk/gtk/gtk.h')
STD_H = os.path.join(ROOT, 'include/okuikit_std.h')
STD_C = os.path.join(ROOT, 'compat/ok_std.c')
TARGET = 2000

# ---------------------------------------------------------------- primitives
PRIMITIVES = {
    'gchar': 'char', 'guchar': 'unsigned char',
    'gint': 'int', 'guint': 'unsigned int',
    'gshort': 'short', 'gushort': 'unsigned short',
    'glong': 'long', 'gulong': 'unsigned long',
    'gint8': 'signed char', 'guint8': 'unsigned char',
    'gint16': 'short', 'guint16': 'unsigned short',
    'gint32': 'int', 'guint32': 'unsigned int',
    'gint64': 'int64_t', 'guint64': 'uint64_t',
    'gunichar': 'uint32_t', 'gunichar2': 'uint16_t',
    'gfloat': 'float', 'gdouble': 'double', 'gboolean': 'int',
    'gsize': 'size_t', 'gssize': 'ssize_t',
    'gpointer': 'void *', 'gconstpointer': 'const void *',
    'gintptr': 'intptr_t', 'guintptr': 'uintptr_t',
}

# GObject/GLib types used by the GTK3 header
GLIB_TYPES = {
    'GType': 'OkGType', 'GQuark': 'OkGQuark',
    'GError': 'OkGError', 'GList': 'OkGList', 'GSList': 'OkGSList',
    'GString': 'OkGString', 'GObject': 'OkGObject',
    'GParamSpec': 'OkGParamSpec', 'GValue': 'OkGValue',
    'GCallback': 'OkGCallback', 'GDestroyNotify': 'OkGDestroyNotify',
    'GClosureNotify': 'OkGClosureNotify',
    'cairo_t': 'OkCairo', 'cairo_surface_t': 'OkCairoSurface',
    'cairo_region_t': 'OkCairoRegion', 'cairo_pattern_t': 'OkCairoPattern',
    '_cairo': '_OkCairo', '_cairo_surface': '_OkCairoSurface',
    '_cairo_region': '_OkCairoRegion', '_cairo_pattern': '_OkCairoPattern',
    'GtkAlign': 'OkGtkAlign',
}

# ------------------------------------------------------------------ parsing
def strip_comments(src):
    return re.sub(r'/\*.*?\*/', '', src, flags=re.S)

def read_macros(src):
    lines = src.splitlines()
    macros = []
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.lstrip().startswith('#define'):
            full = line
            while full.rstrip().endswith('\\') and i + 1 < len(lines):
                i += 1
                full = full.rstrip()[:-1].rstrip() + ' ' + lines[i].strip()
            macros.append(full.strip())
        i += 1
    return macros

def strip_preprocessor(src):
    lines = src.splitlines()
    out = []
    skip = False
    for line in lines:
        st = line.lstrip()
        if skip:
            if not line.rstrip().endswith('\\'):
                skip = False
            continue
        if st.startswith('#'):
            if line.rstrip().endswith('\\'):
                skip = True
            continue
        if st.startswith('extern "C"') or st.strip() == '}':
            continue
        out.append(line)
    return '\n'.join(out)

def split_statements(src):
    stmts = []
    buf = []
    depth = 0
    for ch in src:
        buf.append(ch)
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
        elif ch == ';' and depth == 0:
            st = ''.join(buf).strip()
            if st:
                stmts.append(st)
            buf = []
    return stmts

def split_args(argstr):
    args = []
    buf = []
    depth = 0
    for ch in argstr:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            args.append(''.join(buf).strip())
            buf = []
        else:
            buf.append(ch)
    tail = ''.join(buf).strip()
    if tail:
        args.append(tail)
    return args

# ------------------------------------------------------------- type mapping
# widget names: typedef GtkWidget GtkButton; etc.
widget_aliases = set()

def build_type_maps(type_stmts):
    for st in type_stmts:
        m = re.match(r'typedef\s+GtkWidget\s+(Gtk[A-Za-z0-9_]+)\s*;$', st)
        if m and m.group(1) != 'GtkWidget':
            widget_aliases.add(m.group(1))

    type_map = dict(GLIB_TYPES)
    type_map.update(PRIMITIVES)
    type_map['GtkWidget'] = 'OkWidget'
    # widget aliases: all map to concise OkXxx aliases except GtkWindow
    # (core already uses OkWindow for the X11 native window).
    for name in widget_aliases:
        if name == 'GtkWindow':
            type_map[name] = 'OkWidget'
        else:
            type_map[name] = 'Ok' + name[3:]
        # struct tag form too (for completeness)
        type_map['_' + name] = '_' + type_map[name]
    return type_map

def map_token(tok, type_map):
    if tok in type_map:
        return type_map[tok]
    if tok.startswith('_Gdk'):
        return '_OkGdk' + tok[4:]
    if tok.startswith('Gdk'):
        return 'OkGdk' + tok[3:]
    if tok.startswith('_Pango'):
        return '_OkPango' + tok[6:]
    if tok.startswith('Pango'):
        return 'OkPango' + tok[5:]
    if tok.startswith('_Gtk'):
        return '_Ok' + tok[4:]
    if tok.startswith('Gtk'):
        return 'Ok' + tok[3:]
    if tok.startswith('_G'):
        return '_OkG' + tok[2:]
    if tok.startswith('G') and len(tok) > 1 and tok[1].isupper():
        return 'OkG' + tok[1:]
    return tok

def map_const_name(name):
    if name.startswith('GTK_ALIGN_'):
        return 'OK_GTK_ALIGN_' + name[10:]
    if name.startswith('GTK_'):
        return 'OK_' + name[4:]
    if name.startswith('GDK_'):
        return 'OK_GDK_' + name[4:]
    if name.startswith('PANGO_'):
        return 'OK_PANGO_' + name[6:]
    if name.startswith('G_'):
        return 'OK_' + name[2:]
    return None

def map_expr(expr, type_map):
    # constants first
    def repl_const(m):
        new = map_const_name(m.group(0))
        return new if new else m.group(0)
    expr = re.sub(r'\b(?:GTK|GDK|PANGO|G)_[A-Za-z0-9_]*\b', repl_const, expr)
    # type tokens
    def repl_type(m):
        return map_token(m.group(0), type_map)
    expr = re.sub(r'\b[A-Za-z_][A-Za-z0-9_]*\b', repl_type, expr)
    return expr

def tr_type(t, type_map):
    # translate types without touching identifier spacing issues; token based
    # preserve qualifiers / stars / commas
    out = []
    pos = 0
    for m in re.finditer(r'\b[A-Za-z_][A-Za-z0-9_]*\b', t):
        out.append(t[pos:m.start()])
        out.append(map_token(m.group(0), type_map))
        pos = m.end()
    out.append(t[pos:])
    return ''.join(out)

# ---------------------------------------------------------- header header
HEADER_PRELUDE = '''/* Auto-generated okuikit standard API (GTK-shaped, ok_* namespace).
 * Generated by tools/gen_std_api.py.  Do not edit by hand.
 */
#ifndef OKUIKIT_STD_H
#define OKUIKIT_STD_H

#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <sys/types.h>

#ifndef OKUIKIT_H
#include "okuikit.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- standard scalar / GLib-compatible helper types ---- */
typedef unsigned long OkGType;
typedef unsigned int OkGQuark;
typedef struct OkGError { unsigned int domain; int code; char *message; } OkGError;
typedef struct OkGList { void *data; struct OkGList *next, *prev; } OkGList;
typedef struct OkGSList { void *data; struct OkGSList *next; } OkGSList;
typedef struct OkGString { char *str; size_t len; size_t allocated_len; } OkGString;
typedef struct OkGObject OkGObject;
typedef struct OkGParamSpec OkGParamSpec;
typedef union OkGValueData {
    int v_bool; int v_int; unsigned int v_uint; long v_long; unsigned long v_ulong;
    int64_t v_int64; uint64_t v_uint64; float v_float; double v_double; void *v_pointer;
} OkGValueData;
typedef struct OkGValue { OkGType g_type; OkGValueData data; } OkGValue;
typedef void (*OkGCallback)(void);
typedef void (*OkGDestroyNotify)(void *);
typedef void (*OkGClosureNotify)(void *data, void *closure);
typedef struct OkCairo OkCairo;
typedef struct OkCairoSurface OkCairoSurface;
typedef struct OkCairoRegion OkCairoRegion;
typedef struct OkCairoPattern OkCairoPattern;

/* ---- GLib-compatible type tags and small memory helpers ---- */
#define OK_TYPE_INVALID   0
#define OK_TYPE_NONE      4
#define OK_TYPE_BOOLEAN   5
#define OK_TYPE_INT       6
#define OK_TYPE_UINT      7
#define OK_TYPE_LONG      8
#define OK_TYPE_ULONG     9
#define OK_TYPE_INT64     10
#define OK_TYPE_UINT64    11
#define OK_TYPE_FLOAT     12
#define OK_TYPE_DOUBLE    13
#define OK_TYPE_STRING    16
#define OK_TYPE_POINTER   17
#define OK_TYPE_OBJECT    80
#define OK_TYPE_PARAM     81

void ok_g_free(void *mem);
char *ok_g_strdup(const char *str);
void ok_g_list_free(OkGList *list);
void ok_g_slist_free(OkGSList *list);
void ok_g_strfreev(char **str_array);
void ok_g_error_free(OkGError *error);

'''

def generate():
    raw = open(GTK_H, encoding='utf-8').read()
    macros = read_macros(raw)
    src = strip_preprocessor(strip_comments(raw))
    stmts = split_statements(src)
    type_stmts = []
    prototypes = []
    for st in stmts:
        if re.search(r'\bgtk_[a-z0-9_]+\s*\(', st) and not st.startswith('typedef'):
            prototypes.append(st)
        elif st.startswith('typedef') or st.startswith(('struct ', 'union ')):
            type_stmts.append(st)

    type_map = build_type_maps(type_stmts)

    # ---- generate type definitions ----
    type_lines = []
    seen_typedefs = set()
    for st in type_stmts:
        # get defined name (if any)
        defined = None
        m = re.search(r'}\s*([A-Za-z_][A-Za-z0-9_]*)\s*;', st)
        if m:
            defined = m.group(1)
        else:
            m = re.search(r'typedef\s+(.+?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*;', st, re.S)
            if m:
                defined = m.group(2)
            m2 = re.search(r'\(\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)', st)
            if m2:
                defined = m2.group(1)
        # skip widget aliases handled explicitly below; keep non-widget typedefs
        if defined and defined in widget_aliases:
            continue
        if defined == 'GtkWidget':
            continue
        if defined in ('cairo_t', 'cairo_surface_t', 'cairo_region_t', 'cairo_pattern_t'):
            continue
        transformed = map_expr(st, type_map)
        if defined:
            tname = map_token(defined, type_map)
            if tname in seen_typedefs:
                continue
            seen_typedefs.add(tname)
        type_lines.append(transformed)
    # emit widget aliases explicitly
    alias_lines = ['typedef OkWidget OkWidget;'] if False else []
    for name in sorted(widget_aliases):
        if name == 'GtkWindow':
            continue
        alias_lines.append(f'typedef OkWidget Ok{name[3:]};')

    # ---- macros ----
    macro_lines = []
    seen_macro = set()
    for macro in macros:
        m = re.match(r'#define\s+([A-Za-z_][A-Za-z0-9_]*)(.*)$', macro, re.S)
        if not m:
            continue
        name, rest = m.group(1), m.group(2)
        if name in ('OKGTK_GTK_H',):
            continue
        new_name = map_const_name(name)
        if new_name is None:
            continue
        if new_name in seen_macro:
            continue
        seen_macro.add(new_name)
        # function-like macro rest begins with '('
        new_rest = map_expr(rest, type_map)
        macro_lines.append(f'#define {new_name}{new_rest}')

    # ---- parse prototypes ----
    proto_re = re.compile(r'^(.*?)\b(gtk_[a-z0-9_]+)\s*\((.*)\)\s*;$', re.S)
    parsed = []
    for p in prototypes:
        m = proto_re.match(p)
        if not m:
            continue
        ret_orig = ' '.join(m.group(1).split())
        name = m.group(2)
        argstr = ' '.join(m.group(3).split())
        if '...' in argstr or '(*' in ret_orig or '(*' in argstr:
            continue
        if 'va_list' in argstr:
            continue
        if not ret_orig:
            continue
        if argstr.strip() in ('', 'void'):
            args = []
        else:
            raw_args = split_args(argstr)
            args = []
            ok = True
            for a in raw_args:
                a = a.strip()
                if not a or a == 'void':
                    continue
                # parameter name is last identifier token
                mm = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*$', a)
                if not mm:
                    ok = False; break
                pname = mm.group(1)
                ptype = a[:mm.start()].strip()
                if not ptype or ptype.endswith('*') is False and pname in ('int','char','void'):
                    # likely unnamed type-only parameter
                    ok = False; break
                # reject bitfields / strange constructs
                if ptype in ('', 'const', 'struct', 'union', 'enum'):
                    ok = False; break
                args.append((ptype, pname))
            if not ok:
                continue
        parsed.append((ret_orig, name, args))

    # existing core API names to avoid collisions
    core = open(os.path.join(ROOT, 'include/okuikit.h')).read()
    core = re.sub(r'/\*.*?\*/', '', core, flags=re.S)
    existing = set(re.findall(r'\b(ok_[a-z0-9_]+)\s*\(', core))
    # also macros / inline names
    existing |= set(re.findall(r'#define\s+(ok_[A-Za-z0-9_]+)', core))

    selected = []
    seen_names = set()
    for ret, name, args in parsed:
        newname = 'ok_' + name[4:]
        if newname in existing or newname in seen_names:
            continue
        # avoid functions whose original type mentions by-value structs we
        # cannot guarantee ABI-compatible (none in current GTK header), or
        # anything using a type not declared in the standard header.
        seen_names.add(newname)
        selected.append((ret, name, args, newname))
        if len(selected) >= TARGET:
            break

    # The generated header must declare all Ok types referenced by selected
    # prototypes; our transformed type statements cover GTK/Gdk/Pango; report
    # obviously missing identifier tokens starting Gtk/Gdk/G in a quick pass.

    # ---- emit header ----
    h = [HEADER_PRELUDE]
    h.append('/* ---- constants and GTK-compatible cast macros ---- */')
    h.extend(macro_lines)
    h.append('')
    h.append('/* ---- types ---- */')
    h.extend(alias_lines)
    h.extend(type_lines)
    h.append('')
    h.append('/* ---- standard API ---- */')
    for ret, name, args, newname in selected:
        ret_t = tr_type(ret, type_map)
        if args:
            args_t = ', '.join(tr_type(t, type_map) + ' ' + n for t, n in args)
        else:
            args_t = 'void'
        h.append(f'{ret_t} {newname}({args_t});')
    h.append('')
    h.append('#ifdef __cplusplus')
    h.append('}')
    h.append('#endif')
    h.append('#endif /* OKUIKIT_STD_H */')
    open(STD_H, 'w', encoding='utf-8').write('\n'.join(h) + '\n')

    # ---- emit implementation ----
    c = []
    c.append('/* Auto-generated okuikit standard API wrappers. Do not edit by hand. */')
    c.append('#include "gtk_internal.h"')
    c.append('#include "../include/okuikit_std.h"')
    c.append('')
    for ret, name, args, newname in selected:
        ret_t = tr_type(ret, type_map)
        params = [tr_type(t, type_map) + ' ' + n for t, n in args]
        sig = ', '.join(params) if params else 'void'
        callargs = []
        for t, n in args:
            callargs.append(f'({t})({n})')
        call = f'{name}({", ".join(callargs)})'
        if ret.strip() == 'void':
            body = f'    {call};'
        else:
            body = f'    return ({ret_t}){call};'
        c.append(f'{ret_t} {newname}({sig}) {{')
        c.append(body)
        c.append('}')
        c.append('')
    c.append('/* ---- GLib-compatible helper implementations ---- */')
    c.append('void ok_g_free(void *mem) { g_free(mem); }')
    c.append('char *ok_g_strdup(const char *str) { return g_strdup(str); }')
    c.append('void ok_g_list_free(OkGList *list) { g_list_free((GList *)list); }')
    c.append('void ok_g_slist_free(OkGSList *list) { g_slist_free((GSList *)list); }')
    c.append('void ok_g_strfreev(char **str_array) { g_strfreev(str_array); }')
    c.append('void ok_g_error_free(OkGError *error) {')
    c.append('    if (!error) return;')
    c.append('    g_free(error->message);')
    c.append('    g_free(error);')
    c.append('}')
    open(STD_C, 'w', encoding='utf-8').write('\n'.join(c))
    print(f'widget aliases: {len(widget_aliases)}')
    print(f'type statements: {len(type_lines)}')
    print(f'macros: {len(macro_lines)}')
    print(f'parsed prototypes: {len(parsed)}')
    print(f'generated standard APIs: {len(selected)}')
    print('first:', [x[3] for x in selected[:8]])
    print('last:', [x[3] for x in selected[-8:]])


if __name__ == '__main__':
    generate()