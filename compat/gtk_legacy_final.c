/* GTK1/GTK2 legacy final layer: drawing/paint hooks, accel groups, args, activatable, patterns, binding, misc. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"

/* ---------------- draw / paint hooks ---------------- */
static guint g_ldraw_calls=0;
static void ldraw_touch(void){ g_ldraw_calls++; }
void gtk_draw_arrow(){ ldraw_touch(); }
void gtk_draw_box(){ ldraw_touch(); }
void gtk_draw_box_gap(){ ldraw_touch(); }
void gtk_draw_check(){ ldraw_touch(); }
void gtk_draw_cross(){ ldraw_touch(); }
void gtk_draw_diamond(){ ldraw_touch(); }
void gtk_draw_expander(){ ldraw_touch(); }
void gtk_draw_extension(){ ldraw_touch(); }
void gtk_draw_flat_box(){ ldraw_touch(); }
void gtk_draw_focus(){ ldraw_touch(); }
void gtk_draw_handle(){ ldraw_touch(); }
void gtk_draw_hline(){ ldraw_touch(); }
void gtk_draw_layout(){ ldraw_touch(); }
void gtk_draw_option(){ ldraw_touch(); }
void gtk_draw_oval(){ ldraw_touch(); }
void gtk_draw_polygon(){ ldraw_touch(); }
void gtk_draw_ramp(){ ldraw_touch(); }
void gtk_draw_resize_grip(){ ldraw_touch(); }
void gtk_draw_shadow(){ ldraw_touch(); }
void gtk_draw_shadow_gap(){ ldraw_touch(); }
void gtk_draw_slider(){ ldraw_touch(); }
void gtk_draw_string(){ ldraw_touch(); }
void gtk_draw_tab(){ ldraw_touch(); }
void gtk_draw_vline(){ ldraw_touch(); }
void gtk_paint_arrow(){ ldraw_touch(); }
void gtk_paint_box(){ ldraw_touch(); }
void gtk_paint_box_gap(){ ldraw_touch(); }
void gtk_paint_check(){ ldraw_touch(); }
void gtk_paint_cross(){ ldraw_touch(); }
void gtk_paint_diamond(){ ldraw_touch(); }
void gtk_paint_expander(){ ldraw_touch(); }
void gtk_paint_extension(){ ldraw_touch(); }
void gtk_paint_flat_box(){ ldraw_touch(); }
void gtk_paint_focus(){ ldraw_touch(); }
void gtk_paint_handle(){ ldraw_touch(); }
void gtk_paint_hline(){ ldraw_touch(); }
void gtk_paint_layout(){ ldraw_touch(); }
void gtk_paint_option(){ ldraw_touch(); }
void gtk_paint_oval(){ ldraw_touch(); }
void gtk_paint_polygon(){ ldraw_touch(); }
void gtk_paint_ramp(){ ldraw_touch(); }
void gtk_paint_resize_grip(){ ldraw_touch(); }
void gtk_paint_shadow(){ ldraw_touch(); }
void gtk_paint_shadow_gap(){ ldraw_touch(); }
void gtk_paint_slider(){ ldraw_touch(); }
void gtk_paint_string(){ ldraw_touch(); }
void gtk_paint_tab(){ ldraw_touch(); }
void gtk_paint_vline(){ ldraw_touch(); }
void gtk_paint_spinner(){ ldraw_touch(); }
GdkGC *gtk_gc_get(gint depth,GdkColormap *cm,GdkGCValues *values,GdkGCValuesMask mask){ (void)cm;(void)values;(void)mask; GdkGC *gc=(GdkGC *)g_malloc0(64); *(gint*)gc=depth; return gc; }
void gtk_gc_release(GdkGC *gc){ g_free(gc); }

