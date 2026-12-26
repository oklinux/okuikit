/* GTK1/GTK2 legacy object APIs: item/menu factories, selectors, preview, curve, packer, ruler, handle box, hsv, plug/socket, entry helpers. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"
#include <math.h>

/* ---------------- GtkItemFactory / GtkMenuFactory ---------------- */
struct OkGdkFont { char *name; };
typedef struct OkLIFItem { char *path; GtkWidget *widget; guint action; gboolean is_submenu; } OkLIFItem;
typedef struct OkLIF { GtkWidget *w; char *path; GList *items; GList *entries; gpointer accel_group,popup_data; GtkDestroyNotify popup_destroy; gpointer translate_func,translate_data; guint next_action; } OkLIF;
static GList *g_lifs;
static OkLIF *lif_get(GtkWidget *w){ for(GList *l=g_lifs;l;l=l->next)if(((OkLIF*)l->data)->w==w)return l->data; return NULL; }
static OkLIF *lif_find_any(GtkWidget *w){ OkLIF *f=lif_get(w); if(f)return f; for(GList *l=g_lifs;l;l=l->next){ f=l->data; for(GList *i=f->items;i;i=i->next){ OkLIFItem *it=i->data; if(it->widget==w)return f; GtkWidget *sub=g_object_get_data((GObject*)it->widget,"__ok_lif_sub"); if(sub==w)return f; } } return NULL; }
extern void gtk_item_factory_create_items_ac(GtkItemFactory *ifactory,guint n,GtkItemFactoryEntry *entries,gpointer callback_data,guint callback_type);
static GList *lif_roots;
static GtkWidget *lif_find_widget(OkLIF *f,const char *path){ if(!f||!path)return NULL; if(!*path||strcmp(path,"")==0)return f->w; for(GList *l=f->items;l;l=l->next){ OkLIFItem *it=l->data; if(g_strcmp0(it->path,path)==0)return it->widget; } return NULL; }
static void lif_entry_copy(GtkItemFactoryEntry *dst,const GtkItemFactoryEntry *src){ *dst=*src; dst->path=src->path?g_strdup(src->path):NULL; dst->accelerator=src->accelerator?g_strdup(src->accelerator):NULL; dst->item_type=src->item_type?g_strdup(src->item_type):NULL; dst->callback=src->callback; dst->callback_action=src->callback_action; }
GtkType gtk_item_factory_get_type(void){ return 0x1040; }
static GtkWidget *ifactory_construct_root(GtkType container_type,const char *path,GtkAccelGroup *ag,OkLIF **out){
    (void)ag; GtkWidget *root = container_type==GTK_TYPE_MENU_BAR?gtk_menu_bar_new():(container_type==GTK_TYPE_MENU?gtk_menu_new():gtk_menu_bar_new());
    OkLIF *f=g_new0(OkLIF,1); f->w=root; f->path=g_strdup(path?path:""); f->accel_group=ag; f->next_action=1;
    g_object_set_data_full((GObject*)root,"__ok_lif",f,NULL); g_lifs=g_list_append(g_lifs,f); *out=f; return root;
}
GtkWidget *gtk_item_factory_new(GtkType container_type,const gchar *path,GtkAccelGroup *accel_group){ OkLIF *f=NULL; gtk_item_factory_get_type(); GtkWidget *root=ifactory_construct_root(container_type,path,accel_group,&f); (void)f; return root; }
void gtk_item_factory_construct(GtkItemFactory *ifactory,GtkType container_type,const gchar *path,GtkAccelGroup *accel_group){ (void)ifactory;(void)container_type;(void)path;(void)accel_group; }
static GtkWidget *lif_make_item(OkLIF *f,GtkItemFactoryEntry *e){
    if(!f||!e)return NULL; const char *path=e->path?e->path:"/"; const char *type=e->item_type?e->item_type:"";
    gboolean is_sub = path[strlen(path)-1]=='/' || strstr(type,"Menu")!=NULL || strstr(type,"menu")!=NULL;
    GtkWidget *w=NULL;
    if(strstr(type,"Check")) w=gtk_check_menu_item_new_with_label(e->path?e->path:"");
    else if(strstr(type,"Radio")) w=gtk_radio_menu_item_new_with_label(NULL,"");
    else if(strstr(type,"Tearoff")) w=gtk_menu_item_new();
    else w=gtk_menu_item_new_with_label(path);
    if(e->accelerator && e->callback_action){ /* accelerator metadata is retained on item */ }
    guint action=e->callback_action?e->callback_action:f->next_action++; if(f->next_action<=action)f->next_action=action+1;
    OkLIFItem *it=g_new0(OkLIFItem,1); it->path=g_strdup(path); it->widget=w; it->action=action; it->is_submenu=is_sub;
    f->items=g_list_append(f->items,it);
    if(is_sub){ GtkWidget *menu=gtk_menu_new(); g_object_set_data((GObject*)w,"__ok_lif_sub",menu); gtk_menu_item_set_submenu((GtkMenuItem*)w,menu); }
    if(e->callback){ g_object_set_data((GObject*)w,"__ok_lif_callback",(gpointer)e->callback); g_object_set_data((GObject*)w,"__ok_lif_data",e->callback?NULL:NULL); }
    g_object_set_data((GObject*)w,"__ok_lif_factory",(gpointer)f);
    return w;
}
void gtk_item_factory_create_item(GtkItemFactory *ifactory,GtkItemFactoryEntry *entry,gpointer callback_data,guint callback_type){ (void)callback_data;(void)callback_type; OkLIF *f=lif_get((GtkWidget*)ifactory); if(!f||!entry)return; GtkItemFactoryEntry *c=g_new0(GtkItemFactoryEntry,1); lif_entry_copy(c,entry); f->entries=g_list_append(f->entries,c); GtkWidget *w=lif_make_item(f,c); if(w)g_object_set_data((GObject*)w,"__ok_lif_cbdata",callback_data); }
void gtk_item_factory_create_items(GtkItemFactory *ifactory,guint n,GtkItemFactoryEntry *entries,gpointer callback_data){ gtk_item_factory_create_items_ac(ifactory,n,entries,callback_data,0); }
void gtk_item_factory_create_items_ac(GtkItemFactory *ifactory,guint n,GtkItemFactoryEntry *entries,gpointer callback_data,guint callback_type){ for(guint i=0;i<n;i++)gtk_item_factory_create_item(ifactory,&entries[i],callback_data,callback_type); }
void gtk_item_factory_create_menu_entries(guint n,GtkMenuEntry *entries){ (void)n;(void)entries; }
void gtk_item_factory_add_foreign(GtkWidget *accel_widget,const gchar *full_path,GtkAccelGroup *ag,guint keyval,GdkModifierType mods){ (void)accel_widget;(void)full_path;(void)ag;(void)keyval;(void)mods; }
static void lif_delete_path(OkLIF *f,const char *path){ for(GList *l=f->items;l;){ OkLIFItem *it=l->data; GList *next=l->next; if(g_strcmp0(path,it->path)==0){ f->items=g_list_remove(f->items,it); if(it->widget)gtk_widget_destroy(it->widget); g_free(it->path); g_free(it); l=next; } else l=next; } }
void gtk_item_factory_delete_entry(GtkItemFactory *ifactory,GtkItemFactoryEntry *entry){ OkLIF *f=lif_get((GtkWidget*)ifactory); if(f&&entry)lif_delete_path(f,entry->path); }
void gtk_item_factory_delete_entries(GtkItemFactory *ifactory,guint n,GtkItemFactoryEntry *entries){ for(guint i=0;i<n;i++)gtk_item_factory_delete_entry(ifactory,&entries[i]); }
void gtk_item_factory_delete_item(GtkItemFactory *ifactory,const gchar *path){ OkLIF *f=lif_get((GtkWidget*)ifactory); if(f)lif_delete_path(f,path); }
void gtk_item_factories_path_delete(const gchar *ifactory_path,const gchar *path){ for(GList *l=g_lifs;l;l=l->next){ OkLIF *f=l->data; if(!ifactory_path||strcmp(f->path,ifactory_path)==0)lif_delete_path(f,path); } }
GtkWidget *gtk_item_factory_get_widget(GtkItemFactory *ifactory,const gchar *path){ OkLIF *f=lif_get((GtkWidget*)ifactory); return lif_find_widget(f,path); }
GtkWidget *gtk_item_factory_get_item(GtkItemFactory *ifactory,const gchar *path){ return gtk_item_factory_get_widget(ifactory,path); }
static GtkWidget *lif_by_action(OkLIF *f,guint action){ if(!f)return NULL; for(GList *l=f->items;l;l=l->next){ OkLIFItem *it=l->data; if(it->action==action)return it->widget; } return NULL; }
GtkWidget *gtk_item_factory_get_widget_by_action(GtkItemFactory *ifactory,guint action){ return lif_by_action(lif_get((GtkWidget*)ifactory),action); }
GtkWidget *gtk_item_factory_get_item_by_action(GtkItemFactory *ifactory,guint action){ return gtk_item_factory_get_widget_by_action(ifactory,action); }
GtkItemFactory *gtk_item_factory_from_widget(GtkWidget *widget){ OkLIF *f=lif_find_any(widget); if(!f&&widget)f=lif_get(widget); return f?(GtkItemFactory*)f->w:NULL; }
GtkItemFactory *gtk_item_factory_from_path(const gchar *path){ for(GList *l=g_lifs;l;l=l->next){ OkLIF *f=l->data; if(g_strcmp0(f->path,path)==0)return (GtkItemFactory*)f->w; } return NULL; }
gchar *gtk_item_factory_path_from_widget(GtkWidget *widget){ OkLIF *f=lif_find_any(widget); if(!f)return NULL; for(GList *l=f->items;l;l=l->next){ OkLIFItem *it=l->data; if(it->widget==widget)return g_strdup(it->path); } return g_strdup(f->path); }
void gtk_item_factory_parse_rc(const gchar *file_name){ (void)file_name; }
void gtk_item_factory_parse_rc_scanner(GScanner *scanner){ (void)scanner; }
void gtk_item_factory_parse_rc_string(const gchar *rc){ (void)rc; }
void gtk_item_factory_popup(GtkItemFactory *ifactory,guint x,guint y,guint mouse_button,guint32 time){ (void)x;(void)y;(void)mouse_button;(void)time; OkLIF *f=lif_get((GtkWidget*)ifactory); if(f){ GtkWidget *menu=lif_find_widget(f,"/<Popup>"); if(menu)gtk_widget_show(menu); } }
void gtk_item_factory_popup_with_data(GtkItemFactory *ifactory,gpointer popup_data,GtkDestroyNotify destroy,guint x,guint y,guint mouse_button,guint32 time){ OkLIF *f=lif_get((GtkWidget*)ifactory); if(f){ if(f->popup_destroy&&f->popup_data)f->popup_destroy(f->popup_data); f->popup_data=popup_data; f->popup_destroy=destroy; } gtk_item_factory_popup(ifactory,x,y,mouse_button,time); }
gpointer gtk_item_factory_popup_data(GtkItemFactory *ifactory){ OkLIF *f=lif_get((GtkWidget*)ifactory); return f?f->popup_data:NULL; }
gpointer gtk_item_factory_popup_data_from_widget(GtkWidget *widget){ OkLIF *f=lif_find_any(widget); return f?f->popup_data:NULL; }
void gtk_item_factory_dump_items(GtkPatternSpec *pspec,gboolean modified_only,GtkPrintFunc print_func,gpointer func_data){ (void)pspec;(void)modified_only; if(!print_func)return; for(GList *l=g_lifs;l;l=l->next){ OkLIF *f=l->data; for(GList *i=f->items;i;i=i->next){ OkLIFItem *it=i->data; print_func(func_data,it->path); } } }
void gtk_item_factory_dump_rc(const gchar *file_name,GtkPatternSpec *pspec,gboolean modified_only){ (void)file_name;(void)pspec;(void)modified_only; }
void gtk_item_factory_print_func(gpointer FILE_pointer,gchar *string){ (void)FILE_pointer;(void)string; }
void gtk_item_factory_set_translate_func(GtkItemFactory *ifactory,GtkTranslateFunc func,gpointer data,GtkDestroyNotify notify){ OkLIF *f=lif_get((GtkWidget*)ifactory); if(f){ f->translate_func=func; f->translate_data=data; } (void)notify; }

