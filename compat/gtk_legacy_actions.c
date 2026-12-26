/* GTK2 legacy GtkAction / GtkActionGroup / GtkUIManager / GtkStatusIcon / GtkStock bridges. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"

typedef struct OkLAction {
    GtkWidget *w; char *name,*label,*short_label,*tooltip,*stock_id,*icon_name;
    gpointer gicon; gboolean sensitive,visible,visible_h,visible_v,important,always_show_image;
    int block_count; gpointer accel_closure; char *accel_path; GtkActionCallback callback; gpointer data;
    GList *proxies; int is_toggle,is_radio,active,draw_as_radio; int radio_value,radio_current; GList *radio_group;
} OkLAction;
static OkLAction *la_get(GtkWidget *w){ return w?(OkLAction*)g_object_get_data((GObject*)w,"__ok_action"):NULL; }
static void la_free(gpointer p){ OkLAction *a=p; if(!a)return; g_free(a->name);g_free(a->label);g_free(a->short_label);g_free(a->tooltip);g_free(a->stock_id);g_free(a->icon_name);g_free(a->accel_path);g_list_free(a->proxies);g_list_free(a->radio_group);g_free(a); }
static OkLAction *la_new(const char *name,const char *label,const char *tooltip,const char *stock_id,int kind){
    GtkWidget *w = kind==2?gtk_radio_button_new_with_label(NULL,label?label:""):(kind==1?gtk_toggle_button_new_with_label(label?label:""):gtk_button_new_with_label(label?label:""));
    OkLAction *a=g_new0(OkLAction,1); a->w=w;a->name=g_strdup(name?name:"");a->label=g_strdup(label?label:"");a->short_label=g_strdup(label?label:"");a->tooltip=g_strdup(tooltip?tooltip:"");a->stock_id=stock_id?g_strdup(stock_id):NULL;
    a->sensitive=1;a->visible=1;a->visible_h=1;a->visible_v=1;a->is_toggle=(kind==1||kind==2);a->is_radio=(kind==2);
    g_object_set_data_full((GObject*)w,"__ok_action",a,la_free); return a;
}
static void action_update_proxy(OkLAction *a,GtkWidget *p,int on){ if(!a||!p)return; if(on){ a->proxies=g_list_append(a->proxies,p); g_object_set_data((GObject*)p,"__ok_action_proxy",(gpointer)a->w); } else { a->proxies=g_list_remove(a->proxies,p); g_object_set_data((GObject*)p,"__ok_action_proxy",NULL); } }
static void action_emit(OkLAction *a,const char *sig){ if(!a)return; if(a->block_count==0)okgtk_emit_void((GObject*)a->w,sig); }
GtkType gtk_action_get_type(void){ return 0x1020; }
GtkWidget *gtk_action_new(const gchar *name,const gchar *label,const gchar *tooltip,const gchar *stock_id){ return la_new(name,label,tooltip,stock_id,0)->w; }
const gchar *gtk_action_get_name(GtkAction *a){ OkLAction *s=la_get(a); return s?s->name:NULL; }
const gchar *gtk_action_get_label(GtkAction *a){ OkLAction *s=la_get(a); return s?s->label:NULL; }
void gtk_action_set_label(GtkAction *a,const gchar *v){ OkLAction *s=la_get(a); if(s){g_free(s->label);s->label=g_strdup(v?v:"");} }
const gchar *gtk_action_get_short_label(GtkAction *a){ OkLAction *s=la_get(a); return s?s->short_label:NULL; }
void gtk_action_set_short_label(GtkAction *a,const gchar *v){ OkLAction *s=la_get(a); if(s){g_free(s->short_label);s->short_label=g_strdup(v?v:"");} }
const gchar *gtk_action_get_tooltip(GtkAction *a){ OkLAction *s=la_get(a); return s?s->tooltip:NULL; }
void gtk_action_set_tooltip(GtkAction *a,const gchar *v){ OkLAction *s=la_get(a); if(s){g_free(s->tooltip);s->tooltip=g_strdup(v?v:"");} }
const gchar *gtk_action_get_stock_id(GtkAction *a){ OkLAction *s=la_get(a); return s?s->stock_id:NULL; }
void gtk_action_set_stock_id(GtkAction *a,const gchar *v){ OkLAction *s=la_get(a); if(s){g_free(s->stock_id);s->stock_id=v?g_strdup(v):NULL;} }
const gchar *gtk_action_get_icon_name(GtkAction *a){ OkLAction *s=la_get(a); return s?s->icon_name:NULL; }
void gtk_action_set_icon_name(GtkAction *a,const gchar *v){ OkLAction *s=la_get(a); if(s){g_free(s->icon_name);s->icon_name=v?g_strdup(v):NULL;} }
gpointer gtk_action_get_gicon(GtkAction *a){ OkLAction *s=la_get(a); return s?s->gicon:NULL; }
void gtk_action_set_gicon(GtkAction *a,gpointer v){ OkLAction *s=la_get(a); if(s)s->gicon=v; }
gboolean gtk_action_get_sensitive(GtkAction *a){ OkLAction *s=la_get(a); return s?s->sensitive:0; }
gboolean gtk_action_is_sensitive(GtkAction *a){ return gtk_action_get_sensitive(a); }
void gtk_action_set_sensitive(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s){s->sensitive=v!=0; for(GList *l=s->proxies;l;l=l->next)gtk_widget_set_sensitive(l->data,v); okgtk_emit_notify((GObject*)s->w,"sensitive");} }
gboolean gtk_action_get_visible(GtkAction *a){ OkLAction *s=la_get(a); return s?s->visible:0; }
gboolean gtk_action_is_visible(GtkAction *a){ return gtk_action_get_visible(a); }
void gtk_action_set_visible(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s){s->visible=v!=0; for(GList *l=s->proxies;l;l=l->next)gtk_widget_set_visible(l->data,v); okgtk_emit_notify((GObject*)s->w,"visible");} }
gboolean gtk_action_get_visible_horizontal(GtkAction *a){ OkLAction *s=la_get(a); return s?s->visible_h:0; }
void gtk_action_set_visible_horizontal(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s)s->visible_h=v!=0; }
gboolean gtk_action_get_visible_vertical(GtkAction *a){ OkLAction *s=la_get(a); return s?s->visible_v:0; }
void gtk_action_set_visible_vertical(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s)s->visible_v=v!=0; }
gboolean gtk_action_get_is_important(GtkAction *a){ OkLAction *s=la_get(a); return s?s->important:0; }
void gtk_action_set_is_important(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s)s->important=v!=0; }
gboolean gtk_action_get_always_show_image(GtkAction *a){ OkLAction *s=la_get(a); return s?s->always_show_image:0; }
void gtk_action_set_always_show_image(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s)s->always_show_image=v!=0; }
void gtk_action_set_accel_group(GtkAction *a,GtkAccelGroup *g){ (void)a;(void)g; }
void gtk_action_set_accel_path(GtkAction *a,const gchar *p){ OkLAction *s=la_get(a); if(s){g_free(s->accel_path);s->accel_path=g_strdup(p?p:"");} }
const gchar *gtk_action_get_accel_path(GtkAction *a){ OkLAction *s=la_get(a); return s?s->accel_path:NULL; }
gpointer gtk_action_get_accel_closure(GtkAction *a){ OkLAction *s=la_get(a); return s?s->accel_closure:NULL; }
void gtk_action_connect_accelerator(GtkAction *a){ (void)a; }
void gtk_action_disconnect_accelerator(GtkAction *a){ (void)a; }
void gtk_action_block_activate(GtkAction *a){ OkLAction *s=la_get(a); if(s)s->block_count++; }
void gtk_action_unblock_activate(GtkAction *a){ OkLAction *s=la_get(a); if(s&&s->block_count>0)s->block_count--; }
void gtk_action_block_activate_from(GtkAction *a,GtkWidget *proxy){ (void)proxy; gtk_action_block_activate(a); }
void gtk_action_unblock_activate_from(GtkAction *a,GtkWidget *proxy){ (void)proxy; gtk_action_unblock_activate(a); }
void gtk_action_activate(GtkAction *a){ OkLAction *s=la_get(a); if(!s||!s->sensitive||s->block_count)return; if(s->callback)s->callback(a,s->data); action_emit(s,"activate"); }
void gtk_action_connect_proxy(GtkAction *a,GtkWidget *proxy){ OkLAction *s=la_get(a); if(s&&proxy)action_update_proxy(s,proxy,1); }
void gtk_action_disconnect_proxy(GtkAction *a,GtkWidget *proxy){ OkLAction *s=la_get(a); if(s&&proxy)action_update_proxy(s,proxy,0); }
GSList *gtk_action_get_proxies(GtkAction *a){ OkLAction *s=la_get(a); GSList *r=NULL; if(s)for(GList *l=s->proxies;l;l=l->next)r=g_slist_append(r,l->data); return r; }
GtkWidget *gtk_action_create_icon(GtkAction *a,GtkIconSize sz){ (void)sz; OkLAction *s=la_get(a); return s&&s->icon_name?gtk_image_new_from_icon_name(s->icon_name,GTK_ICON_SIZE_BUTTON):gtk_image_new_from_icon_name("image-missing",GTK_ICON_SIZE_BUTTON); }
GtkWidget *gtk_action_create_menu_item(GtkAction *a){ OkLAction *s=la_get(a); GtkWidget *w=gtk_menu_item_new_with_label(s?s->label:""); if(s){action_update_proxy(s,w,1); gtk_widget_set_sensitive(w,s->sensitive); gtk_widget_set_visible(w,s->visible);} return w; }
GtkWidget *gtk_action_create_tool_item(GtkAction *a){ OkLAction *s=la_get(a); GtkWidget *w=gtk_button_new_with_label(s?s->label:""); if(s){action_update_proxy(s,w,1); gtk_widget_set_sensitive(w,s->sensitive); gtk_widget_set_visible(w,s->visible);} return w; }
GtkWidget *gtk_action_create_menu(GtkAction *a){ OkLAction *s=la_get(a); GtkWidget *m=gtk_menu_new(); if(s){GSList *l=gtk_action_get_proxies(a); for(GSList *p=l;p;p=p->next)if(p->data!=m)gtk_menu_shell_append((GtkMenuShell*)m,p->data); g_slist_free(l);} return m; }

/* toggle / radio actions */
static OkLAction *toggle_like_new(const char *name,const char *label,const char *tooltip,const char *stock,int radio){ return la_new(name,label,tooltip,stock,radio?2:1); }
GtkType gtk_toggle_action_get_type(void){ return 0x1021; }
GtkWidget *gtk_toggle_action_new(const gchar *name,const gchar *label,const gchar *tooltip,const gchar *stock_id){ return toggle_like_new(name,label,tooltip,stock_id,0)->w; }
gboolean gtk_toggle_action_get_active(GtkAction *a){ OkLAction *s=la_get(a); return s?s->active:0; }
void gtk_toggle_action_set_active(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s&&s->active!=(v!=0)){s->active=v!=0; if(s->w) gtk_toggle_button_set_active((GtkToggleButton*)s->w,s->active); action_emit(s,"toggled");} }
gboolean gtk_toggle_action_get_draw_as_radio(GtkAction *a){ OkLAction *s=la_get(a); return s?s->draw_as_radio:0; }
void gtk_toggle_action_set_draw_as_radio(GtkAction *a,gboolean v){ OkLAction *s=la_get(a); if(s)s->draw_as_radio=v!=0; }
void gtk_toggle_action_toggled(GtkAction *a){ OkLAction *s=la_get(a); if(s){s->active=!s->active; action_emit(s,"toggled");} }
GtkType gtk_radio_action_get_type(void){ return 0x1022; }
GtkWidget *gtk_radio_action_new(const gchar *name,const gchar *label,const gchar *tooltip,const gchar *stock_id,gint value){ OkLAction *s=toggle_like_new(name,label,tooltip,stock_id,1); s->radio_value=value; s->radio_current=value; return s->w; }
gint gtk_radio_action_get_current_value(GtkAction *a){ OkLAction *s=la_get(a); return s?s->radio_current:0; }
void gtk_radio_action_set_current_value(GtkAction *a,gint v){ OkLAction *s=la_get(a); if(s){s->radio_current=v; if(s->radio_value==v)s->active=1;} }
GSList *gtk_radio_action_get_group(GtkAction *a){ OkLAction *s=la_get(a); GSList *r=NULL; if(s)for(GList *l=s->radio_group;l;l=l->next)r=g_slist_append(r,l->data); return r; }
void gtk_radio_action_set_group(GtkAction *a,GSList *group){ OkLAction *s=la_get(a); if(!s)return; g_list_free(s->radio_group); s->radio_group=NULL; for(GSList *p=group;p;p=p->next)s->radio_group=g_list_append(s->radio_group,p->data); }