/* ---------------- accelerators ---------------- */
typedef struct OkLAccel { GtkAccelGroup *group; guint key; GdkModifierType mods; GtkAccelFlags flags; GtkObject *object; char *signal; int locked; } OkLAccel;
typedef struct OkLAccelGroup { GtkAccelGroup *group; int refs; GList *objects; } OkLAccelGroup;
static GList *g_laccel_entries,*g_laccel_groups; static guint g_laccel_sig=2000;
static OkLAccelGroup *lag_ensure(GtkAccelGroup *g){ for(GList *l=g_laccel_groups;l;l=l->next) if(((OkLAccelGroup*)l->data)->group==g)return l->data; OkLAccelGroup *s=g_new0(OkLAccelGroup,1); s->group=g;s->refs=1; g_laccel_groups=g_list_append(g_laccel_groups,s); return s; }
static OkLAccel *lacc_find(GtkAccelGroup *g,guint key,GdkModifierType mods){ for(GList *l=g_laccel_entries;l;l=l->next){ OkLAccel *a=l->data; if(a->group==g&&a->key==key&&a->mods==mods)return a; } return NULL; }
void gtk_accel_group_add(GtkAccelGroup *g,guint key,GdkModifierType mods,GtkAccelFlags flags,GtkObject *obj,const gchar *sig){ if(!g)return; OkLAccel *a=lacc_find(g,key,mods); if(!a){ a=g_new0(OkLAccel,1); a->group=g;a->key=key;a->mods=mods; g_laccel_entries=g_list_append(g_laccel_entries,a);} a->flags=flags;a->object=obj;g_free(a->signal);a->signal=g_strdup(sig?sig:""); lag_ensure(g); }
void gtk_accel_group_remove(GtkAccelGroup *g,guint key,GdkModifierType mods,GtkObject *obj){ for(GList *l=g_laccel_entries;l;){ OkLAccel *a=l->data; GList *n=l->next; if(a->group==g&&a->key==key&&a->mods==mods&&(!obj||a->object==obj)){ g_laccel_entries=g_list_remove(g_laccel_entries,a); g_free(a->signal);g_free(a); } l=n; } }
void gtk_accel_group_attach(GtkAccelGroup *g,GtkObject *o){ if(!g||!o)return; OkLAccelGroup *s=lag_ensure(g); if(!g_list_find(s->objects,o))s->objects=g_list_append(s->objects,o); }
void gtk_accel_group_detach(GtkAccelGroup *g,GtkObject *o){ OkLAccelGroup *s=g?lag_ensure(g):NULL; if(s)s->objects=g_list_remove(s->objects,o); }
guint gtk_accel_group_create_add(GtkType t,GtkSignalRunType f,guint off){ (void)t;(void)f;(void)off; return ++g_laccel_sig; }
guint gtk_accel_group_create_remove(GtkType t,GtkSignalRunType f,guint off){ (void)t;(void)f;(void)off; return ++g_laccel_sig; }
GSList *gtk_accel_group_entries_from_object(GtkObject *o){ GSList *r=NULL; for(GList *l=g_laccel_entries;l;l=l->next){ OkLAccel *a=l->data; if(a->object==o)r=g_slist_append(r,a); } return r; }
GtkAccelGroup *gtk_accel_group_get_default(void){ static char dummy[64]; return (GtkAccelGroup*)dummy; }
GtkAccelEntry *gtk_accel_group_get_entry(GtkAccelGroup *g,guint key,GdkModifierType mods){ return (GtkAccelEntry*)lacc_find(g,key,mods); }
void gtk_accel_group_handle_add(GtkObject *o,guint sig,GtkAccelGroup *g,guint key,GdkModifierType mods,GtkAccelFlags flags){ (void)sig; gtk_accel_group_add(g,key,mods,flags,o,"activate"); }
void gtk_accel_group_handle_remove(GtkObject *o,GtkAccelGroup *g,guint key,GdkModifierType mods){ gtk_accel_group_remove(g,key,mods,o); }
void gtk_accel_group_lock_entry(GtkAccelGroup *g,guint key,GdkModifierType mods){ OkLAccel *a=lacc_find(g,key,mods); if(a)a->locked=1; }
void gtk_accel_group_unlock_entry(GtkAccelGroup *g,guint key,GdkModifierType mods){ OkLAccel *a=lacc_find(g,key,mods); if(a)a->locked=0; }
GtkAccelGroup *gtk_accel_group_ref(GtkAccelGroup *g){ if(g)lag_ensure(g)->refs++; return g; }
void gtk_accel_group_unref(GtkAccelGroup *g){ OkLAccelGroup *s=g?lag_ensure(g):NULL; if(s&&--s->refs<=0){ g_laccel_groups=g_list_remove(g_laccel_groups,s); g_list_free(s->objects); g_free(s); } }