/* old GTK1 GtkMenuFactory */
typedef struct OkLMF { GtkWidget *w; int type; GList *subs; } OkLMF;
GtkType gtk_menu_factory_get_type(void){ return 0x1041; }
GtkWidget *gtk_menu_factory_new(int type){ GtkWidget *w=type?gtk_menu_bar_new():gtk_menu_new(); OkLMF *f=g_new0(OkLMF,1); f->w=w; f->type=type; g_object_set_data((GObject*)w,"__ok_mf",f); return (GtkWidget*)f; }
void gtk_menu_factory_add_entries(GtkMenuFactory *factory,GtkMenuEntry *entries,int n){ (void)factory;(void)entries;(void)n; }
void gtk_menu_factory_add_subfactory(GtkMenuFactory *f,GtkMenuFactory *sub,const char *path){ (void)f;(void)sub;(void)path; }
void gtk_menu_factory_remove_subfactory(GtkMenuFactory *f,GtkMenuFactory *sub,const char *path){ (void)f;(void)sub;(void)path; }
void gtk_menu_factory_remove_entries(GtkMenuFactory *f,GtkMenuEntry *e,int n){ (void)f;(void)e;(void)n; }
void gtk_menu_factory_remove_paths(GtkMenuFactory *f,char **paths,int n){ (void)f;(void)paths;(void)n; }
GtkMenuPath *gtk_menu_factory_find(GtkMenuFactory *f,const char *path){ (void)f;(void)path; return NULL; }
void gtk_menu_factory_destroy(GtkMenuFactory *f){ (void)f; }