/* action groups */
typedef struct OkLActionGroup { GtkWidget *w; char *name; GList *actions; gboolean sensitive,visible; char *domain; gpointer translate_func,translate_data,translate_destroy; } OkLActionGroup;
static OkLActionGroup *lag_get(GtkWidget *w){ return w?(OkLActionGroup*)g_object_get_data((GObject*)w,"__ok_action_group"):NULL; }
static void lag_free(gpointer p){ OkLActionGroup *g=p; if(!g)return; g_free(g->name);g_free(g->domain);g_list_free(g->actions);g_free(g); }
GtkType gtk_action_group_get_type(void){ return 0x1023; }
GtkWidget *gtk_action_group_new(const gchar *name){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLActionGroup *g=g_new0(OkLActionGroup,1); g->w=w;g->name=g_strdup(name?name:"");g->sensitive=1;g->visible=1; g_object_set_data_full((GObject*)w,"__ok_action_group",g,lag_free); return w; }
const gchar *gtk_action_group_get_name(GtkActionGroup *g){ OkLActionGroup *s=lag_get(g); return s?s->name:NULL; }
gboolean gtk_action_group_get_sensitive(GtkActionGroup *g){ OkLActionGroup *s=lag_get(g); return s?s->sensitive:0; }
void gtk_action_group_set_sensitive(GtkActionGroup *g,gboolean v){ OkLActionGroup *s=lag_get(g); if(s){s->sensitive=v!=0; for(GList *l=s->actions;l;l=l->next)gtk_action_set_sensitive(l->data,v);} }
gboolean gtk_action_group_get_visible(GtkActionGroup *g){ OkLActionGroup *s=lag_get(g); return s?s->visible:0; }
void gtk_action_group_set_visible(GtkActionGroup *g,gboolean v){ OkLActionGroup *s=lag_get(g); if(s){s->visible=v!=0; for(GList *l=s->actions;l;l=l->next)gtk_action_set_visible(l->data,v);} }
GtkAction *gtk_action_group_get_action(GtkActionGroup *g,const gchar *name){ OkLActionGroup *s=lag_get(g); if(!s||!name)return NULL; for(GList *l=s->actions;l;l=l->next){ OkLAction *a=la_get(l->data); if(a&&g_strcmp0(a->name,name)==0)return l->data; } return NULL; }
GList *gtk_action_group_list_actions(GtkActionGroup *g){ OkLActionGroup *s=lag_get(g); return s?g_list_copy(s->actions):NULL; }
void gtk_action_group_add_action(GtkActionGroup *g,GtkAction *a){ OkLActionGroup *s=lag_get(g); if(!s||!a)return; s->actions=g_list_append(s->actions,a); g_object_ref((GObject*)a); OkLAction *as=la_get(a); if(as){as->sensitive&=s->sensitive; as->visible&=s->visible;} }
void gtk_action_group_add_action_with_accel(GtkActionGroup *g,GtkAction *a,const gchar *accel){ (void)accel; gtk_action_group_add_action(g,a); }
void gtk_action_group_remove_action(GtkActionGroup *g,GtkAction *a){ OkLActionGroup *s=lag_get(g); if(!s||!a)return; g_object_unref((GObject*)a); s->actions=g_list_remove(s->actions,a); }
void gtk_action_group_add_actions_full(GtkActionGroup *g,const GtkActionEntry *entries,guint n,gpointer user_data,GDestroyNotify destroy);
void gtk_action_group_add_toggle_actions_full(GtkActionGroup *g,const GtkToggleActionEntry *entries,guint n,gpointer user_data,GDestroyNotify destroy);
void gtk_action_group_add_radio_actions_full(GtkActionGroup *g,const GtkRadioActionEntry *entries,guint n,gint value,GCallback on_change,gpointer user_data,GDestroyNotify destroy);
void gtk_action_group_add_actions(GtkActionGroup *g,const GtkActionEntry *entries,guint n, gpointer user_data){ gtk_action_group_add_actions_full(g,entries,n,user_data,NULL); }
void gtk_action_group_add_actions_full(GtkActionGroup *g,const GtkActionEntry *entries,guint n,gpointer user_data,GDestroyNotify destroy){ (void)destroy; for(guint i=0;i<n;i++){ GtkWidget *a=gtk_action_new(entries[i].name,entries[i].label,entries[i].tooltip,entries[i].stock_id); OkLAction *s=la_get(a); if(s){s->callback=entries[i].callback;s->data=entries[i].data?entries[i].data:user_data;} gtk_action_group_add_action(g,a); } }
void gtk_action_group_add_toggle_actions(GtkActionGroup *g,const GtkToggleActionEntry *entries,guint n,gpointer user_data){ gtk_action_group_add_toggle_actions_full(g,entries,n,user_data,NULL); }
void gtk_action_group_add_toggle_actions_full(GtkActionGroup *g,const GtkToggleActionEntry *entries,guint n,gpointer user_data,GDestroyNotify destroy){ (void)destroy; for(guint i=0;i<n;i++){ GtkWidget *a=gtk_toggle_action_new(entries[i].name,entries[i].label,entries[i].tooltip,entries[i].stock_id); OkLAction *s=la_get(a); if(s){s->callback=entries[i].callback;s->data=entries[i].data?entries[i].data:user_data;s->active=entries[i].is_active;} gtk_action_group_add_action(g,a); } }
void gtk_action_group_add_radio_actions(GtkActionGroup *g,const GtkRadioActionEntry *entries,guint n,gint value,GCallback on_change,gpointer user_data){ gtk_action_group_add_radio_actions_full(g,entries,n,value,on_change,user_data,NULL); }
void gtk_action_group_add_radio_actions_full(GtkActionGroup *g,const GtkRadioActionEntry *entries,guint n,gint value,GCallback on_change,gpointer user_data,GDestroyNotify destroy){ (void)on_change;(void)user_data;(void)destroy; GList *group=NULL; for(guint i=0;i<n;i++){ GtkWidget *a=gtk_radio_action_new(entries[i].name,entries[i].label,entries[i].tooltip,entries[i].stock_id,entries[i].value); OkLAction *s=la_get(a); if(s){s->active=(entries[i].value==value);} gtk_action_group_add_action(g,a); group=g_list_append(group,a); } }
void gtk_action_group_set_translate_func(GtkActionGroup *g,gpointer func,gpointer data,GtkDestroyNotify notify){ OkLActionGroup *s=lag_get(g); if(s){s->translate_func=func;s->translate_data=data;s->translate_destroy=notify;} }
void gtk_action_group_set_translation_domain(GtkActionGroup *g,const gchar *domain){ OkLActionGroup *s=lag_get(g); if(s){g_free(s->domain);s->domain=g_strdup(domain);} }
const gchar *gtk_action_group_translate_string(GtkActionGroup *g,const gchar *str){ (void)g; return str; }

