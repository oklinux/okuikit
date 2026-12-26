/* Hand-written GTK1/GTK2 legacy widget bridges with real side-state behavior. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"
extern void gtk_signal_emit_by_name(GtkObject *object, const gchar *name, ...);

typedef struct OkLListItem { GtkWidget *w; char *label; int selected; GtkWidget *list; gpointer data; GtkDestroyNotify dnotify; } OkLListItem;
typedef struct OkLList { GtkWidget *w; GList *items; GtkSelectionMode mode; GtkWidget *focus; int add_mode; } OkLList;
static GList *g_llists;
static OkLList *ll_get(GtkWidget *w) { for (GList *l=g_llists;l;l=l->next) if (((OkLList*)l->data)->w==w) return l->data; return NULL; }
static OkLList *ll_ensure(GtkWidget *w) { OkLList *s=ll_get(w); if(!s){ s=g_new0(OkLList,1); s->w=w; s->mode=GTK_SELECTION_SINGLE; g_llists=g_list_append(g_llists,s);} return s; }
static void list_emit(GtkWidget *w,const char *sig,GtkWidget *child){ if(!w)return; GtkObject *o=(GtkObject*)w; gtk_signal_emit_by_name(o,sig,child); okgtk_emit_void((GObject*)w,sig); }
static OkLListItem *li_get(GtkWidget *w){ return w?(OkLListItem*)g_object_get_data((GObject*)w,"__ok_list_item"):NULL; }
static void li_free(gpointer p){ OkLListItem *it=p; if(!it)return; if(it->dnotify&&it->data)it->dnotify(it->data); g_free(it->label); g_free(it); }

GtkType gtk_list_item_get_type(void){ return 0x1010; }
GtkWidget *gtk_list_item_new(void){ GtkWidget *w=gtk_label_new(""); OkLListItem *it=g_new0(OkLListItem,1); it->w=w; it->label=g_strdup(""); g_object_set_data_full((GObject*)w,"__ok_list_item",it,li_free); return w; }
GtkWidget *gtk_list_item_new_with_label(const gchar *label){ GtkWidget *w=gtk_label_new(label?label:""); OkLListItem *it=g_new0(OkLListItem,1); it->w=w; it->label=g_strdup(label?label:""); g_object_set_data_full((GObject*)w,"__ok_list_item",it,li_free); return w; }
void gtk_list_item_select(GtkListItem *item){ OkLListItem *it=li_get((GtkWidget*)item); if(!it)return; OkLList *s=it->list?ll_get(it->list):NULL; if(s){ if(s->mode==GTK_SELECTION_SINGLE||s->mode==GTK_SELECTION_BROWSE){ for(GList *l=s->items;l;l=l->next){ OkLListItem *o=li_get(l->data); if(o&&o!=it)o->selected=0; } } } it->selected=1; if(it->list)list_emit(it->list,"select_child",(GtkWidget*)item); }
void gtk_list_item_deselect(GtkListItem *item){ OkLListItem *it=li_get((GtkWidget*)item); if(!it)return; it->selected=0; if(it->list)list_emit(it->list,"unselect_child",(GtkWidget*)item); }

GtkType gtk_list_get_type(void){ return 0x1011; }
GtkWidget *gtk_list_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); ll_ensure(w); return w; }
static void list_set_parent(OkLList *s,GtkWidget *item){ OkLListItem *it=li_get(item); if(it){ it->list=s->w; } }
void gtk_list_insert_items(GtkList *list, GList *items, gint position){ GtkWidget *w=(GtkWidget*)list; OkLList *s=ll_ensure(w); gint pos=position; for(GList *l=items;l;l=l->next){ GtkWidget *it=(GtkWidget*)l->data; if(!it)continue; list_set_parent(s,it); s->items=g_list_insert(s->items,it,pos<0?g_list_length(s->items):pos); gtk_box_pack_start((GtkBox*)w,it,FALSE,FALSE,0); gtk_widget_show(it); if(pos<0)pos=-1; else pos++; } if(position>=0){ int i=0; for(GList *l=s->items;l;l=l->next,i++) gtk_box_reorder_child((GtkBox*)w,(GtkWidget*)l->data,i); } }
void gtk_list_append_items(GtkList *list, GList *items){ gtk_list_insert_items(list,items,-1); }
void gtk_list_prepend_items(GtkList *list, GList *items){ gtk_list_insert_items(list,items,0); }
void gtk_list_remove_items_no_unref(GtkList *list, GList *items){ GtkWidget *w=(GtkWidget*)list; OkLList *s=ll_get(w); if(!s)return; for(GList *l=items;l;l=l->next){ GtkWidget *it=(GtkWidget*)l->data; s->items=g_list_remove(s->items,it); if(it){ OkLListItem *oi=li_get(it); if(oi)oi->list=NULL; gtk_container_remove((GtkContainer*)w,it); } } }
void gtk_list_remove_items(GtkList *list, GList *items){ GtkWidget *w=(GtkWidget*)list; OkLList *s=ll_get(w); if(!s)return; for(GList *l=items;l;l=l->next){ GtkWidget *it=(GtkWidget*)l->data; s->items=g_list_remove(s->items,it); if(it){ OkLListItem *oi=li_get(it); if(oi)oi->list=NULL; gtk_widget_destroy(it); } } }
void gtk_list_clear_items(GtkList *list, gint start, gint end){ GtkWidget *w=(GtkWidget*)list; OkLList *s=ll_get(w); if(!s)return; gint n=g_list_length(s->items); if(start<0)start=0; if(end<0||end>=n)end=n-1; if(start>end)return; for(gint i=end;i>=start;i--){ GtkWidget *it=g_list_nth_data(s->items,i); s->items=g_list_remove(s->items,it); if(it){ gtk_widget_destroy(it); } } }
gint gtk_list_child_position(GtkList *list, GtkWidget *child){ OkLList *s=ll_get((GtkWidget*)list); return s?g_list_index(s->items,child):-1; }
void gtk_list_clear_selection(GtkList *list, gint start, gint end){ OkLList *s=ll_get((GtkWidget*)list); if(!s)return; gint n=g_list_length(s->items); if(start<0)start=0; if(end<0||end>=n)end=n-1; for(gint i=start;i<=end&&i<n;i++){ GtkWidget *it=g_list_nth_data(s->items,i); OkLListItem *oi=li_get(it); if(oi&&oi->selected){ oi->selected=0; list_emit(s->w,"unselect_child",it); } } }
void gtk_list_select_item(GtkList *list, gint row){ OkLList *s=ll_get((GtkWidget*)list); GtkWidget *it=s?g_list_nth_data(s->items,row):NULL; if(it)gtk_list_item_select((GtkListItem*)it); }
void gtk_list_unselect_item(GtkList *list, gint row){ OkLList *s=ll_get((GtkWidget*)list); GtkWidget *it=s?g_list_nth_data(s->items,row):NULL; if(it)gtk_list_item_deselect((GtkListItem*)it); }
void gtk_list_select_child(GtkList *list, GtkWidget *child){ if(child)gtk_list_item_select((GtkListItem*)child); }
void gtk_list_unselect_child(GtkList *list, GtkWidget *child){ if(child)gtk_list_item_deselect((GtkListItem*)child); }
void gtk_list_select_all(GtkList *list){ OkLList *s=ll_get((GtkWidget*)list); if(!s)return; for(GList *l=s->items;l;l=l->next){ OkLListItem *oi=li_get(l->data); if(oi)oi->selected=1; } list_emit(s->w,"selection_changed",NULL); }
void gtk_list_unselect_all(GtkList *list){ OkLList *s=ll_get((GtkWidget*)list); if(!s)return; for(GList *l=s->items;l;l=l->next){ OkLListItem *oi=li_get(l->data); if(oi)oi->selected=0; } list_emit(s->w,"selection_changed",NULL); }
void gtk_list_set_selection_mode(GtkList *list, GtkSelectionMode mode){ OkLList *s=ll_ensure((GtkWidget*)list); s->mode=mode; if(mode==GTK_SELECTION_NONE||mode==GTK_SELECTION_SINGLE||mode==GTK_SELECTION_BROWSE)gtk_list_unselect_all(list); }
void gtk_list_scroll_horizontal(GtkList *list, gint pos){ OkLList *s=ll_get((GtkWidget*)list); if(s)(void)pos; }
void gtk_list_scroll_vertical(GtkList *list, gint pos){ OkLList *s=ll_get((GtkWidget*)list); if(s)(void)pos; }
void gtk_list_start_selection(GtkList *list){ OkLList *s=ll_get((GtkWidget*)list); if(s)s->focus=NULL; }
void gtk_list_end_selection(GtkList *list){ (void)list; }
void gtk_list_extend_selection(GtkList *list, gint row, gint state){ OkLList *s=ll_get((GtkWidget*)list); if(!s)return; GtkWidget *it=g_list_nth_data(s->items,row); if(!it)return; if(state>0 && s->mode==GTK_SELECTION_EXTENDED){ for(gint i=0;i<row;i++)gtk_list_item_select((GtkListItem*)g_list_nth_data(s->items,i)); } else if(state>0) gtk_list_item_select((GtkListItem*)it); else if(state<0) gtk_list_item_deselect((GtkListItem*)it); }
void gtk_list_end_drag_selection(GtkList *list){ (void)list; }
void gtk_list_toggle_row(GtkList *list, gint row){ OkLList *s=ll_get((GtkWidget*)list); GtkWidget *it=s?g_list_nth_data(s->items,row):NULL; OkLListItem *oi=it?li_get(it):NULL; if(oi){ if(oi->selected)gtk_list_item_deselect((GtkListItem*)it); else gtk_list_item_select((GtkListItem*)it); } }
void gtk_list_toggle_focus_row(GtkList *list){ OkLList *s=ll_get((GtkWidget*)list); if(s&&s->focus){ OkLListItem *oi=li_get(s->focus); if(oi){ if(oi->selected)oi->selected=0; else oi->selected=1; } } }
void gtk_list_toggle_add_mode(GtkList *list){ OkLList *s=ll_ensure((GtkWidget*)list); s->add_mode=!s->add_mode; }
void gtk_list_undo_selection(GtkList *list){ (void)list; }

/* ---------------- GtkTree / GtkTreeItem ---------------- */
typedef struct OkLTreeItem { GtkWidget *w; GtkWidget *header; GtkWidget *subtree; GtkWidget *owner; int selected, expanded; char *label; gpointer data; GtkDestroyNotify dnotify; } OkLTreeItem;
typedef struct OkLTree { GtkWidget *w; GList *items; GtkSelectionMode mode; int view_lines, view_mode; GtkWidget *focus; } OkLTree;
static GList *g_ltrees;
static OkLTree *lt_get(GtkWidget *w){ for(GList *l=g_ltrees;l;l=l->next) if(((OkLTree*)l->data)->w==w)return l->data; return NULL; }
static OkLTree *lt_ensure(GtkWidget *w){ OkLTree *s=lt_get(w); if(!s){ s=g_new0(OkLTree,1); s->w=w; s->mode=GTK_SELECTION_SINGLE; g_ltrees=g_list_append(g_ltrees,s);} return s; }
static OkLTreeItem *ti_get(GtkWidget *w){ return w?(OkLTreeItem*)g_object_get_data((GObject*)w,"__ok_tree_item"):NULL; }
static void ti_free_side(gpointer p){ OkLTreeItem *it=p; if(!it)return; g_free(it->label); g_free(it); }
GtkType gtk_tree_item_get_type(void){ return 0x1012; }
static GtkWidget *tree_item_make(const char *label){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); GtkWidget *h=gtk_label_new(label?label:""); gtk_box_pack_start((GtkBox*)w,h,FALSE,FALSE,0); OkLTreeItem *it=g_new0(OkLTreeItem,1); it->w=w; it->header=h; it->label=g_strdup(label?label:""); it->expanded=1; g_object_set_data_full((GObject*)w,"__ok_tree_item",it,ti_free_side); return w; }
GtkWidget *gtk_tree_item_new(void){ return tree_item_make(""); }
GtkWidget *gtk_tree_item_new_with_label(const gchar *label){ return tree_item_make(label); }
static void tree_item_select(GtkTreeItem *item){ OkLTreeItem *it=ti_get((GtkWidget*)item); if(!it)return; it->selected=1; if(it->owner){ OkLTree *s=lt_get(it->owner); if(s&&(s->mode==GTK_SELECTION_SINGLE||s->mode==GTK_SELECTION_BROWSE)){ for(GList *l=s->items;l;l=l->next){ OkLTreeItem *o=ti_get(l->data); if(o&&o!=it)o->selected=0; } } list_emit(it->owner,"select_child",(GtkWidget*)item); } }
static void tree_item_deselect(GtkTreeItem *item){ OkLTreeItem *it=ti_get((GtkWidget*)item); if(!it)return; it->selected=0; if(it->owner)list_emit(it->owner,"unselect_child",(GtkWidget*)item); }
void gtk_tree_item_select(GtkTreeItem *item){ tree_item_select(item); }
void gtk_tree_item_deselect(GtkTreeItem *item){ tree_item_deselect(item); }
void gtk_tree_item_expand(GtkTreeItem *item){ OkLTreeItem *it=ti_get((GtkWidget*)item); if(!it)return; it->expanded=1; if(it->subtree)gtk_widget_show(it->subtree); }
void gtk_tree_item_collapse(GtkTreeItem *item){ OkLTreeItem *it=ti_get((GtkWidget*)item); if(!it)return; it->expanded=0; if(it->subtree)gtk_widget_hide(it->subtree); }
void gtk_tree_item_set_subtree(GtkTreeItem *item, GtkWidget *subtree){ OkLTreeItem *it=ti_get((GtkWidget*)item); if(!it)return; if(it->subtree&&it->subtree!=subtree)gtk_container_remove((GtkContainer*)item,it->subtree); it->subtree=subtree; if(subtree){ gtk_box_pack_start((GtkBox*)item,subtree,FALSE,FALSE,0); if(it->expanded)gtk_widget_show(subtree); else gtk_widget_hide(subtree); } }
void gtk_tree_item_remove_subtree(GtkTreeItem *item){ OkLTreeItem *it=ti_get((GtkWidget*)item); if(it&&it->subtree){ gtk_container_remove((GtkContainer*)item,it->subtree); it->subtree=NULL; } }
GtkType gtk_tree_get_type(void){ return 0x1013; }
GtkWidget *gtk_tree_new(void){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); lt_ensure(w); return w; }
static void tree_attach(OkLTree *s, GtkWidget *item){ OkLTreeItem *it=ti_get(item); if(it)it->owner=s->w; }
void gtk_tree_insert(GtkTree *tree, GtkWidget *child, gint position){ GtkWidget *w=(GtkWidget*)tree; OkLTree *s=lt_ensure(w); if(!child)return; tree_attach(s,child); s->items=g_list_insert(s->items,child,position<0?g_list_length(s->items):position); gtk_box_pack_start((GtkBox*)w,child,FALSE,FALSE,0); gtk_widget_show(child); }
void gtk_tree_append(GtkTree *tree, GtkWidget *child){ gtk_tree_insert(tree,child,-1); }
void gtk_tree_prepend(GtkTree *tree, GtkWidget *child){ gtk_tree_insert(tree,child,0); }
void gtk_tree_remove_item(GtkTree *tree, GtkWidget *child){ OkLTree *s=lt_get((GtkWidget*)tree); if(!s||!child)return; s->items=g_list_remove(s->items,child); OkLTreeItem *it=ti_get(child); if(it)it->owner=NULL; gtk_container_remove((GtkContainer*)tree,child); }
void gtk_tree_remove_items(GtkTree *tree, GList *children){ for(GList *l=children;l;l=l->next)gtk_tree_remove_item(tree,(GtkWidget*)l->data); }
void gtk_tree_clear_items(GtkTree *tree, gint start, gint end){ OkLTree *s=lt_get((GtkWidget*)tree); if(!s)return; int n=g_list_length(s->items); if(start<0)start=0; if(end<0||end>=n)end=n-1; for(int i=end;i>=start;i--){ GtkWidget *c=g_list_nth_data(s->items,i); gtk_tree_remove_item(tree,c); } }
gint gtk_tree_child_position(GtkTree *tree, GtkWidget *child){ OkLTree *s=lt_get((GtkWidget*)tree); return s?g_list_index(s->items,child):-1; }
void gtk_tree_set_selection_mode(GtkTree *tree, GtkSelectionMode mode){ OkLTree *s=lt_ensure((GtkWidget*)tree); s->mode=mode; if(mode==GTK_SELECTION_NONE){ for(GList *l=s->items;l;l=l->next)tree_item_deselect((GtkTreeItem*)l->data); } }
void gtk_tree_set_view_mode(GtkTree *tree, GtkTreeViewMode mode){ OkLTree *s=lt_ensure((GtkWidget*)tree); s->view_mode=mode; }
void gtk_tree_set_view_lines(GtkTree *tree, gboolean flag){ OkLTree *s=lt_ensure((GtkWidget*)tree); s->view_lines=flag?1:0; }
void gtk_tree_select_child(GtkTree *tree, GtkWidget *child){ tree_item_select((GtkTreeItem*)child); }
void gtk_tree_unselect_child(GtkTree *tree, GtkWidget *child){ tree_item_deselect((GtkTreeItem*)child); }
void gtk_tree_select_item(GtkTree *tree, gint item){ OkLTree *s=lt_get((GtkWidget*)tree); GtkWidget *c=s?g_list_nth_data(s->items,item):NULL; if(c)tree_item_select((GtkTreeItem*)c); }
void gtk_tree_unselect_item(GtkTree *tree, gint item){ OkLTree *s=lt_get((GtkWidget*)tree); GtkWidget *c=s?g_list_nth_data(s->items,item):NULL; if(c)tree_item_deselect((GtkTreeItem*)c); }