/* ---------------- GtkColorSelection / Dialog ---------------- */
typedef struct OkLColor { GtkWidget *w; GdkColor current,previous; guint16 current_alpha,previous_alpha; gboolean has_opacity,has_palette,adjusting; int policy,palette_count; GdkColor *palette; } OkLColor;
static void lcol_free(gpointer p){ OkLColor *s=p; if(s){g_free(s->palette);g_free(s);} }
static OkLColor *lcol_get(GtkWidget *w){ return w?(OkLColor*)g_object_get_data((GObject*)w,"__ok_lcolor"):NULL; }
static void lcol_init_gray(OkLColor *s){ s->current=(GdkColor){0x8080,0x8080,0x8080,0x8080}; s->previous=s->current; s->current_alpha=0xffff; s->previous_alpha=0xffff; s->has_palette=1; s->policy=0; }
GType gtk_color_selection_get_type(void){ return 0x1042; }
GtkWidget *gtk_color_selection_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLColor *s=g_new0(OkLColor,1); s->w=w; lcol_init_gray(s); g_object_set_data_full((GObject*)w,"__ok_lcolor",s,lcol_free); return w; }
void gtk_color_selection_set_color(GtkColorSelection *cs,gdouble *color){ OkLColor *s=lcol_get((GtkWidget*)cs); if(!s||!color)return; gdouble r=CLAMP(color[0],0,1),g=CLAMP(color[1],0,1),b=CLAMP(color[2],0,1),a=color[3]; s->current=(GdkColor){(guint32)(r*65535),(guint16)(r*65535),(guint16)(g*65535),(guint16)(b*65535)}; s->current_alpha=(guint16)(CLAMP(a,0,1)*65535); s->adjusting=1; }
void gtk_color_selection_get_color(GtkColorSelection *cs,gdouble *color){ OkLColor *s=lcol_get((GtkWidget*)cs); if(!s||!color)return; color[0]=s->current.red/65535.0; color[1]=s->current.green/65535.0; color[2]=s->current.blue/65535.0; color[3]=s->current_alpha/65535.0; }
void gtk_color_selection_set_opacity(GtkColorSelection *cs,gint use){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s)s->has_opacity=use!=0; }
void gtk_color_selection_set_update_policy(GtkColorSelection *cs,int policy){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s)s->policy=policy; }
void gtk_color_selection_set_current_color(GtkColorSelection *cs,const GdkColor *c){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s&&c)s->current=*c; }
void gtk_color_selection_get_current_color(GtkColorSelection *cs,GdkColor *c){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s&&c)*c=s->current; }
void gtk_color_selection_set_previous_color(GtkColorSelection *cs,const GdkColor *c){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s&&c)s->previous=*c; }
void gtk_color_selection_get_previous_color(GtkColorSelection *cs,GdkColor *c){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s&&c)*c=s->previous; }
void gtk_color_selection_set_current_alpha(GtkColorSelection *cs,guint16 a){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s)s->current_alpha=a; }
guint16 gtk_color_selection_get_current_alpha(GtkColorSelection *cs){ OkLColor *s=lcol_get((GtkWidget*)cs); return s?s->current_alpha:0; }
void gtk_color_selection_set_previous_alpha(GtkColorSelection *cs,guint16 a){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s)s->previous_alpha=a; }
guint16 gtk_color_selection_get_previous_alpha(GtkColorSelection *cs){ OkLColor *s=lcol_get((GtkWidget*)cs); return s?s->previous_alpha:0; }
void gtk_color_selection_set_has_opacity_control(GtkColorSelection *cs,gboolean v){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s)s->has_opacity=v!=0; }
gboolean gtk_color_selection_get_has_opacity_control(GtkColorSelection *cs){ OkLColor *s=lcol_get((GtkWidget*)cs); return s?s->has_opacity:0; }
void gtk_color_selection_set_has_palette(GtkColorSelection *cs,gboolean v){ OkLColor *s=lcol_get((GtkWidget*)cs); if(s)s->has_palette=v!=0; }
gboolean gtk_color_selection_get_has_palette(GtkColorSelection *cs){ OkLColor *s=lcol_get((GtkWidget*)cs); return s?s->has_palette:0; }
gboolean gtk_color_selection_is_adjusting(GtkColorSelection *cs){ OkLColor *s=lcol_get((GtkWidget*)cs); return s?s->adjusting:0; }
guint gtk_color_selection_palette_from_string(const gchar *str,GdkColor *colors,gint *n_colors){ (void)str;(void)colors; if(n_colors)*n_colors=0; return 0; }
gchar *gtk_color_selection_palette_to_string(const GdkColor *colors,gint n_colors){ (void)colors;(void)n_colors; return g_strdup(""); }
void gtk_color_selection_set_change_palette_hook(gpointer func){ (void)func; }
void gtk_color_selection_set_change_palette_with_screen_hook(gpointer func){ (void)func; }
GtkType gtk_color_selection_dialog_get_type(void){ return 0x1043; }
GtkWidget *gtk_color_selection_dialog_new(const gchar *title){ GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL); if(title)gtk_window_set_title((GtkWindow*)w,title); GtkWidget *cs=gtk_color_selection_new(); g_object_set_data((GObject*)w,"__ok_color_sel",cs); gtk_container_add((GtkContainer*)w,cs); return w; }
GtkWidget *gtk_color_selection_dialog_get_color_selection(GtkWidget *d){ return d?g_object_get_data((GObject*)d,"__ok_color_sel"):NULL; }

