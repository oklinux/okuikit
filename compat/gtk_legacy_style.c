/* GTK1/GTK2 legacy style, rc, widget modifier, rendering and accelerator compatibility. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"

struct OkGdkFont { char *name; };
struct OkGtkRcStyle { int ref_count; char *name; GList *bg_files; GdkColor bg[5], fg[5], base[5], text[5]; int set_bg[5], set_fg[5], set_base[5], set_text[5]; gpointer font_desc; int engine; };
typedef struct OkLStyleState { GtkStyle *style; GdkColor colors[5][5]; int has[5][5]; PangoFontDescription *font; GtkRcStyle *rc; } OkLStyleState;
static GtkStyle *g_default_style;
static GList *g_rc_default_files,*g_rc_class_styles,*g_rc_widget_class_styles,*g_rc_widget_name_styles,*g_rc_parsed_styles;
static char *g_rc_text;
static GtkRcStyle g_rc_default_rc_style;
static GdkColor g_default_color={0,0xcccc,0xcccc,0xcccc};
extern guint gtk_rc_parse_string(const gchar *str);
extern GtkStyle *gtk_widget_get_default_style(void);
extern GtkStyle *gtk_widget_get_style(GtkWidget *widget);
extern GtkStyle *ok_legacy_style_default_get(void);

static void style_init_defaults(GtkStyle *s){ memset(s,0,sizeof(*s)); s->ref_count=1; s->xthickness=2; s->ythickness=2; for(int i=0;i<5;i++){ s->bg[i]=(GdkColor){0xd0d0,0xd0d0,0xd0d0,0xd0d0}; s->fg[i]=(GdkColor){0x2020,0x2020,0x2020,0x2020}; s->base[i]=(GdkColor){0xffff,0xffff,0xffff,0xffff}; s->text[i]=(GdkColor){0x1010,0x1010,0x1010,0x1010}; s->light[i]=(GdkColor){0xffff,0xffff,0xffff,0xffff}; s->dark[i]=(GdkColor){0x8080,0x8080,0x8080,0x8080}; s->mid[i]=(GdkColor){0xb0b0,0xb0b0,0xb0b0,0xb0b0}; s->text_aa[i]=(GdkColor){0x7070,0x7070,0x7070,0x7070}; } s->black=(GdkColor){0,0,0,0}; s->white=(GdkColor){0xffff,0xffff,0xffff,0xffff}; GdkFont *f=g_new0(struct OkGdkFont,1); f->name=g_strdup("Sans 10"); s->font_desc=(gpointer)f; }
GtkType gtk_style_get_type(void){ return 0x1030; }
GtkStyle *gtk_style_new(void){ GtkStyle *s=g_new0(GtkStyle,1); style_init_defaults(s); return s; }
GtkStyle *gtk_style_ref(GtkStyle *s){ if(s)s->ref_count++; return s; }
void gtk_style_unref(GtkStyle *s){ if(!s)return; if(--s->ref_count<=0){ if(s->font_desc){ struct OkGdkFont *f=(struct OkGdkFont*)s->font_desc; g_free(f->name); g_free(f); } g_free(s); } }
GtkStyle *gtk_style_attach(GtkStyle *s,GdkWindow *w){ (void)w; if(s)s->attach_count++; return s; }
void gtk_style_detach(GtkStyle *s){ if(s&&s->attach_count>0)s->attach_count--; }
GtkStyle *gtk_style_copy(GtkStyle *s){ if(!s)return NULL; GtkStyle *n=g_new0(GtkStyle,1); *n=*s; n->ref_count=1; n->attach_count=0; if(s->font_desc){ struct OkGdkFont *f=g_new0(struct OkGdkFont,1); f->name=g_strdup(((struct OkGdkFont*)s->font_desc)->name); n->font_desc=f; } return n; }
void gtk_style_set_background(GtkStyle *s,GdkWindow *w,GtkStateType st){ (void)w; if(s&&st>=0&&st<5)s->bg[st]=g_default_color; }
GdkFont *gtk_style_get_font(GtkStyle *s){ return s?(GdkFont*)s->font_desc:NULL; }
void gtk_style_set_font(GtkStyle *s,GdkFont *f){ if(s)s->font_desc=f; }
void gtk_style_apply_default_background(GtkStyle *s,GdkWindow *w,gboolean set_bg,GtkStateType st,GdkRectangle *area,gint x,gint y,gint width,gint height){ (void)s;(void)w;(void)set_bg;(void)st;(void)area;(void)x;(void)y;(void)width;(void)height; }
gboolean gtk_style_lookup_color(GtkStyle *s,const gchar *name,GdkColor *c){ (void)s; if(!c)return FALSE; if(name&&g_ascii_strcasecmp(name,"black")==0){*c=(GdkColor){0,0,0,0};return TRUE;} if(name&&g_ascii_strcasecmp(name,"white")==0){*c=(GdkColor){0xffff,0xffff,0xffff,0xffff};return TRUE;} *c=g_default_color; return TRUE; }
gpointer gtk_style_lookup_icon_set(GtkStyle *s,const gchar *id){ (void)s;(void)id; return NULL; }
GdkPixbuf *gtk_style_render_icon(GtkStyle *s,const GtkIconSource *source,GtkTextDirection dir,GtkStateType st,GtkIconSize size,GtkWidget *w,const gchar *detail){ (void)s;(void)source;(void)dir;(void)st;(void)size;(void)w;(void)detail; return NULL; }
void gtk_style_get(GtkStyle *s,GType t,const gchar *first,...){ (void)s;(void)t;(void)first; }
void gtk_style_get_valist(GtkStyle *s,GType t,const gchar *first,va_list ap){ (void)s;(void)t;(void)first;(void)ap; }
void gtk_style_get_style_property(GtkStyle *s,GType t,const gchar *name,GValue *v){ (void)s;(void)t;(void)name; if(v)memset(v,0,sizeof(*v)); }
gint gtk_style_get_prop_experimental(GtkStyle *s,const gchar *name,gint def){ (void)s;(void)name; return def; }
void gtk_style_set_prop_experimental(GtkStyle *s,const gchar *name,gint val){ (void)s;(void)name;(void)val; }

/* rc style objects */
GType gtk_rc_style_get_type(void){ return 0x1031; }
GtkRcStyle *gtk_rc_style_new(void){ struct OkGtkRcStyle *r=g_new0(struct OkGtkRcStyle,1); r->ref_count=1; r->font_desc=NULL; return (GtkRcStyle*)r; }
GtkRcStyle *gtk_rc_style_copy(GtkRcStyle *o){ if(!o)return NULL; struct OkGtkRcStyle *s=(struct OkGtkRcStyle*)o; struct OkGtkRcStyle *n=g_new0(struct OkGtkRcStyle,1); *n=*s; n->ref_count=1; n->name=s->name?g_strdup(s->name):NULL; n->bg_files=g_list_copy(s->bg_files); return (GtkRcStyle*)n; }
void gtk_rc_style_ref(GtkRcStyle *r){ if(r)((struct OkGtkRcStyle*)r)->ref_count++; }
void gtk_rc_style_unref(GtkRcStyle *r){ if(!r)return; struct OkGtkRcStyle *s=(struct OkGtkRcStyle*)r; if(--s->ref_count<=0){ g_free(s->name); g_list_free(s->bg_files); g_free(s); } }