/* ---------------- activatable ---------------- */
void gtk_activatable_sync_action_properties(GtkActivatable *a,GtkAction *act);
GType gtk_activatable_get_type(void){ return 0x1080; }
void gtk_activatable_set_related_action(GtkActivatable *a,GtkAction *act){ if(!a)return; g_object_set_data((GObject*)a,"__ok_related_action",act); gtk_activatable_sync_action_properties(a,act); }
GtkAction *gtk_activatable_get_related_action(GtkActivatable *a){ return a?(GtkAction*)g_object_get_data((GObject*)a,"__ok_related_action"):NULL; }
void gtk_activatable_do_set_related_action(GtkActivatable *a,GtkAction *act){ gtk_activatable_set_related_action(a,act); }
void gtk_activatable_set_use_action_appearance(GtkActivatable *a,gboolean v){ if(a)g_object_set_data((GObject*)a,"__ok_use_action_appearance",GINT_TO_POINTER(v!=0)); }
gboolean gtk_activatable_get_use_action_appearance(GtkActivatable *a){ return a?GPOINTER_TO_INT(g_object_get_data((GObject*)a,"__ok_use_action_appearance"))!=0:FALSE; }
void gtk_activatable_sync_action_properties(GtkActivatable *a,GtkAction *act){ if(!a||!act)return; extern gboolean gtk_action_get_sensitive(GtkAction*); extern gboolean gtk_action_get_visible(GtkAction*); gtk_widget_set_sensitive((GtkWidget*)a,gtk_action_get_sensitive(act)); gtk_widget_set_visible((GtkWidget*)a,gtk_action_get_visible(act)); }

/* ---------------- legacy GtkArg / args ---------------- */
GtkArg *gtk_arg_new(GtkType t){ GtkArg *a=g_new0(GtkArg,1); a->type=t; return a; }
GtkArg *gtk_arg_copy(GtkArg *src,GtkArg *dst){ if(!src||!dst)return dst; *dst=*src; if(src->name)dst->name=g_strdup(src->name); return dst; }
void gtk_arg_free(GtkArg *a,gboolean contents){ if(!a)return; if(contents){ if(a->name)g_free(a->name); if((a->type==1||a->type==2)&&a->d.string)g_free(a->d.string); } g_free(a); }
gchar *gtk_arg_name_strip_type(const gchar *name){ if(!name)return NULL; const char *c=strchr(name,':'); return c?g_strndup(name,(gsize)(c-name)):g_strdup(name); }
GtkArgInfo *gtk_arg_type_new_static(GtkType base,const gchar *name,guint off,GHashTable *t,GtkType type,guint flags,guint id){ GtkArgInfo *info=g_new0(int,1); (void)base;(void)name;(void)off;(void)t;(void)type;(void)flags;(void)id; return info; }
gint gtk_arg_info_equal(gconstpointer a,gconstpointer b){ return a==b; }
guint gtk_arg_info_hash(gconstpointer a){ return (guint)((uintptr_t)a>>4); }
gboolean gtk_arg_values_equal(const GtkArg *a,const GtkArg *b){ if(!a||!b)return FALSE; if(a->type!=b->type)return FALSE; if(a->type==1||a->type==2)return g_strcmp0(a->d.string,b->d.string)==0; if(a->type==3)return a->d.int_data==b->d.int_data; if(a->type==4)return a->d.uint_data==b->d.uint_data; return a->d.pointer_data==b->d.pointer_data; }
void gtk_arg_reset(GtkArg *a){ if(a){ a->name=NULL; memset(&a->d,0,sizeof(a->d)); } }
void gtk_arg_to_valueloc(GtkArg *a,gpointer loc){ if(a&&loc)memcpy(loc,&a->d,sizeof(a->d)); }
gchar *gtk_arg_get_info(GtkType t,GHashTable *ht,const gchar *name,GtkArgInfo **info){ (void)t;(void)ht; if(info)*info=g_new0(int,1); return g_strdup(name?name:""); }
void gtk_args_collect_cleanup(GSList *args,GSList *infos){ for(GSList *l=args;l;l=l->next)g_free(l->data); g_slist_free(args); for(GSList *l=infos;l;l=l->next)g_free(l->data); g_slist_free(infos); }
gchar *gtk_args_collect(GtkType type,GHashTable *ht,GSList **args,GSList **infos,const gchar *first,va_list va){ (void)type;(void)ht;(void)infos; const char *name=first; while(name){ GtkArg *a=gtk_arg_new(0); a->name=g_strdup(name); a->d.pointer_data=va_arg(va,gpointer); if(args)*args=g_slist_append(*args,a); name=va_arg(va,const char*); } return NULL; }
GtkArg *gtk_args_query(GtkType t,GHashTable *ht,guint32 **flags,guint *n){ (void)t;(void)ht; if(flags)*flags=NULL; if(n)*n=0; return NULL; }
void gtk_object_arg_get(GtkObject *o,GtkArg *a,GtkArgInfo *info){ (void)info; if(!o||!a)return; if(!a->name)return; gpointer d=g_object_get_data((GObject*)o,a->name); if(a->type==3)a->d.int_data=GPOINTER_TO_INT(d); else if(a->type==4)a->d.uint_data=GPOINTER_TO_UINT(d); else a->d.pointer_data=d; }
void gtk_object_arg_set(GtkObject *o,GtkArg *a,GtkArgInfo *info){ (void)info; if(!o||!a||!a->name)return; gpointer d; if(a->type==3)d=GINT_TO_POINTER(a->d.int_data); else if(a->type==4)d=GUINT_TO_POINTER(a->d.uint_data); else d=a->d.pointer_data; g_object_set_data((GObject*)o,a->name,d); }
gchar *gtk_object_arg_get_info(GtkType t,const gchar *name,GtkArgInfo **info){ return gtk_arg_get_info(t,NULL,name,info); }
void gtk_object_constructed(GtkObject *o){ (void)o; }
void gtk_object_default_construct(GtkObject *o){ (void)o; }
GtkType gtk_object_get_type(void){ return 1; }
void gtk_object_weakunref(GtkObject *o,GtkDestroyNotify n,gpointer d){ if(o&&n)g_object_weak_unref((GObject*)o,(void(*)(gpointer,GObject*))n,d); }