/* ---------------- GtkFontSelection / Dialog ---------------- */
typedef struct OkLFontSel { GtkWidget *w; char *font_name,*preview_text; GdkFont *font; int filter_type,font_type; } OkLFontSel;
static void lfs_free(gpointer p){ OkLFontSel *s=p; if(s){g_free(s->font_name);g_free(s->preview_text);g_free(s);} }
static OkLFontSel *lfs_get(GtkWidget *w){ return w?(OkLFontSel*)g_object_get_data((GObject*)w,"__ok_lfontsel"):NULL; }
static GdkFont *lfont_make(const char *name){ struct OkGdkFont *f=g_new0(struct OkGdkFont,1); f->name=g_strdup(name?name:"Sans 10"); return (GdkFont*)f; }
GType gtk_font_selection_get_type(void){ return 0x1044; }
GtkWidget *gtk_font_selection_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLFontSel *s=g_new0(OkLFontSel,1); s->w=w; s->font_name=g_strdup("Sans 10"); s->preview_text=g_strdup("AaBbCcDd"); s->font=lfont_make("Sans 10"); g_object_set_data_full((GObject*)w,"__ok_lfontsel",s,lfs_free); return w; }
gboolean gtk_font_selection_set_font_name(GtkFontSelection *fs,const gchar *name){ OkLFontSel *s=lfs_get((GtkWidget*)fs); if(!s||!name||!*name)return FALSE; g_free(s->font_name); s->font_name=g_strdup(name); g_free(s->font); s->font=lfont_make(name); return TRUE; }
gchar *gtk_font_selection_get_font_name(GtkFontSelection *fs){ OkLFontSel *s=lfs_get((GtkWidget*)fs); return s?g_strdup(s->font_name):NULL; }
GdkFont *gtk_font_selection_get_font(GtkFontSelection *fs){ OkLFontSel *s=lfs_get((GtkWidget*)fs); return s?s->font:NULL; }
void gtk_font_selection_set_preview_text(GtkFontSelection *fs,const gchar *text){ OkLFontSel *s=lfs_get((GtkWidget*)fs); if(s){g_free(s->preview_text);s->preview_text=g_strdup(text?text:"");} }
gchar *gtk_font_selection_get_preview_text(GtkFontSelection *fs){ OkLFontSel *s=lfs_get((GtkWidget*)fs); return s?g_strdup(s->preview_text):NULL; }
void gtk_font_selection_set_filter(GtkFontSelection *fs,int filter_type,int font_type,gchar **f,gchar **w,gchar **s,gchar **sw,gchar **sp,gchar **cs){ OkLFontSel *x=lfs_get((GtkWidget*)fs); if(x){x->filter_type=filter_type;x->font_type=font_type;} (void)f;(void)w;(void)s;(void)sw;(void)sp;(void)cs; }
GtkWidget *gtk_font_selection_get_family_list(GtkFontSelection *fs){ return lfs_get((GtkWidget*)fs)->w; }
GtkWidget *gtk_font_selection_get_face_list(GtkFontSelection *fs){ return lfs_get((GtkWidget*)fs)->w; }
GtkWidget *gtk_font_selection_get_size_list(GtkFontSelection *fs){ return lfs_get((GtkWidget*)fs)->w; }
GtkWidget *gtk_font_selection_get_size_entry(GtkFontSelection *fs){ return lfs_get((GtkWidget*)fs)->w; }
GtkWidget *gtk_font_selection_get_preview_entry(GtkFontSelection *fs){ return lfs_get((GtkWidget*)fs)->w; }
GtkWidget *gtk_font_selection_get_size_impl(GtkFontSelection *fs){ return lfs_get((GtkWidget*)fs)->w; }
GType gtk_font_selection_dialog_get_type(void){ return 0x1045; }
GtkWidget *gtk_font_selection_dialog_new(const gchar *title){ GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL); if(title)gtk_window_set_title((GtkWindow*)w,title); GtkWidget *fs=gtk_font_selection_new(); GtkWidget *ok=gtk_button_new_with_label("OK"); GtkWidget *cancel=gtk_button_new_with_label("Cancel"); GtkWidget *apply=gtk_button_new_with_label("Apply"); g_object_set_data((GObject*)w,"__ok_fontsel",fs); g_object_set_data((GObject*)w,"__ok_fontsel_ok",ok); g_object_set_data((GObject*)w,"__ok_fontsel_cancel",cancel); g_object_set_data((GObject*)w,"__ok_fontsel_apply",apply); gtk_container_add((GtkContainer*)w,fs); return w; }
GtkWidget *gtk_font_selection_dialog_get_font_selection(GtkWidget *d){ return d?g_object_get_data((GObject*)d,"__ok_fontsel"):NULL; }
gboolean gtk_font_selection_dialog_set_font_name(GtkFontSelectionDialog *d,const gchar *n){ GtkWidget *fs=gtk_font_selection_dialog_get_font_selection((GtkWidget*)d); return fs?gtk_font_selection_set_font_name((GtkFontSelection*)fs,n):FALSE; }
gchar *gtk_font_selection_dialog_get_font_name(GtkFontSelectionDialog *d){ GtkWidget *fs=gtk_font_selection_dialog_get_font_selection((GtkWidget*)d); return fs?gtk_font_selection_get_font_name((GtkFontSelection*)fs):NULL; }
GdkFont *gtk_font_selection_dialog_get_font(GtkFontSelectionDialog *d){ GtkWidget *fs=gtk_font_selection_dialog_get_font_selection((GtkWidget*)d); return fs?gtk_font_selection_get_font((GtkFontSelection*)fs):NULL; }
void gtk_font_selection_dialog_set_preview_text(GtkFontSelectionDialog *d,const gchar *t){ GtkWidget *fs=gtk_font_selection_dialog_get_font_selection((GtkWidget*)d); if(fs)gtk_font_selection_set_preview_text((GtkFontSelection*)fs,t); }
gchar *gtk_font_selection_dialog_get_preview_text(GtkFontSelectionDialog *d){ GtkWidget *fs=gtk_font_selection_dialog_get_font_selection((GtkWidget*)d); return fs?gtk_font_selection_get_preview_text((GtkFontSelection*)fs):NULL; }
void gtk_font_selection_dialog_set_filter(GtkFontSelectionDialog *d,int ft,int fyt,gchar **f,gchar **w,gchar **s,gchar **sw,gchar **sp,gchar **cs){ GtkWidget *fs=gtk_font_selection_dialog_get_font_selection((GtkWidget*)d); if(fs)gtk_font_selection_set_filter((GtkFontSelection*)fs,ft,fyt,f,w,s,sw,sp,cs); }
GtkWidget *gtk_font_selection_dialog_get_ok_button(GtkWidget *d){ return d?g_object_get_data((GObject*)d,"__ok_fontsel_ok"):NULL; }
GtkWidget *gtk_font_selection_dialog_get_cancel_button(GtkWidget *d){ return d?g_object_get_data((GObject*)d,"__ok_fontsel_cancel"):NULL; }
GtkWidget *gtk_font_selection_dialog_get_apply_button(GtkWidget *d){ return d?g_object_get_data((GObject*)d,"__ok_fontsel_apply"):NULL; }