/* rc global config */
GtkRcStyle *gtk_rc_get_style(GtkWidget *w){ (void)w; g_rc_default_rc_style.ref_count=1; return (GtkRcStyle*)&g_rc_default_rc_style; }
GtkRcStyle *gtk_rc_get_style_by_paths(GtkSettings *s,const char *wp,const char *cp,GType t){ (void)s;(void)wp;(void)cp;(void)t; return gtk_rc_get_style(NULL); }
void gtk_rc_init(void){ }
gboolean gtk_rc_reparse_all(void){ return FALSE; }
gboolean gtk_rc_reparse_all_for_settings(GtkSettings *s,gboolean force){ (void)s;(void)force; return FALSE; }
void gtk_rc_reset_styles(GtkSettings *s){ (void)s; }
void gtk_rc_add_default_file(const gchar *f){ if(f)g_rc_default_files=g_list_append(g_rc_default_files,g_strdup(f)); }
void gtk_rc_set_default_files(gchar **files){ g_list_free_full(g_rc_default_files,g_free); g_rc_default_files=NULL; for(int i=0;files&&files[i];i++)gtk_rc_add_default_file(files[i]); }
gchar **gtk_rc_get_default_files(void){ guint n=g_list_length(g_rc_default_files); gchar **r=g_new0(gchar*,n+1); guint i=0; for(GList *l=g_rc_default_files;l;l=l->next)r[i++]=g_strdup(l->data); return r; }
gchar *gtk_rc_find_module_in_path(const gchar *f){ return f?g_strdup(f):NULL; }
gchar *gtk_rc_find_pixmap_in_path(){ return NULL; }
gchar *gtk_rc_get_module_dir(void){ return g_strdup("/usr/lib/gtk-2.0/modules"); }
gchar *gtk_rc_get_theme_dir(void){ return g_strdup("/usr/share/themes"); }
gchar *gtk_rc_get_im_module_file(void){ return g_strdup(""); }
gchar *gtk_rc_get_im_module_path(void){ return g_strdup(""); }
guint gtk_rc_parse_color(gpointer scanner,GdkColor *color){ (void)scanner; if(color)*color=g_default_color; return 0; }
guint gtk_rc_parse_color_full(gpointer scanner,GtkRcStyle *style,GdkColor *color){ (void)style; return gtk_rc_parse_color(scanner,color); }
guint gtk_rc_parse_priority(gpointer scanner,gpointer priority){ (void)scanner; if(priority)*(int*)priority=0; return 0; }
guint gtk_rc_parse_state(gpointer scanner,gpointer state){ (void)scanner; if(state)*(int*)state=0; return 0; }
guint gtk_rc_parse(const gchar *filename){ if(!filename)return 1; gchar *buf=NULL; if(!g_file_get_contents(filename,&buf,NULL,NULL))return 1; g_free(g_rc_text); g_rc_text=buf; gtk_rc_parse_string(buf); return 0; }
guint gtk_rc_parse_string(const gchar *str){ if(!str)return 1; g_free(g_rc_text); g_rc_text=g_strdup(str); return 0; }
gpointer gtk_rc_scanner_new(void){ return g_new0(char,128); }
void gtk_rc_add_class_style(const gchar *path,GtkRcStyle *style){ GList *e=g_new0(GList,1); (void)e; g_rc_class_styles=g_list_append(g_rc_class_styles,g_strdup(path?path:"")); if(style)gtk_rc_style_ref(style); }
void gtk_rc_add_widget_class_style(const gchar *path,GtkRcStyle *style){ gtk_rc_add_class_style(path,style); }
void gtk_rc_add_widget_name_style(const gchar *path,GtkRcStyle *style){ gtk_rc_add_class_style(path,style); }
void gtk_rc_set_image_loader(gpointer loader){ (void)loader; }
GdkPixmap *gtk_rc_load_image(GdkColormap *c,GdkBitmap *b,GdkBitmap **m,const gchar *name){ (void)c;(void)b;(void)m;(void)name; return NULL; }
void gtk_rc_parse_legacy_dummy(void){ }