/* ---------------- GtkStatusbar, GtkWindow, GtkNotebook, GtkImage, GtkButtonBox ---------------- */
void gtk_statusbar_set_has_resize_grip(GtkStatusbar *sb, gboolean setting){ if(sb)g_object_set_data((GObject*)sb,"__legacy_resize_grip",(gpointer)(intptr_t)(setting?1:0)); }
gboolean gtk_statusbar_get_has_resize_grip(GtkStatusbar *sb){ return sb?g_object_get_data((GObject*)sb,"__legacy_resize_grip")!=NULL:0; }
void gtk_window_set_has_frame(GtkWindow *w, gboolean setting){ if(w)g_object_set_data((GObject*)w,"__legacy_has_frame",(gpointer)(intptr_t)(setting?1:0)); }
gboolean gtk_window_get_has_frame(GtkWindow *w){ return w?g_object_get_data((GObject*)w,"__legacy_has_frame")!=NULL:0; }
void gtk_window_set_frame_dimensions(GtkWindow *w, gint left, gint top, gint right, gint bottom){ if(!w)return; gint *d=g_new(gint,4); d[0]=left; d[1]=top; d[2]=right; d[3]=bottom; g_object_set_data_full((GObject*)w,"__legacy_frame_dims",d,g_free); }
void gtk_window_get_frame_dimensions(GtkWindow *w, gint *left, gint *top, gint *right, gint *bottom){ gint *d=w?g_object_get_data((GObject*)w,"__legacy_frame_dims"):NULL; if(left)*left=d?d[0]:0; if(top)*top=d?d[1]:0; if(right)*right=d?d[2]:0; if(bottom)*bottom=d?d[3]:0; }
void gtk_window_reposition(GtkWindow *w, gint left, gint top){ if(w)gtk_window_move(w,left,top); }
void gtk_window_set_policy(GtkWindow *w, gint allow_shrink, gint allow_grow, gint auto_shrink){ if(!w)return; gint *p=g_new(gint,3); p[0]=allow_shrink; p[1]=allow_grow; p[2]=auto_shrink; g_object_set_data_full((GObject*)w,"__legacy_policy",p,g_free); }
void gtk_window_add_embedded_xid(GtkWindow *w, guint xid){ (void)w; (void)xid; }
void gtk_window_remove_embedded_xid(GtkWindow *w, guint xid){ (void)w; (void)xid; }