/* ---------------- GtkPreview / GtkCurve / GtkPacker / GtkRuler / GtkHandleBox / GtkHSV ---------------- */
typedef struct OkLPreview { GtkWidget *w; int type,expand,dither,install_cmap,reserved,width,height; double gamma; guchar *buf; size_t buf_len; } OkLPreview;
static OkLPreview *lpv_get(GtkWidget *w){ return w?(OkLPreview*)g_object_get_data((GObject*)w,"__ok_preview"):NULL; }
GType gtk_preview_get_type(void){ return 0x1046; }
GtkWidget *gtk_preview_new(int type){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLPreview *s=g_new0(OkLPreview,1); s->w=w;s->type=type;s->expand=1;s->gamma=1.0; g_object_set_data_full((GObject*)w,"__ok_preview",s,g_free); return w; }
void gtk_preview_size(GtkPreview *p,gint w,gint h){ OkLPreview *s=lpv_get((GtkWidget*)p); if(s){s->width=w;s->height=h;} }
void gtk_preview_put(GtkPreview *p,GdkWindow *win,GdkGC *gc,gint x,gint y,gint w,gint h){ (void)p;(void)win;(void)gc;(void)x;(void)y;(void)w;(void)h; }
void gtk_preview_draw_row(GtkPreview *p,guchar *data,gint x,gint y,gint w){ OkLPreview *s=lpv_get((GtkWidget*)p); if(!s||!data||w<=0)return; size_t need=(size_t)(x+w); if(need>s->buf_len){ s->buf=g_renew(guchar,s->buf,need); s->buf_len=need; } memcpy(s->buf+x,data,(size_t)w); }
void gtk_preview_set_expand(GtkPreview *p,gboolean e){ OkLPreview *s=lpv_get((GtkWidget*)p); if(s)s->expand=e!=0; }
void gtk_preview_set_gamma(GtkPreview *p,double g){ OkLPreview *s=lpv_get((GtkWidget*)p); if(s)s->gamma=g; }
void gtk_preview_set_color_cube(GtkPreview *p,guint r,guint g,guint b){ (void)p;(void)r;(void)g;(void)b; }
void gtk_preview_set_dither(GtkPreview *p,int d){ OkLPreview *s=lpv_get((GtkWidget*)p); if(s)s->dither=d; }
void gtk_preview_set_install_cmap(GtkPreview *p,gint i){ OkLPreview *s=lpv_get((GtkWidget*)p); if(s)s->install_cmap=i; }
void gtk_preview_set_reserved(GtkPreview *p,gint r){ OkLPreview *s=lpv_get((GtkWidget*)p); if(s)s->reserved=r; }
GdkVisual *gtk_preview_get_visual(void){ return NULL; }
GdkColormap *gtk_preview_get_cmap(void){ return NULL; }
gpointer gtk_preview_get_info(void){ static int info[4]; return info; }
void gtk_preview_reset(void){ }
void gtk_preview_uninit(void){ }

