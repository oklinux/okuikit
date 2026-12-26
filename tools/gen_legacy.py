#!/usr/bin/env python3
"""Generate GTK1/GTK2 legacy headers and fallback definitions from reference headers."""
import re, os
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CORE=os.path.join(ROOT,'compat/gtk/gtk/gtk.h')
def parse_headers(hdir):
    ma=open(os.path.join(hdir,'Makefile.am'),errors='ignore').read()
    m=re.search(r'gtk_public_h_sources\s*=\s*(.*?)(?=\n\S|\Z)',ma,re.S)
    hs=re.findall(r'([A-Za-z0-9_]+\.h)\b',m.group(1)) if m else []
    out={}
    for h in hs:
        p=os.path.join(hdir,h)
        if not os.path.exists(p): continue
        s=open(p,errors='ignore').read(); s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
        for mm in re.finditer(r'([A-Za-z_][A-Za-z0-9_ \t\*]*?)\b(gtk_[A-Za-z0-9_]+)\s*\(([^;{}]*)\)\s*(?:G_GNUC_[A-Za-z0-9_]+(?:\([^)]*\))?\s*)*;',s):
            ret=' '.join(mm.group(1).split()); name=mm.group(2); args=' '.join(mm.group(3).split())
            if 'typedef' in ret or '#' in ret or ret=='define': continue
            if name in out: continue
            ret=ret.replace('extern ','').replace('G_CONST_RETURN','const').replace('G_GNUC_CONST','').replace('G_GNUC_PURE','').strip()
            ret=' '.join(ret.split()); out[name]=(ret,args)
    return out