typedef struct OkLNotebookGroup { GtkWidget *w; guint id; gchar *name; int homogeneous; } OkLNotebookGroup;
static GList *g_nb_groups;
static OkLNotebookGroup *nbg_get(GtkWidget *w){ for(GList *l=g_nb_groups;l;l=l->next)if(((OkLNotebookGroup*)l->data)->w==w)return l->data; return NULL; }
static OkLNotebookGroup *nbg_ensure(GtkWidget *w){ OkLNotebookGroup *g=nbg_get(w); if(!g){g=g_new0(OkLNotebookGroup,1);g->w=w;g_nb_groups=g_list_append(g_nb_groups,g);}return g; }
void gtk_notebook_set_group(GtkNotebook *nb, gpointer group){ OkLNotebookGroup *s=nbg_ensure((GtkWidget*)nb); if(s->name)g_free(s->name); s->name=group?g_strdup((const char*)group):NULL; }
gpointer gtk_notebook_get_group(GtkNotebook *nb){ OkLNotebookGroup *s=nbg_get((GtkWidget*)nb); return s&&s->name?g_strdup(s->name):NULL; }
void gtk_notebook_set_group_id(GtkNotebook *nb, gint group_id){ nbg_ensure((GtkWidget*)nb)->id=(guint)group_id; }
gint gtk_notebook_get_group_id(GtkNotebook *nb){ OkLNotebookGroup *s=nbg_get((GtkWidget*)nb); return s?(gint)s->id:0; }
void gtk_notebook_set_homogeneous_tabs(GtkNotebook *nb, gboolean homogeneous){ nbg_ensure((GtkWidget*)nb)->homogeneous=homogeneous?1:0; }
void gtk_notebook_set_tab_border(GtkNotebook *nb, guint border_width){ if(nb)g_object_set_data((GObject*)nb,"__legacy_tab_border",(gpointer)(intptr_t)border_width); }
void gtk_notebook_set_tab_hborder(GtkNotebook *nb, guint tab_hborder){ if(nb)g_object_set_data((GObject*)nb,"__legacy_tab_hborder",(gpointer)(intptr_t)tab_hborder); }
void gtk_notebook_set_tab_vborder(GtkNotebook *nb, guint tab_vborder){ if(nb)g_object_set_data((GObject*)nb,"__legacy_tab_vborder",(gpointer)(intptr_t)tab_vborder); }
void gtk_notebook_set_tab_label_packing(GtkNotebook *nb, GtkWidget *child, gboolean expand, gboolean fill, GtkPackType pack_type){ (void)nb;(void)child;(void)expand;(void)fill;(void)pack_type; }
void gtk_notebook_query_tab_label_packing(GtkNotebook *nb, GtkWidget *child, gboolean *expand, gboolean *fill, GtkPackType *pack_type){ (void)nb;(void)child; if(expand)*expand=FALSE; if(fill)*fill=FALSE; if(pack_type)*pack_type=GTK_PACK_START; }
void gtk_notebook_set_page(GtkNotebook *nb, gint page_num){ gtk_notebook_set_current_page(nb,page_num); }
void gtk_notebook_set_window_creation_hook(GtkNotebook *nb, gpointer hook, gpointer data, gpointer destroy){ (void)nb;(void)hook;(void)data;(void)destroy; }