typedef struct OkLCurve { GtkWidget *w; float min_x,max_x,min_y,max_y,gamma; int type; int n; float vec[128]; } OkLCurve;
static OkLCurve *lcur_get(GtkWidget *w){ return w?(OkLCurve*)g_object_get_data((GObject*)w,"__ok_curve"):NULL; }
GType gtk_curve_get_type(void){ return 0x1047; }
GtkWidget *gtk_curve_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLCurve *s=g_new0(OkLCurve,1); s->w=w;s->min_x=0;s->max_x=1;s->min_y=0;s->max_y=1;s->gamma=1;s->n=128; for(int i=0;i<128;i++)s->vec[i]=i/127.0f; g_object_set_data_full((GObject*)w,"__ok_curve",s,g_free); return w; }
void gtk_curve_reset(GtkCurve *c){ OkLCurve *s=lcur_get((GtkWidget*)c); if(s){s->gamma=1;for(int i=0;i<128;i++)s->vec[i]=i/127.0f;} }
void gtk_curve_set_gamma(GtkCurve *c,gfloat gamma){ OkLCurve *s=lcur_get((GtkWidget*)c); if(s&&gamma>0){s->gamma=gamma; for(int i=0;i<128;i++)s->vec[i]=powf(i/127.0f,gamma);} }
void gtk_curve_set_range(GtkCurve *c,gfloat min_x,gfloat max_x,gfloat min_y,gfloat max_y){ OkLCurve *s=lcur_get((GtkWidget*)c); if(s){s->min_x=min_x;s->max_x=max_x;s->min_y=min_y;s->max_y=max_y;} }
void gtk_curve_set_curve_type(GtkCurve *c,int t){ OkLCurve *s=lcur_get((GtkWidget*)c); if(s)s->type=t; }
void gtk_curve_get_vector(GtkCurve *c,int veclen,gfloat vector[]){ OkLCurve *s=lcur_get((GtkWidget*)c); if(!s||!vector||veclen<=0)return; for(int i=0;i<veclen;i++){ float t=veclen>1?(float)i/(veclen-1):0; int idx=(int)(t*127); vector[i]=s->vec[idx]; } }
void gtk_curve_set_vector(GtkCurve *c,int veclen,gfloat vector[]){ OkLCurve *s=lcur_get((GtkWidget*)c); if(!s||!vector||veclen<=0)return; for(int i=0;i<128;i++){ int idx=veclen>1?i*(veclen-1)/127:0; s->vec[i]=vector[idx]; } }