/* UI manager */
typedef struct OkLUI { GtkWidget *w; GList *groups; GList *widgets; char *ui; guint merge_id; gboolean tearoffs; } OkLUI;
static OkLUI *lui_get(GtkWidget *w){ return w?(OkLUI*)g_object_get_data((GObject*)w,"__ok_ui_manager"):NULL; }
static void lui_free(gpointer p){ OkLUI *u=p; if(!u)return; g_free(u->ui); g_list_free(u->groups); g_list_free(u->widgets); g_free(u); }
GtkType gtk_ui_manager_get_type(void){ return 0x1024; }
GtkWidget *gtk_ui_manager_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLUI *u=g_new0(OkLUI,1); u->w=w; u->merge_id=1; g_object_set_data_full((GObject*)w,"__ok_ui_manager",u,lui_free); return w; }
void gtk_ui_manager_set_add_tearoffs(GtkWidget *u,gboolean v){ OkLUI *s=lui_get(u); if(s)s->tearoffs=v!=0; }
gboolean gtk_ui_manager_get_add_tearoffs(GtkWidget *u){ OkLUI *s=lui_get(u); return s?s->tearoffs:0; }
GtkActionGroup *gtk_ui_manager_get_action(GtkWidget *u,const gchar *path){ OkLUI *s=lui_get(u); if(!s||!path)return NULL; for(GList *l=s->groups;l;l=l->next){ GtkAction *a=gtk_action_group_get_action(l->data,path); if(a)return a; } return NULL; }
void gtk_ui_manager_insert_action_group(GtkWidget *u,GtkActionGroup *g,gint pos){ OkLUI *s=lui_get(u); if(!s||!g)return; s->groups=g_list_insert(s->groups,g,pos<0?g_list_length(s->groups):pos); g_object_ref((GObject*)g); }
void gtk_ui_manager_remove_action_group(GtkWidget *u,GtkActionGroup *g){ OkLUI *s=lui_get(u); if(!s)return; s->groups=g_list_remove(s->groups,g); g_object_unref((GObject*)g); }
GList *gtk_ui_manager_get_action_groups(GtkWidget *u){ OkLUI *s=lui_get(u); return s?g_list_copy(s->groups):NULL; }
gpointer gtk_ui_manager_get_accel_group(GtkWidget *u){ (void)u; return NULL; }
gpointer gtk_ui_manager_get_widget(GtkWidget *u,const gchar *path){ OkLUI *s=lui_get(u); if(!s||!path)return NULL; for(GList *l=s->widgets;l;l=l->next){ const char *p=g_object_get_data((GObject*)l->data,"__ok_ui_path"); if(p&&strcmp(p,path)==0)return l->data; } GtkWidget *w=gtk_menu_item_new_with_label(strrchr(path,'/')?strrchr(path,'/')+1:path); g_object_set_data((GObject*)w,"__ok_ui_path",(gpointer)path); s->widgets=g_list_append(s->widgets,w); return w; }
gpointer gtk_ui_manager_get_object(GtkWidget *u,const gchar *path){ return gtk_ui_manager_get_widget(u,path); }
GList *gtk_ui_manager_get_toplevels(GtkWidget *u,GtkUIManagerItemType types){ (void)u;(void)types; return NULL; }
guint gtk_ui_manager_new_merge_id(GtkWidget *u){ OkLUI *s=lui_get(u); return s?++s->merge_id:0; }
guint gtk_ui_manager_add_ui_from_string(GtkWidget *u,const gchar *buffer,gssize length,GError **error){ (void)error; OkLUI *s=lui_get(u); if(!s)return 0; g_free(s->ui); s->ui=g_strndup(buffer,length<0?(gssize)strlen(buffer):length); return ++s->merge_id; }
guint gtk_ui_manager_add_ui_from_file(GtkWidget *u,const gchar *filename,GError **error){ (void)error; OkLUI *s=lui_get(u); if(!s)return 0; gchar *buf=NULL; g_file_get_contents(filename,&buf,NULL,NULL); g_free(s->ui); s->ui=buf?buf:g_strdup(""); return ++s->merge_id; }
void gtk_ui_manager_add_ui(GtkWidget *u,guint id,const gchar *path,const gchar *name,const gchar *action,guint type,gboolean top){ (void)u;(void)id;(void)path;(void)name;(void)action;(void)type;(void)top; }
void gtk_ui_manager_remove_ui(GtkWidget *u,guint id){ (void)u;(void)id; }
const gchar *gtk_ui_manager_get_ui(GtkWidget *u){ OkLUI *s=lui_get(u); return s&&s->ui?s->ui:""; }
void gtk_ui_manager_ensure_update(GtkWidget *u){ (void)u; }