static void image_set_kind(GtkWidget *w, const char *kind, gpointer data){ if(!w)return; g_object_set_data((GObject*)w,"__legacy_image_kind",(gpointer)kind); g_object_set_data((GObject*)w,"__legacy_image_data",data); }
void gtk_image_set(GtkImage *image, GdkImage *val, GdkBitmap *mask){ (void)mask; image_set_kind((GtkWidget*)image,"image",(gpointer)val); }
void gtk_image_get(GtkImage *image, GdkImage **val, GdkBitmap **mask){ GtkWidget *w=(GtkWidget*)image; if(val)*val=w&&g_object_get_data((GObject*)w,"__legacy_image_kind")==(gpointer)"image"?(GdkImage*)g_object_get_data((GObject*)w,"__legacy_image_data"):NULL; if(mask)*mask=NULL; }
void gtk_image_set_from_image(GtkImage *image, GdkImage *val, GdkBitmap *mask){ gtk_image_set(image,val,mask); }
GtkWidget *gtk_image_new_from_image(GdkImage *val, GdkBitmap *mask){ GtkWidget *w=gtk_image_new(); gtk_image_set((GtkImage*)w,val,mask); return w; }
void gtk_image_set_from_pixmap(GtkImage *image, GdkPixmap *pixmap, GdkBitmap *mask){ (void)mask; image_set_kind((GtkWidget*)image,"pixmap",(gpointer)pixmap); }
void gtk_image_get_pixmap(GtkImage *image, GdkPixmap **pixmap, GdkBitmap **mask){ GtkWidget *w=(GtkWidget*)image; if(pixmap)*pixmap=w&&g_object_get_data((GObject*)w,"__legacy_image_kind")==(gpointer)"pixmap"?(GdkPixmap*)g_object_get_data((GObject*)w,"__legacy_image_data"):NULL; if(mask)*mask=NULL; }
GtkWidget *gtk_image_new_from_pixmap(GdkPixmap *pixmap, GdkBitmap *mask){ GtkWidget *w=gtk_image_new(); gtk_image_set_from_pixmap((GtkImage*)w,pixmap,mask); return w; }
GdkImage *gtk_image_get_image(GtkImage *image){ GdkImage *v=NULL; GtkWidget *w=(GtkWidget*)image; if(w&&g_object_get_data((GObject*)w,"__legacy_image_kind")==(gpointer)"image")v=(GdkImage*)g_object_get_data((GObject*)w,"__legacy_image_data"); return v; }