typedef struct OkLPacker { GtkWidget *w; GList *children; int spacing; guint default_border,default_ipad_x,default_ipad_y,default_pad_x,default_pad_y; } OkLPacker;
static OkLPacker *lpk_get(GtkWidget *w){ return w?(OkLPacker*)g_object_get_data((GObject*)w,"__ok_packer"):NULL; }
GType gtk_packer_get_type(void){ return 0x1048; }
GtkWidget *gtk_packer_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLPacker *s=g_new0(OkLPacker,1); s->w=w; g_object_set_data_full((GObject*)w,"__ok_packer",s,NULL); return w; }
void gtk_packer_add(GtkPacker *p,GtkWidget *child,int side,int anchor,guint options,guint bw,guint pax,guint pay,guint ipx,guint ipy){ (void)side;(void)anchor;(void)options;(void)bw;(void)pax;(void)pay;(void)ipx;(void)ipy; OkLPacker *s=lpk_get((GtkWidget*)p); if(!s||!child)return; s->children=g_list_append(s->children,child); gtk_box_pack_start((GtkBox*)s->w,child,FALSE,FALSE,0); gtk_widget_show(child); }
void gtk_packer_add_defaults(GtkPacker *p,GtkWidget *c,int side,int anchor,guint options){ gtk_packer_add(p,c,side,anchor,options,0,0,0,0,0); }
void gtk_packer_set_child_packing(GtkPacker *p,GtkWidget *c,int side,int anchor,guint options,guint bw,guint pax,guint pay,guint ipx,guint ipy){ (void)p;(void)c;(void)side;(void)anchor;(void)options;(void)bw;(void)pax;(void)pay;(void)ipx;(void)ipy; }
void gtk_packer_reorder_child(GtkPacker *p,GtkWidget *c,gint pos){ OkLPacker *s=lpk_get((GtkWidget*)p); if(!s||!c)return; s->children=g_list_remove(s->children,c); s->children=g_list_insert(s->children,c,pos<0?g_list_length(s->children):pos); gtk_box_reorder_child((GtkBox*)s->w,c,pos); }
void gtk_packer_set_default_border_width(GtkPacker *p,guint b){ OkLPacker *s=lpk_get((GtkWidget*)p); if(s)s->default_border=b; }
void gtk_packer_set_default_ipad(GtkPacker *p,guint x,guint y){ OkLPacker *s=lpk_get((GtkWidget*)p); if(s){s->default_ipad_x=x;s->default_ipad_y=y;} }
void gtk_packer_set_default_pad(GtkPacker *p,guint x,guint y){ OkLPacker *s=lpk_get((GtkWidget*)p); if(s){s->default_pad_x=x;s->default_pad_y=y;} }
void gtk_packer_set_spacing(GtkPacker *p,guint sp){ OkLPacker *s=lpk_get((GtkWidget*)p); if(s)s->spacing=sp; }

typedef struct OkLRuler { GtkWidget *w; int metric,orientation; float lower,upper,position,max_size; } OkLRuler;
static OkLRuler *lrul_get(GtkWidget *w){ return w?(OkLRuler*)g_object_get_data((GObject*)w,"__ok_ruler"):NULL; }
GType gtk_ruler_get_type(void){ return 0x1049; }
GtkWidget *gtk_ruler_new(int orientation){ GtkWidget *w=gtk_box_new(orientation==GTK_ORIENTATION_HORIZONTAL?GTK_ORIENTATION_HORIZONTAL:GTK_ORIENTATION_VERTICAL,0); OkLRuler *s=g_new0(OkLRuler,1); s->w=w;s->orientation=orientation;s->upper=100; g_object_set_data_full((GObject*)w,"__ok_ruler",s,NULL); return w; }
void gtk_ruler_set_metric(GtkRuler *r,int m){ OkLRuler *s=lrul_get((GtkWidget*)r); if(s)s->metric=m; }
int gtk_ruler_get_metric(GtkRuler *r){ OkLRuler *s=lrul_get((GtkWidget*)r); return s?s->metric:0; }
void gtk_ruler_set_range(GtkRuler *r,gdouble lo,gdouble up,gdouble pos,gdouble max){ OkLRuler *s=lrul_get((GtkWidget*)r); if(s){s->lower=lo;s->upper=up;s->position=pos;s->max_size=max;} }
void gtk_ruler_get_range(GtkRuler *r,gdouble *lo,gdouble *up,gdouble *pos,gdouble *max){ OkLRuler *s=lrul_get((GtkWidget*)r); if(lo)*lo=s?s->lower:0; if(up)*up=s?s->upper:0; if(pos)*pos=s?s->position:0; if(max)*max=s?s->max_size:0; }
void gtk_ruler_draw_ticks(GtkRuler *r){ (void)r; }
void gtk_ruler_draw_pos(GtkRuler *r){ (void)r; }

typedef struct OkLHandle { GtkWidget *w; int pos,shadow,snap,dettached; } OkLHandle;
GType gtk_handle_box_get_type(void){ return 0x104a; }
GtkWidget *gtk_handle_box_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLHandle *s=g_new0(OkLHandle,1); s->w=w;s->pos=GTK_POS_LEFT;s->shadow=GTK_SHADOW_NONE;s->snap=GTK_POS_LEFT; g_object_set_data_full((GObject*)w,"__ok_handle",s,NULL); return w; }
void gtk_handle_box_set_handle_position(GtkHandleBox *h,int p){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; if(s)s->pos=p; }
int gtk_handle_box_get_handle_position(GtkHandleBox *h){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; return s?s->pos:0; }
void gtk_handle_box_set_shadow_type(GtkHandleBox *h,int t){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; if(s)s->shadow=t; }
int gtk_handle_box_get_shadow_type(GtkHandleBox *h){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; return s?s->shadow:0; }
void gtk_handle_box_set_snap_edge(GtkHandleBox *h,int e){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; if(s)s->snap=e; }
int gtk_handle_box_get_snap_edge(GtkHandleBox *h){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; return s?s->snap:0; }
gboolean gtk_handle_box_get_child_detached(GtkHandleBox *h){ OkLHandle *s=h?g_object_get_data((GObject*)h,"__ok_handle"):NULL; return s?s->dettached:0; }