core=open(CORE,errors='ignore').read()
have=set(re.findall(r'\b(gtk_[a-z0-9_]+)\s*\(',core))
n1=parse_headers('/tmp/gtk+-1.2.10/gtk'); n2=parse_headers('/tmp/gtk+-2.24.33/gtk')
m1={k:v for k,v in n1.items() if k not in have}; m2={k:v for k,v in n2.items() if k not in have}
allm={}; allm.update(m1); allm.update(m2)
implemented=set()
impl_path=os.path.join(ROOT,'tools/legacy_implemented.txt')
if os.path.exists(impl_path): implemented={l.strip() for l in open(impl_path) if l.strip() and not l.startswith('#')}
callback_map={
 'GtkSignalFunc':'typedef void (*GtkSignalFunc)(void);',
 'GtkDestroyNotify':'typedef void (*GtkDestroyNotify)(gpointer);',
 'GtkFunction':'typedef gboolean (*GtkFunction)(gpointer);',
 'GtkCallbackMarshal':'typedef void (*GtkCallbackMarshal)(GtkObject*, GtkArg*, guint, gpointer);',
 'GtkClassInitFunc':'typedef void (*GtkClassInitFunc)(gpointer);',
 'GtkObjectInitFunc':'typedef void (*GtkObjectInitFunc)(gpointer, gpointer);',
 'GtkItemFactoryCallback':'typedef void (*GtkItemFactoryCallback)(void);',
 'GtkMenuFactoryCallback':'typedef void (*GtkMenuFactoryCallback)(gpointer);',
 'GtkCListCompareFunc':'typedef gint (*GtkCListCompareFunc)(GtkCList*, gconstpointer, gconstpointer);',
 'GtkCTreeFunc':'typedef void (*GtkCTreeFunc)(GtkCTree*, GtkCTreeNode*, gpointer);',
 'GtkCTreeGNodeFunc':'typedef gboolean (*GtkCTreeGNodeFunc)(GtkCTree*, gint, GNode*, GtkCTreeNode*, gpointer);',
 'GtkCTreeCompareDragFunc':'typedef gboolean (*GtkCTreeCompareDragFunc)(GtkCTree*, GtkCTreeNode*, GtkCTreeNode*);',
 'GtkActionCallback':'typedef void (*GtkActionCallback)(GtkAction*, gpointer);',
 'GtkPrintFunc':'typedef void (*GtkPrintFunc)(gpointer, const gchar *);',
 'GtkTranslateFunc':'typedef const gchar *(*GtkTranslateFunc)(const gchar *, gpointer);',
}
raw_defs={
 'OkGtkArg':'typedef struct OkGtkArg { GtkType type; gchar *name; union { gchar *string; gint int_data; guint uint_data; gpointer pointer_data; } d; } GtkArg;',
 'OkGtkItemFactoryEntry':'typedef struct OkGtkItemFactoryEntry { gchar *path; gchar *accelerator; GtkItemFactoryCallback callback; guint callback_action; gchar *item_type; } GtkItemFactoryEntry;',
 'OkGtkTooltipsData':'typedef struct OkGtkTooltipsData { GtkWidget *widget; gchar *tip_text; gchar *tip_private; GtkTooltips *tooltips; } GtkTooltipsData;',
 'OkGtkTypeInfo':'typedef struct OkGtkTypeInfo { gchar *type_name; guint object_size; guint class_size; GtkClassInitFunc class_init_func; GtkObjectInitFunc object_init_func; gpointer reserved_1; gpointer reserved_2; gpointer reserved_3; } GtkTypeInfo;',
 'OkGtkTypeQuery':'typedef struct OkGtkTypeQuery { const gchar *type_name; guint type; guint object_size; guint class_size; } GtkTypeQuery;',
 'OkGtkSignalQuery':'typedef struct OkGtkSignalQuery { const gchar *signal_name; guint signal_id; GtkType itype; GtkSignalRunType signal_flags; guint object_offset; guint nparams; GtkType *params; } GtkSignalQuery;',
 'OkGtkActionEntry':'typedef struct OkGtkActionEntry { const gchar *name; const gchar *label; const gchar *tooltip; const gchar *stock_id; GtkActionCallback callback; gpointer data; } GtkActionEntry;',
 'OkGtkToggleActionEntry':'typedef struct OkGtkToggleActionEntry { const gchar *name; const gchar *label; const gchar *tooltip; const gchar *stock_id; GtkActionCallback callback; gpointer data; gboolean is_active; } GtkToggleActionEntry;',
 'OkGtkRadioActionEntry':'typedef struct OkGtkRadioActionEntry { const gchar *name; const gchar *label; const gchar *tooltip; const gchar *stock_id; gint value; } GtkRadioActionEntry;',
 'OkGtkStockItem':'typedef struct OkGtkStockItem { gchar *stock_id; gchar *label; GdkModifierType modifier; guint keyval; gchar *translation_domain; } GtkStockItem;',
 'OkGtkEnumValue':'typedef struct OkGtkEnumValue { guint value; const gchar *value_name; const gchar *value_nick; } GtkEnumValue;',
 'OkGtkPatternSpec':'typedef struct OkGtkPatternSpec { gpointer pattern; gpointer segs; } GtkPatternSpec;',
 'OkGtkFlagValue':'typedef struct OkGtkFlagValue { guint value; const gchar *value_name; const gchar *value_nick; } GtkFlagValue;',
}
raw_tags={'GtkArg':'OkGtkArg','GtkItemFactoryEntry':'OkGtkItemFactoryEntry','GtkTooltipsData':'OkGtkTooltipsData','GtkTypeInfo':'OkGtkTypeInfo','GtkTypeQuery':'OkGtkTypeQuery','GtkSignalQuery':'OkGtkSignalQuery','GtkActionEntry':'OkGtkActionEntry','GtkToggleActionEntry':'OkGtkToggleActionEntry','GtkRadioActionEntry':'OkGtkRadioActionEntry','GtkStockItem':'OkGtkStockItem','GtkEnumValue':'OkGtkEnumValue','GtkFlagValue':'OkGtkFlagValue','GtkPatternSpec':'OkGtkPatternSpec'}
force_widget={'GtkTable','GtkCombo','GtkComboBoxEntry','GtkItemFactory','GtkAction','GtkActionGroup','GtkUIManager','GtkRadioAction','GtkToggleAction','GtkTooltips','GtkPreview','GtkFont','GtkFontSelection','GtkFontSelectionDialog','GtkColorSelection','GtkColorSelectionDialog','GtkCurve','GtkPacker','GtkRuler','GtkHRuler','GtkVRuler','GtkSocket','GtkPlug','GtkStatusIcon','GtkMenuFactory','GtkMenuPath','GtkAccelEntry'}
known=core
for hf in ['compat/glib/glib.h','compat/gobject/gobject.h','compat/glib/gobject/gobject.h']:
    fp=os.path.join(ROOT,hf)
    if os.path.exists(fp): known+=open(fp,errors='ignore').read()
core_words=set(re.findall(r'\b([A-Za-z_][A-Za-z0-9_]*)\b',known))
forward_types={'GtkCTreeNode':'OkGtkCTreeNode','GNode':'OkGNode','GtkRcStyle':'OkGtkRcStyle','GdkFont':'OkGdkFont','GdkBitmap':'OkGdkBitmap','GdkColormap':'OkGdkColormap','GdkDrawable':'OkGdkDrawable','GdkGC':'OkGdkGC','GdkGCValues':'OkGdkGCValues','GdkImage':'OkGdkImage','GdkPixmap':'OkGdkPixmap','GdkEventExpose':'OkGdkEvent','GdkEventProperty':'OkGdkEvent','GdkEventSelection':'OkGdkEvent'}
words=set(callback_map)|set(raw_tags)|set(forward_types)
for ret,args in allm.values():
    for t in re.findall(r'\b([A-Z][A-Za-z0-9_]*)\b',ret+' '+args): words.add(t)