/* stock registry */
typedef struct OkLStockReg { GList *items; gpointer translate_func,translate_data; GtkDestroyNotify translate_notify; } OkLStockReg;
static OkLStockReg g_stock={0};
static gboolean stock_lookup_internal(const char *id,GtkStockItem *out){ for(GList *l=g_stock.items;l;l=l->next){ GtkStockItem *it=l->data; if(g_strcmp0(it->stock_id,id)==0){ if(out)*out=*it; return TRUE; } } return FALSE; }
gboolean gtk_stock_lookup(const gchar *id,GtkStockItem *out){ if(!stock_lookup_internal(id,out)){ if(out){ out->stock_id=(gchar*)id; out->label=(gchar*)id; out->modifier=0; out->keyval=0; out->translation_domain=NULL; } return FALSE; } return TRUE; }
void gtk_stock_add(const GtkStockItem *items,guint n){ for(guint i=0;i<n;i++){ GtkStockItem *c=g_new0(GtkStockItem,1); *c=items[i]; c->stock_id=g_strdup(items[i].stock_id?items[i].stock_id:""); c->label=g_strdup(items[i].label?items[i].label:""); g_stock.items=g_list_append(g_stock.items,c); } }
void gtk_stock_add_static(const GtkStockItem *items,guint n){ gtk_stock_add(items,n); }
gint gtk_stock_item_copy(const GtkStockItem *src,GtkStockItem *dest){ if(!src||!dest)return 0; *dest=*src; dest->stock_id=src->stock_id?g_strdup(src->stock_id):NULL; dest->label=src->label?g_strdup(src->label):NULL; dest->translation_domain=src->translation_domain?g_strdup(src->translation_domain):NULL; return 1; }
void gtk_stock_item_free(GtkStockItem *it){ if(!it)return; g_free(it->stock_id);g_free(it->label);g_free(it->translation_domain); g_free(it); }
GList *gtk_stock_list_ids(void){ GList *r=NULL; for(GList *l=g_stock.items;l;l=l->next){ GtkStockItem *it=l->data; r=g_list_append(r,g_strdup(it->stock_id)); } return r; }
void gtk_stock_set_translate_func(const gchar *domain,gpointer func,gpointer data,GtkDestroyNotify notify){ (void)domain; g_stock.translate_func=func;g_stock.translate_data=data;g_stock.translate_notify=notify; }