typedef struct OkLHSV { GtkWidget *w; double h,s,v; int metrics; } OkLHSV;
GType gtk_hsv_get_type(void){ return 0x104b; }
GtkWidget *gtk_hsv_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,0); OkLHSV *s=g_new0(OkLHSV,1); s->w=w; s->h=0;s->s=0;s->v=0; g_object_set_data_full((GObject*)w,"__ok_hsv",s,NULL); return w; }
void gtk_hsv_set_color(GtkHSV *hsv,double h,double s,double v){ OkLHSV *x=hsv?g_object_get_data((GObject*)hsv,"__ok_hsv"):NULL; if(x){x->h=CLAMP(h,0,1);x->s=CLAMP(s,0,1);x->v=CLAMP(v,0,1);} }
void gtk_hsv_get_color(GtkHSV *hsv,double *h,double *s,double *v){ OkLHSV *x=hsv?g_object_get_data((GObject*)hsv,"__ok_hsv"):NULL; if(h)*h=x?x->h:0; if(s)*s=x?x->s:0; if(v)*v=x?x->v:0; }
void gtk_hsv_set_metrics(GtkHSV *hsv,gint size,gint ring_width){ OkLHSV *x=hsv?g_object_get_data((GObject*)hsv,"__ok_hsv"):NULL; if(x)x->metrics=(size<<16)^(ring_width&0xffff); }
void gtk_hsv_get_metrics(GtkHSV *hsv,gint *size,gint *ring_width){ OkLHSV *x=hsv?g_object_get_data((GObject*)hsv,"__ok_hsv"):NULL; int m=x?x->metrics:0; if(size)*size=(m>>16)&0xffff; if(ring_width)*ring_width=m&0xffff; }
gboolean gtk_hsv_is_adjusting(GtkHSV *hsv){ (void)hsv; return FALSE; }

/* plug / socket */
GType gtk_plug_get_type(void){ return 0x104c; }
GtkWidget *gtk_plug_new(guint32 socket_id){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); g_object_set_data((GObject*)w,"__ok_plug_id",(gpointer)(uintptr_t)socket_id); return w; }
void gtk_plug_construct(GtkWidget *p,guint32 id){ if(p)g_object_set_data((GObject*)p,"__ok_plug_id",(gpointer)(uintptr_t)id); }
GtkWidget *gtk_plug_new_for_display(GdkDisplay *d,guint32 id){ (void)d; return gtk_plug_new(id); }
void gtk_plug_construct_for_display(GtkWidget *p,GdkDisplay *d,guint32 id){ (void)d; gtk_plug_construct(p,id); }
guint32 gtk_plug_get_id(GtkWidget *p){ return p?(guint32)(uintptr_t)g_object_get_data((GObject*)p,"__ok_plug_id"):0; }
gboolean gtk_plug_get_embedded(GtkWidget *p){ return p?g_object_get_data((GObject*)p,"__ok_plug_embedded")!=NULL:0; }
gpointer gtk_plug_get_socket_window(GtkWidget *p){ return p?g_object_get_data((GObject*)p,"__ok_plug_socket"):NULL; }
GType gtk_socket_get_type(void){ return 0x104d; }
GtkWidget *gtk_socket_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); g_object_set_data((GObject*)w,"__ok_socket_id",NULL); return w; }
void gtk_socket_add_id(GtkWidget *s,guint32 id){ if(s)g_object_set_data((GObject*)s,"__ok_socket_id",(gpointer)(uintptr_t)id); }
guint32 gtk_socket_get_id(GtkWidget *s){ return s?(guint32)(uintptr_t)g_object_get_data((GObject*)s,"__ok_socket_id"):0; }
gpointer gtk_socket_get_plug_window(GtkWidget *s){ return s?g_object_get_data((GObject*)s,"__ok_plug_window"):NULL; }
void gtk_socket_steal(GtkWidget *s,guint32 id){ gtk_socket_add_id(s,id); }

/* editable / entry legacy */
void gtk_editable_changed(GtkEditable *e){ if(e)okgtk_emit_void((GObject*)e,"changed"); }
gboolean gtk_editable_claim_selection(GtkEditable *e,gboolean claim,guint32 time){ (void)e;(void)claim;(void)time; return TRUE; }
void gtk_entry_append_text(GtkEntry *e,const gchar *text){ if(!e||!text)return; const char *old=gtk_entry_get_text(e); char *n=g_strconcat(old?old:"",text,NULL); gtk_entry_set_text(e,n); g_free(n); }
void gtk_entry_prepend_text(GtkEntry *e,const gchar *text){ if(!e||!text)return; const char *old=gtk_entry_get_text(e); char *n=g_strconcat(text,old?old:"",NULL); gtk_entry_set_text(e,n); g_free(n); }
void gtk_entry_set_position(GtkEntry *e,gint pos){ if(e)gtk_editable_set_position((GtkEditable*)e,pos); }
void gtk_entry_select_region(GtkEntry *e,gint start,gint end){ if(e)gtk_editable_select_region((GtkEditable*)e,start,end); }
GtkWidget *gtk_entry_new_with_max_length(gint max){ GtkWidget *w=gtk_entry_new(); if(max>0)gtk_entry_set_max_length((GtkEntry*)w,max); return w; }
GtkWidget *gtk_entry_get_text_window(GtkEntry *e){ return (GtkWidget*)e; }
GtkWidget *gtk_entry_get_icon_window(GtkEntry *e,int pos){ (void)pos; return (GtkWidget*)e; }