static gint g_bb_ipadding=2, g_bb_child_size=0, g_bb_spacing=0;
void gtk_button_box_set_child_size(GtkButtonBox *bb, gint min_width, gint min_height){ if(bb)g_object_set_data((GObject*)bb,"__legacy_bb_size",GINT_TO_POINTER((min_width<<16)^(min_height&0xffff))); }
void gtk_button_box_get_child_size(GtkButtonBox *bb, gint *min_width, gint *min_height){ gint v=bb?GPOINTER_TO_INT(g_object_get_data((GObject*)bb,"__legacy_bb_size")):0; if(min_width)*min_width=(v>>16)&0xffff; if(min_height)*min_height=v&0xffff; }
void gtk_button_box_set_child_size_default(gint min_width, gint min_height){ g_bb_child_size=(min_width<<16)^(min_height&0xffff); }
void gtk_button_box_get_child_size_default(gint *min_width, gint *min_height){ if(min_width)*min_width=(g_bb_child_size>>16)&0xffff; if(min_height)*min_height=g_bb_child_size&0xffff; }
void gtk_button_box_set_child_ipadding(GtkButtonBox *bb, gint ipad_x, gint ipad_y){ if(bb)g_object_set_data((GObject*)bb,"__legacy_bb_ipad",GINT_TO_POINTER((ipad_x<<16)^(ipad_y&0xffff))); }
void gtk_button_box_get_child_ipadding(GtkButtonBox *bb, gint *ipad_x, gint *ipad_y){ gint v=bb?GPOINTER_TO_INT(g_object_get_data((GObject*)bb,"__legacy_bb_ipad")):0; if(ipad_x)*ipad_x=(v>>16)&0xffff; if(ipad_y)*ipad_y=v&0xffff; }
void gtk_button_box_set_child_ipadding_default(gint ipad_x, gint ipad_y){ g_bb_ipadding=(ipad_x<<16)^(ipad_y&0xffff); }
void gtk_button_box_get_child_ipadding_default(gint *ipad_x, gint *ipad_y){ if(ipad_x)*ipad_x=(g_bb_ipadding>>16)&0xffff; if(ipad_y)*ipad_y=g_bb_ipadding&0xffff; }
void gtk_button_box_set_spacing(GtkButtonBox *bb, gint spacing){ if(bb)g_object_set_data((GObject*)bb,"__legacy_bb_spacing",GINT_TO_POINTER(spacing)); }
gint gtk_button_box_get_spacing(GtkButtonBox *bb){ return bb?GPOINTER_TO_INT(g_object_get_data((GObject*)bb,"__legacy_bb_spacing")):0; }
void gtk_button_box_child_requisition(GtkButtonBox *bb, gint *width, gint *height){ if(width)*width=0; if(height)*height=0; (void)bb; }