/* widget style/modifier state */
static OkLStyleState *wstate_ensure(GtkWidget *w){ if(!w)return NULL; OkLStyleState *s=g_object_get_data((GObject*)w,"__ok_wstyle"); if(!s){ s=g_new0(OkLStyleState,1); g_object_set_data_full((GObject*)w,"__ok_wstyle",s,g_free); } return s; }
GtkStyle *ok_legacy_widget_style_get(GtkWidget *w){ if(w){ OkLStyleState *s=g_object_get_data((GObject*)w,"__ok_wstyle"); if(s&&s->style)return s->style; } return gtk_widget_get_default_style(); }
void gtk_widget_set_style(GtkWidget *w,GtkStyle *s){ OkLStyleState *st=wstate_ensure(w); if(st)st->style=s; }
void gtk_widget_style_attach(GtkWidget *w){ GtkStyle *s=gtk_widget_get_style(w); if(s)gtk_style_attach(s,NULL); }
GtkRcStyle *gtk_widget_get_modifier_style(GtkWidget *w){ OkLStyleState *s=wstate_ensure(w); if(!s)return NULL; if(!s->rc)s->rc=(GtkRcStyle*)gtk_rc_style_new(); return s->rc; }
static void widget_color_mod(GtkWidget *w,GtkStateType st,const GdkColor *c,int slot){ OkLStyleState *s=wstate_ensure(w); if(!s)return; if(st>=0&&st<5){ if(c)s->colors[slot][st]=*c; else memset(&s->colors[slot][st],0,sizeof(GdkColor)); s->has[slot][st]=c?1:0; } }
void gtk_widget_modify_fg(GtkWidget *w,GtkStateType st,const GdkColor *c){ widget_color_mod(w,st,c,0); }
void gtk_widget_modify_bg(GtkWidget *w,GtkStateType st,const GdkColor *c){ widget_color_mod(w,st,c,1); }
void gtk_widget_modify_base(GtkWidget *w,GtkStateType st,const GdkColor *c){ widget_color_mod(w,st,c,2); }
void gtk_widget_modify_text(GtkWidget *w,GtkStateType st,const GdkColor *c){ widget_color_mod(w,st,c,3); }
void gtk_widget_modify_cursor(GtkWidget *w,const GdkColor *p,const GdkColor *s){ (void)w;(void)p;(void)s; }
void gtk_widget_modify_font(GtkWidget *w,PangoFontDescription *f){ OkLStyleState *s=wstate_ensure(w); if(s)s->font=f; }
void gtk_widget_reset_rc_styles(GtkWidget *w){ if(!w)return; OkLStyleState *s=g_object_get_data((GObject*)w,"__ok_wstyle"); if(s){ s->style=NULL; s->rc=NULL; s->font=NULL; memset(s->has,0,sizeof(s->has)); } }
void gtk_widget_restore_default_style(GtkWidget *w){ gtk_widget_reset_rc_styles(w); }
gboolean gtk_widget_has_rc_style(GtkWidget *w){ OkLStyleState *s=w?g_object_get_data((GObject*)w,"__ok_wstyle"):NULL; return s&&s->rc?TRUE:FALSE; }
void gtk_widget_set_rc_style(GtkWidget *w,GtkRcStyle *rc){ if(w)g_object_set_data((GObject*)w,"__legacy_rc_style",rc); }
GtkWidget *gtk_widget_get_action(GtkWidget *w){ return w?g_object_get_data((GObject*)w,"__ok_action_proxy"):NULL; }
GdkPixmap *gtk_widget_get_snapshot(GtkWidget *w,GdkRectangle *clip){ (void)w; if(clip){clip->x=0;clip->y=0;clip->width=0;clip->height=0;} return NULL; }
void gtk_widget_input_shape_combine_mask(GtkWidget *w,GdkBitmap *m,gint x,gint y){ (void)w;(void)m;(void)x;(void)y; }
void gtk_widget_shape_combine_mask(GtkWidget *w,GdkBitmap *m,gint x,gint y){ (void)w;(void)m;(void)x;(void)y; }
void gtk_widget_reset_shapes(GtkWidget *w){ (void)w; }
GtkWidget *gtk_widget_ref(GtkWidget *w){ return w?(GtkWidget*)g_object_ref((GObject*)w):NULL; }
void gtk_widget_unref(GtkWidget *w){ if(w)g_object_unref((GObject*)w); }
void gtk_widget_set_colormap(GtkWidget *w,GdkColormap *c){ (void)w;(void)c; }
GdkPixbuf *gtk_widget_render_icon(GtkWidget *w,const gchar *stock,GtkIconSize size,const gchar *detail){ (void)w;(void)stock;(void)size;(void)detail; return NULL; }
void gtk_widget_remove_accelerators(GtkWidget *w,const gchar *path){ (void)w;(void)path; }
void gtk_widget_set(GtkWidget *w,const gchar *first,...){ (void)w;(void)first; }
void gtk_widget_setv(GtkWidget *w,guint n,GtkArg *a){ (void)w;(void)n;(void)a; }
gboolean gtk_widget_set_scroll_adjustments(GtkWidget *w,GtkAdjustment *h,GtkAdjustment *v){ (void)w;(void)h;(void)v; return FALSE; }
void gtk_widget_set_uposition(GtkWidget *w,gint x,gint y){ if(w)g_object_set_data((GObject*)w,"__legacy_uposition",GINT_TO_POINTER((x<<16)^(y&0xffff))); }
void gtk_widget_set_default_style(GtkStyle *s){ if(s)g_default_style=s; }
GtkStyle *ok_legacy_style_default_get(void){ if(!g_default_style) g_default_style=gtk_style_new(); return g_default_style; }
void gtk_widget_set_default_visual(GdkVisual *v){ (void)v; }
GdkVisual *gtk_widget_get_default_visual_impl(void){ return NULL; }
void gtk_widget_set_extension_events(GtkWidget *w,GdkExtensionMode m){ (void)w;(void)m; }
void gtk_widget_apply_legacy_style_dummy(void){ }