/* status icon */
typedef struct OkLStatusIcon { GtkWidget *w; char *title,*tooltip_text,*tooltip_markup,*icon_name,*stock,*file; gpointer gicon,pixbuf,screen; gboolean visible,blinking,has_tooltip; int size,storage_type; } OkLStatusIcon;
static OkLStatusIcon *lsi_get(GtkWidget *w){ return w?(OkLStatusIcon*)g_object_get_data((GObject*)w,"__ok_status_icon"):NULL; }
static void lsi_free(gpointer p){ OkLStatusIcon *s=p; if(!s)return; g_free(s->title);g_free(s->tooltip_text);g_free(s->tooltip_markup);g_free(s->icon_name);g_free(s->stock);g_free(s->file);g_free(s); }
GtkType gtk_status_icon_get_type(void){ return 0x1025; }
GtkWidget *gtk_status_icon_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,0); OkLStatusIcon *s=g_new0(OkLStatusIcon,1); s->w=w;s->visible=1;s->size=24; g_object_set_data_full((GObject*)w,"__ok_status_icon",s,lsi_free); return w; }
static void si_set_str(char **dst,const char *v){ g_free(*dst); *dst=v?g_strdup(v):NULL; }
GtkWidget *gtk_status_icon_new_from_pixbuf(gpointer pixbuf){ GtkWidget *w=gtk_status_icon_new(); lsi_get(w)->pixbuf=pixbuf; return w; }
GtkWidget *gtk_status_icon_new_from_file(const gchar *filename){ GtkWidget *w=gtk_status_icon_new(); si_set_str(&lsi_get(w)->file,filename); return w; }
GtkWidget *gtk_status_icon_new_from_stock(const gchar *stock){ GtkWidget *w=gtk_status_icon_new(); si_set_str(&lsi_get(w)->stock,stock); return w; }
GtkWidget *gtk_status_icon_new_from_icon_name(const gchar *name){ GtkWidget *w=gtk_status_icon_new(); si_set_str(&lsi_get(w)->icon_name,name); return w; }
GtkWidget *gtk_status_icon_new_from_gicon(gpointer icon){ GtkWidget *w=gtk_status_icon_new(); lsi_get(w)->gicon=icon; return w; }
void gtk_status_icon_set_from_pixbuf(GtkWidget *i,gpointer pixbuf){ OkLStatusIcon *s=lsi_get(i); if(s){s->pixbuf=pixbuf;s->storage_type=1;} }
void gtk_status_icon_set_from_file(GtkWidget *i,const gchar *f){ OkLStatusIcon *s=lsi_get(i); if(s){si_set_str(&s->file,f);s->storage_type=2;} }
void gtk_status_icon_set_from_stock(GtkWidget *i,const gchar *v){ OkLStatusIcon *s=lsi_get(i); if(s){si_set_str(&s->stock,v);s->storage_type=3;} }
void gtk_status_icon_set_from_icon_name(GtkWidget *i,const gchar *v){ OkLStatusIcon *s=lsi_get(i); if(s){si_set_str(&s->icon_name,v);s->storage_type=4;} }
void gtk_status_icon_set_from_gicon(GtkWidget *i,gpointer v){ OkLStatusIcon *s=lsi_get(i); if(s){s->gicon=v;s->storage_type=5;} }
int gtk_status_icon_get_storage_type(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->storage_type:0; }
gpointer gtk_status_icon_get_pixbuf(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->pixbuf:NULL; }
const gchar *gtk_status_icon_get_stock(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->stock:NULL; }
const gchar *gtk_status_icon_get_icon_name(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->icon_name:NULL; }
gpointer gtk_status_icon_get_gicon(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->gicon:NULL; }
int gtk_status_icon_get_size(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->size:0; }
void gtk_status_icon_set_visible(GtkWidget *i,gboolean v){ OkLStatusIcon *s=lsi_get(i); if(s)s->visible=v!=0; }
gboolean gtk_status_icon_get_visible(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->visible:0; }
void gtk_status_icon_set_blinking(GtkWidget *i,gboolean v){ OkLStatusIcon *s=lsi_get(i); if(s)s->blinking=v!=0; }
gboolean gtk_status_icon_get_blinking(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->blinking:0; }
void gtk_status_icon_set_has_tooltip(GtkWidget *i,gboolean v){ OkLStatusIcon *s=lsi_get(i); if(s)s->has_tooltip=v!=0; }
gboolean gtk_status_icon_get_has_tooltip(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->has_tooltip:0; }
void gtk_status_icon_set_tooltip_text(GtkWidget *i,const gchar *v){ OkLStatusIcon *s=lsi_get(i); if(s)si_set_str(&s->tooltip_text,v); }
const gchar *gtk_status_icon_get_tooltip_text(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->tooltip_text:NULL; }
void gtk_status_icon_set_tooltip_markup(GtkWidget *i,const gchar *v){ OkLStatusIcon *s=lsi_get(i); if(s)si_set_str(&s->tooltip_markup,v); }
const gchar *gtk_status_icon_get_tooltip_markup(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->tooltip_markup:NULL; }
void gtk_status_icon_set_title(GtkWidget *i,const gchar *v){ OkLStatusIcon *s=lsi_get(i); if(s)si_set_str(&s->title,v); }
const gchar *gtk_status_icon_get_title(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->title:NULL; }
void gtk_status_icon_set_name(GtkWidget *i,const gchar *v){ gtk_status_icon_set_title(i,v); }
void gtk_status_icon_set_screen(GtkWidget *i,gpointer s){ OkLStatusIcon *x=lsi_get(i); if(x)x->screen=s; }
gpointer gtk_status_icon_get_screen(GtkWidget *i){ OkLStatusIcon *s=lsi_get(i); return s?s->screen:NULL; }
gpointer gtk_status_icon_get_geometry(GtkWidget *i,gpointer screen,GdkRectangle *area,gpointer orientation){ (void)i;(void)screen; if(area){area->x=0;area->y=0;area->width=0;area->height=0;} if(orientation)*(int*)orientation=0; return NULL; }
guint32 gtk_status_icon_get_x11_window_id(GtkWidget *i){ (void)i; return 0; }
gboolean gtk_status_icon_is_embedded(GtkWidget *i){ (void)i; return FALSE; }
void gtk_status_icon_position_menu(GtkMenu *menu,gint *x,gint *y,gboolean *push_in,GtkWidget *i){ (void)menu;(void)i; if(x)*x=0; if(y)*y=0; if(push_in)*push_in=FALSE; }
void gtk_status_icon_set_tooltip(GtkWidget *i,const gchar *v){ (void)i;(void)v; }