missing_types=sorted(t for t in words if t not in core_words and not t.startswith('gtk_'))
widget_alias=[]; scalar_types=[]
for t in missing_types:
    if t in raw_tags or t in callback_map or t in forward_types:
        scalar_types.append(t); continue
    if t in force_widget or (t.startswith('Gtk') and any(x in t for x in ['List','Tree','Text','MenuFactory','ItemFactory','Action','UIManager','Tooltips','StatusIcon','Font','Preview','Object','AccelEntry','SignalQuery','RecentManager','StockItem','Argument','EnumValue','FlagValue','MenuPath','Evaluator','RcStyle'])):
        if not any(t.endswith(x) for x in ['Type','Style','Mode','Orientation','Visibility','UpdateType','Justification','ShadowType','PositionType','MetricType','Func','Function','Data']):
            widget_alias.append(t); continue
    scalar_types.append(t)
lines=['/* Auto-generated legacy base types for GTK1/GTK2 headers. */','#ifndef OKGTK_LEGACY_TYPES_H','#define OKGTK_LEGACY_TYPES_H']
for t in widget_alias:
    if t in forward_types: lines.append(f'typedef struct {forward_types[t]} {t};')
    else: lines.append(f'typedef GtkWidget {t};')
for t in scalar_types:
    if t in ('GdkPixbuf','GdkPixbufAnimation','GdkPixbufLoader','GdkPixbufSimpleAnim','GdkPixbufNonAnim','GdkPixbufFormat'): lines.append(f'typedef GtkWidget {t};')
for t in scalar_types:
    if t in raw_tags or t in callback_map or t in forward_types: continue
    if t.endswith('Func') or t.endswith('Function') or t in ('GtkAboutDialogActivateLinkFunc','GtkColorSelectionChangePaletteFunc','GtkColorSelectionChangePaletteWithScreenFunc','GtkLinkButtonUriFunc'):
        lines.append(f'typedef gpointer {t};')
    else: lines.append(f'typedef int {t};')
for t in scalar_types:
    if t in raw_tags: lines.append(f'typedef struct {raw_tags[t]} {t};')
    elif t in forward_types: lines.append(f'typedef struct {forward_types[t]} {t};')
for t in scalar_types:
    if t in callback_map: lines.append(callback_map[t])
for t in scalar_types:
    if t in raw_tags:
        # turn tagged typedef into forward-compatible full struct definition
        tag=raw_tags[t]
        body=raw_defs[raw_tags[t]].split('{',1)[1].rsplit('}',1)[0]
        lines.append(f'struct {tag} {{{body}}};')
lines.append('struct _GtkStyle { GdkColor fg[5], bg[5], light[5], dark[5], mid[5], text[5], base[5], text_aa[5]; GdkColor black, white; gpointer font_desc; gpointer rc_style; gint ref_count, attach_count, xthickness, ythickness; };')
lines.append('#endif')
open(os.path.join(ROOT,'compat/gtk/gtk_legacy_types.h'),'w').write('\n'.join(lines)+'\n')
def emit_header(path,tag,mods):
    hs=['/* Auto-generated '+tag+' API surface layered on okuikit core. */',f'#ifndef OKGTK_LEGACY_{tag}_H',f'#define OKGTK_LEGACY_{tag}_H','#include "../../gtk/gtk/gtk.h"','#include "../../gtk/gtk_legacy_types.h"','#include "../../gtk/gtk_legacy_macros.h"','#ifdef __cplusplus','extern "C" {','#endif']
    for name in sorted(mods):
        ret,args=mods[name]; hs.append(f'{ret} {name} ({args});')
    hs+=['#ifdef __cplusplus','}','#endif','#endif','']
    open(path,'w').write('\n'.join(hs))
emit_header(os.path.join(ROOT,'compat/gtk1/gtk/gtk.h'),'GTK1',m1)
emit_header(os.path.join(ROOT,'compat/gtk2/gtk/gtk.h'),'GTK2',m2)
defs=['/* Auto-generated safe fallback definitions for legacy GTK1/GTK2 APIs. Do not include legacy headers here. */','#include "gtk_internal.h"','#include "gtk/gtk_legacy_types.h"','#include <stddef.h>']
count=0
for name in sorted(allm):
    if name in implemented: continue
    ret,args=allm[name]
    body='return;' if ret.strip()=='void' else ('return NULL;' if '*' in ret else ('return 0.0;' if ('float' in ret or 'double' in ret) else ('return FALSE;' if ret.strip() in ('gboolean','GtkCTreeGNodeFunc','GtkCTreeCompareDragFunc') else 'return 0;')))
    defs.append(f'{ret} {name}() {{ {body} }}'); count+=1
stub_path=os.path.join(ROOT,'compat/gtk_legacy_stubs.c')
if count:
    open(stub_path,'w').write('\n'.join(defs)+'\n')
elif os.path.exists(stub_path):
    os.remove(stub_path)
print('gtk1',len(m1),'gtk2',len(m2),'combined',len(allm),'stub_defs',count,'implemented_excluded',len(implemented),'legacy_types',len(missing_types))