/* ---------------- binding ---------------- */
void gtk_binding_entry_clear(GtkBindingSet *b,guint key,guint mods){ (void)b;(void)key;(void)mods; }
guint gtk_binding_parse_binding(GScanner *s){ (void)s; return 0; }
void gtk_binding_set_add_path(GtkBindingSet *b,gint path_type,const gchar *pattern,gint priority){ (void)b;(void)path_type;(void)pattern;(void)priority; }

/* ---------------- pattern matching ---------------- */
static gboolean glob_match(const char *p,const char *s){ while(*p){ if(*p=='*'){ while(*p=='*')p++; if(!*p)return TRUE; while(*s){ if(glob_match(p,s))return TRUE; s++; } return FALSE; } if(!*s)return FALSE; if(*p=='?'||*p==*s){ p++;s++;continue;} return FALSE; } return *s==0; }
gboolean gtk_pattern_match_simple(const gchar *pattern,const gchar *string){ return glob_match(pattern?pattern:"",string?string:""); }
gboolean gtk_pattern_match(GtkPatternSpec *pspec,guint len,const gchar *string,const gchar *rev){ (void)len;(void)rev; return pspec&&pspec->pattern?glob_match((const char*)pspec->pattern,string?string:""):FALSE; }
gboolean gtk_pattern_match_string(GtkPatternSpec *pspec,const gchar *string){ return gtk_pattern_match(pspec,string?(guint)strlen(string):0,string,NULL); }
void gtk_pattern_spec_init(GtkPatternSpec *pspec,const gchar *pattern){ if(!pspec)return; g_free(pspec->pattern); g_free(pspec->segs); pspec->pattern=g_strdup(pattern?pattern:""); pspec->segs=NULL; }
void gtk_pattern_spec_free_segs(GtkPatternSpec *pspec){ if(pspec){ g_free(pspec->segs); pspec->segs=NULL; } }

/* ---------------- small leftovers ---------------- */
gint gtk_font_selection_get_size(GtkFontSelection *fs){ (void)fs; return 10; }
void gtk_label_get(GtkLabel *l,gchar **str){ if(!l||!str)return; *str=g_strdup(gtk_label_get_text(l)); }
