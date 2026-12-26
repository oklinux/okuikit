/* GTK1 legacy GtkCTree implementation with hierarchical node state. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"
extern void gtk_signal_emit_by_name(GtkObject *object, const gchar *name, ...);

extern GtkWidget *gtk_ctree_new_with_titles(gint columns,gint tree_column,gchar *titles[]);
extern void gtk_ctree_node_set_row_data_full(GtkCTree *ctree,GtkCTreeNode *node,gpointer data,GtkDestroyNotify destroy);
struct OkGNode { gpointer data; struct OkGNode *next,*prev,*parent,*children; };
struct OkGtkCTreeNode {
    GtkWidget *owner; struct OkGtkCTreeNode *parent; GList *children;
    int ncols; char **text; guint8 *spacing;
    GdkPixmap **pm_closed, **pm_open; GdkBitmap **mask_closed, **mask_open;
    gboolean is_leaf, expanded, selectable, selected;
    gpointer row_data; GtkDestroyNotify dnotify;
    GdkColor fg, bg; gboolean has_fg, has_bg;
    GtkStyle *row_style, **cell_style;
    gint *shift_v, *shift_h;
};
typedef struct OkLCTree {
    GtkWidget *w; GList *roots; int ncols, tree_col;
    GtkSelectionMode mode; int indent, spacing, line_style, expander_style;
    gboolean show_stub; GtkCTreeCompareDragFunc drag_cmp; GtkWidget *title_widgets_default;
} OkLCTree;
static GList *g_lctrees;
static OkLCTree *lct_get(GtkWidget *w){ for(GList *l=g_lctrees;l;l=l->next) if(((OkLCTree*)l->data)->w==w) return l->data; return NULL; }
static OkLCTree *lct_ensure(GtkWidget *w){ OkLCTree *s=lct_get(w); if(!s){ s=g_new0(OkLCTree,1); s->w=w; s->mode=GTK_SELECTION_SINGLE; s->indent=16; s->show_stub=1; s->line_style=1; s->expander_style=0; g_lctrees=g_list_append(g_lctrees,s);} return s; }
static void ctree_make_node_fields(OkLCTree *t, struct OkGtkCTreeNode *n, gboolean expanded, gboolean is_leaf){ n->ncols=t->ncols; if(t->ncols>0){ n->text=g_new0(char*,t->ncols); n->spacing=g_new0(guint8,t->ncols); n->pm_closed=g_new0(GdkPixmap*,t->ncols); n->pm_open=g_new0(GdkPixmap*,t->ncols); n->mask_closed=g_new0(GdkBitmap*,t->ncols); n->mask_open=g_new0(GdkBitmap*,t->ncols); n->cell_style=g_new0(GtkStyle*,t->ncols); n->shift_v=g_new0(gint,t->ncols); n->shift_h=g_new0(gint,t->ncols); } n->expanded=expanded; n->is_leaf=is_leaf; n->selectable=1; }
static void ctree_free_node_content(struct OkGtkCTreeNode *n){ if(!n)return; if(n->ncols>0){ for(int i=0;i<n->ncols;i++) g_free(n->text?n->text[i]:NULL); g_free(n->text);g_free(n->spacing);g_free(n->pm_closed);g_free(n->pm_open);g_free(n->mask_closed);g_free(n->mask_open);g_free(n->cell_style);g_free(n->shift_v);g_free(n->shift_h);} }
static void ctree_node_free_recursive(struct OkGtkCTreeNode *n){ if(!n)return; for(GList *l=n->children;l;l=l->next)ctree_node_free_recursive(l->data); g_list_free(n->children); if(n->dnotify&&n->row_data)n->dnotify(n->row_data); ctree_free_node_content(n); g_free(n); }
static GList *ctree_sibling_list(OkLCTree *t,struct OkGtkCTreeNode *parent){ return parent?parent->children:t->roots; }
static void ctree_insert_node_internal(OkLCTree *t,struct OkGtkCTreeNode *n,struct OkGtkCTreeNode *parent,struct OkGtkCTreeNode *sibling){
    GList **list = parent ? &parent->children : &t->roots;
    GList *sib = sibling ? g_list_find(*list, sibling) : NULL;
    if (sib) *list = g_list_insert_before(*list, sib, n); else *list = g_list_append(*list, n);
    n->parent = parent; n->owner = t->w;
}
static void ctree_emit(GtkWidget *w,const char *sig,struct OkGtkCTreeNode *n){ if(!w)return; GtkObject *o=(GtkObject*)w; gtk_signal_emit_by_name(o,sig,(GtkCTreeNode*)n); okgtk_emit_void((GObject*)w,sig); }
GType gtk_ctree_get_type(void){ return 0x1050; }
GtkWidget *gtk_ctree_new(gint columns,gint tree_column){ return gtk_ctree_new_with_titles(columns,tree_column,NULL); }
GtkWidget *gtk_ctree_new_with_titles(gint columns,gint tree_column,gchar *titles[]){ (void)titles; GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); OkLCTree *t=lct_ensure(w); t->ncols=columns; t->tree_col=tree_column; return w; }
void gtk_ctree_construct(GtkCTree *ctree,gint columns,gint tree_column,gchar *titles[]){ (void)titles; OkLCTree *t=lct_ensure((GtkWidget*)ctree); t->ncols=columns; t->tree_col=tree_column; }
GtkCTreeNode *gtk_ctree_insert_node(GtkCTree *ctree,GtkCTreeNode *parent,GtkCTreeNode *sibling,gchar *text[],guint8 spacing,GdkPixmap *pm_closed,GdkBitmap *mask_closed,GdkPixmap *pm_opened,GdkBitmap *mask_opened,gboolean is_leaf,gboolean expanded){
    OkLCTree *t=lct_ensure((GtkWidget*)ctree); struct OkGtkCTreeNode *n=g_new0(struct OkGtkCTreeNode,1); ctree_make_node_fields(t,n,expanded,is_leaf);
    for(int i=0;i<t->ncols;i++){ n->text[i]=text&&text[i]?g_strdup(text[i]):NULL; n->spacing[i]=spacing; n->pm_closed[i]=pm_closed; n->mask_closed[i]=mask_closed; n->pm_open[i]=pm_opened; n->mask_open[i]=mask_opened; }
    ctree_insert_node_internal(t,n,(struct OkGtkCTreeNode*)parent,(struct OkGtkCTreeNode*)sibling); return (GtkCTreeNode*)n;
}
GtkCTreeNode *gtk_ctree_insert_gnode(GtkCTree *ctree,GtkCTreeNode *parent,GtkCTreeNode *sibling,GNode *gnode,GtkCTreeGNodeFunc func,gpointer data){ (void)func;(void)data;(void)gnode; OkLCTree *t=lct_ensure((GtkWidget*)ctree); struct OkGtkCTreeNode *n=g_new0(struct OkGtkCTreeNode,1); ctree_make_node_fields(t,n,TRUE,FALSE); ctree_insert_node_internal(t,n,(struct OkGtkCTreeNode*)parent,(struct OkGtkCTreeNode*)sibling); return (GtkCTreeNode*)n; }
void gtk_ctree_remove_node(GtkCTree *ctree,GtkCTreeNode *node){ OkLCTree *t=lct_get((GtkWidget*)ctree); struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!t||!n)return; if(n->parent)n->parent->children=g_list_remove(n->parent->children,n); else t->roots=g_list_remove(t->roots,n); ctree_node_free_recursive(n); }
static gint ctree_find_idx(OkLCTree *t,struct OkGtkCTreeNode *n,struct OkGtkCTreeNode *child){ if(!n){ for(GList *l=t->roots;l;l=l->next)if(l->data==child)return 1;} else { for(GList *l=n->children;l;l=l->next)if(l->data==child)return 1; } return 0; }
gboolean gtk_ctree_find(GtkCTree *ctree,GtkCTreeNode *node,GtkCTreeNode *child){ OkLCTree *t=lct_get((GtkWidget*)ctree); struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node,*c=(struct OkGtkCTreeNode*)child; if(!t||!c)return FALSE; if(!n){ for(GList *l=t->roots;l;l=l->next){ if(l->data==c)return TRUE; if(gtk_ctree_find(ctree,(GtkCTreeNode*)l->data,child))return TRUE; } return FALSE; } if(ctree_find_idx(t,n,c))return TRUE; for(GList *l=n->children;l;l=l->next)if(gtk_ctree_find(ctree,(GtkCTreeNode*)l->data,child))return TRUE; return FALSE; }
gboolean gtk_ctree_is_ancestor(GtkCTree *ctree,GtkCTreeNode *node,GtkCTreeNode *child){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node,*c=(struct OkGtkCTreeNode*)child; if(!n||!c)return FALSE; for(struct OkGtkCTreeNode *p=c->parent;p;p=p->parent)if(p==n)return TRUE; return FALSE; }
static struct OkGtkCTreeNode *ctree_row_find_rec(struct OkGtkCTreeNode *n,gpointer data,GCompareFunc cmp,gboolean all,GList **out){ if(!n)return NULL; gboolean match = cmp? (cmp(n->row_data,data)==0) : (n->row_data==data); if(match){ if(all){ if(out)*out=g_list_append(*out,n); } else return n; } for(GList *l=n->children;l;l=l->next){ struct OkGtkCTreeNode *r=ctree_row_find_rec(l->data,data,cmp,all,out); if(r&&!all)return r; } return NULL; }
static struct OkGtkCTreeNode *ctree_find_data(OkLCTree *t,struct OkGtkCTreeNode *n,gpointer data,GCompareFunc cmp,gboolean all,GList **out){ if(n)return ctree_row_find_rec(n,data,cmp,all,out); if(!t)return NULL; for(GList *l=t->roots;l;l=l->next){ struct OkGtkCTreeNode *r=ctree_row_find_rec(l->data,data,cmp,all,out); if(r&&!all)return r; } return NULL; }
GtkCTreeNode *gtk_ctree_find_by_row_data(GtkCTree *ctree,GtkCTreeNode *node,gpointer data){ return (GtkCTreeNode*)ctree_find_data(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,data,NULL,FALSE,NULL); }
GtkCTreeNode *gtk_ctree_find_by_row_data_custom(GtkCTree *ctree,GtkCTreeNode *node,gpointer data,GCompareFunc func){ return (GtkCTreeNode*)ctree_find_data(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,data,func,FALSE,NULL); }
GList *gtk_ctree_find_all_by_row_data(GtkCTree *ctree,GtkCTreeNode *node,gpointer data){ GList *out=NULL; ctree_find_data(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,data,NULL,TRUE,&out); return out; }
GList *gtk_ctree_find_all_by_row_data_custom(GtkCTree *ctree,GtkCTreeNode *node,gpointer data,GCompareFunc func){ GList *out=NULL; ctree_find_data(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,data,func,TRUE,&out); return out; }
GtkCTreeNode *gtk_ctree_find_node_ptr(GtkCTree *ctree,GtkCTreeRow *row){ (void)ctree; return (GtkCTreeNode*)row; }
gint gtk_ctree_get_node_info(GtkCTree *ctree,GtkCTreeNode *node,gchar **text,guint8 *spacing,GdkPixmap **pm_closed,GdkBitmap **mask_closed,GdkPixmap **pm_open,GdkBitmap **mask_open,gboolean *is_leaf,gboolean *expanded){ OkLCTree *t=lct_get((GtkWidget*)ctree); struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!t||!n)return 0; int col=t->tree_col>=0&&t->tree_col<t->ncols?t->tree_col:0; if(text)*text=n->text[col]; if(spacing)*spacing=n->spacing[col]; if(pm_closed)*pm_closed=n->pm_closed[col]; if(mask_closed)*mask_closed=n->mask_closed[col]; if(pm_open)*pm_open=n->pm_open[col]; if(mask_open)*mask_open=n->mask_open[col]; if(is_leaf)*is_leaf=n->is_leaf; if(expanded)*expanded=n->expanded; return col+1; }
gint gtk_ctree_node_get_cell_type(GtkCTree *ctree,GtkCTreeNode *node,gint column){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return 0; if(n->text[column])return 1; if(n->pm_closed[column])return 2; return 0; }
gint gtk_ctree_node_get_text(GtkCTree *ctree,GtkCTreeNode *node,gint column,gchar **text){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return 0; if(text)*text=n->text[column]; return n->text[column]?1:0; }
gint gtk_ctree_node_get_pixmap(GtkCTree *ctree,GtkCTreeNode *node,gint column,GdkPixmap **pixmap,GdkBitmap **mask){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return 0; if(pixmap)*pixmap=n->pm_closed[column]; if(mask)*mask=n->mask_closed[column]; return n->pm_closed[column]?1:0; }
gint gtk_ctree_node_get_pixtext(GtkCTree *ctree,GtkCTreeNode *node,gint column,gchar **text,guint8 *spacing,GdkPixmap **pixmap,GdkBitmap **mask){ struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return 0; (void)ctree; if(text)*text=n->text[column]; if(spacing)*spacing=n->spacing[column]; if(pixmap)*pixmap=n->pm_closed[column]; if(mask)*mask=n->mask_closed[column]; return (n->text[column]||n->pm_closed[column])?1:0; }
gpointer gtk_ctree_node_get_row_data(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; return n?n->row_data:NULL; }
gboolean gtk_ctree_node_get_selectable(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; return n?n->selectable:0; }
GtkStyle *gtk_ctree_node_get_row_style(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; return n?n->row_style:NULL; }
GtkStyle *gtk_ctree_node_get_cell_style(GtkCTree *ctree,GtkCTreeNode *node,gint column){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; return n&&column>=0&&column<n->ncols?n->cell_style[column]:NULL; }
void gtk_ctree_set_node_info(GtkCTree *ctree,GtkCTreeNode *node,const gchar *text,guint8 spacing,GdkPixmap *pm_closed,GdkBitmap *mask_closed,GdkPixmap *pm_open,GdkBitmap *mask_open,gboolean is_leaf,gboolean expanded){ OkLCTree *t=lct_get((GtkWidget*)ctree); struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!t||!n)return; int col=t->tree_col>=0&&t->tree_col<t->ncols?t->tree_col:0; g_free(n->text[col]); n->text[col]=g_strdup(text?text:""); n->spacing[col]=spacing; n->pm_closed[col]=pm_closed;n->mask_closed[col]=mask_closed;n->pm_open[col]=pm_open;n->mask_open[col]=mask_open;n->is_leaf=is_leaf;n->expanded=expanded; }
void gtk_ctree_node_set_text(GtkCTree *ctree,GtkCTreeNode *node,gint column,const gchar *text){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return; g_free(n->text[column]); n->text[column]=g_strdup(text?text:""); }
void gtk_ctree_node_set_pixtext(GtkCTree *ctree,GtkCTreeNode *node,gint column,const gchar *text,guint8 spacing,GdkPixmap *pixmap,GdkBitmap *mask){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return; g_free(n->text[column]); n->text[column]=g_strdup(text?text:""); n->spacing[column]=spacing;n->pm_closed[column]=pixmap;n->mask_closed[column]=mask; }
void gtk_ctree_node_set_pixmap(GtkCTree *ctree,GtkCTreeNode *node,gint column,GdkPixmap *pixmap,GdkBitmap *mask){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n||column<0||column>=n->ncols)return; n->pm_closed[column]=pixmap;n->mask_closed[column]=mask; }
void gtk_ctree_node_set_row_data(GtkCTree *ctree,GtkCTreeNode *node,gpointer data){ gtk_ctree_node_set_row_data_full(ctree,node,data,NULL); }
void gtk_ctree_node_set_row_data_full(GtkCTree *ctree,GtkCTreeNode *node,gpointer data,GtkDestroyNotify destroy){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n)return; if(n->dnotify&&n->row_data)n->dnotify(n->row_data); n->row_data=data; n->dnotify=destroy; }
void gtk_ctree_node_set_row_style(GtkCTree *ctree,GtkCTreeNode *node,GtkStyle *style){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n)n->row_style=style; }
void gtk_ctree_node_set_cell_style(GtkCTree *ctree,GtkCTreeNode *node,gint column,GtkStyle *style){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n&&column>=0&&column<n->ncols)n->cell_style[column]=style; }
void gtk_ctree_node_set_selectable(GtkCTree *ctree,GtkCTreeNode *node,gboolean selectable){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n)n->selectable=selectable!=0; }
void gtk_ctree_node_set_shift(GtkCTree *ctree,GtkCTreeNode *node,gint column,gint vertical,gint horizontal){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n&&column>=0&&column<n->ncols){ n->shift_v[column]=vertical;n->shift_h[column]=horizontal; } }
void gtk_ctree_node_set_foreground(GtkCTree *ctree,GtkCTreeNode *node,GdkColor *color){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n&&color){n->fg=*color;n->has_fg=1;} }
void gtk_ctree_node_set_background(GtkCTree *ctree,GtkCTreeNode *node,GdkColor *color){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n&&color){n->bg=*color;n->has_bg=1;} }
static void ctree_set_expanded(OkLCTree *t,struct OkGtkCTreeNode *n,gboolean e){ if(!t||!n)return; n->expanded=e!=0; ctree_emit(t->w,e?"tree_expand_row":"tree_collapse_row",n); }
void gtk_ctree_expand(GtkCTree *ctree,GtkCTreeNode *node){ ctree_set_expanded(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,TRUE); }
void gtk_ctree_collapse(GtkCTree *ctree,GtkCTreeNode *node){ ctree_set_expanded(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,FALSE); }
void gtk_ctree_toggle_expansion(GtkCTree *ctree,GtkCTreeNode *node){ struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n)ctree_set_expanded(lct_get((GtkWidget*)ctree),n,!n->expanded); }
static void ctree_expand_rec(OkLCTree *t,struct OkGtkCTreeNode *n,gboolean e){ if(!n)return; ctree_set_expanded(t,n,e); for(GList *l=n->children;l;l=l->next)ctree_expand_rec(t,l->data,e); }
void gtk_ctree_expand_recursive(GtkCTree *ctree,GtkCTreeNode *node){ ctree_expand_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,TRUE); }
void gtk_ctree_collapse_recursive(GtkCTree *ctree,GtkCTreeNode *node){ ctree_expand_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,FALSE); }
void gtk_ctree_toggle_expansion_recursive(GtkCTree *ctree,GtkCTreeNode *node){ struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(n)ctree_expand_rec(lct_get((GtkWidget*)ctree),n,!n->expanded); }
static void ctree_depth_rec(OkLCTree *t,struct OkGtkCTreeNode *n,gboolean e,int depth,int cur){ if(!n)return; ctree_set_expanded(t,n,e); if(depth<0||cur<depth){ for(GList *l=n->children;l;l=l->next)ctree_depth_rec(t,l->data,e,depth,cur+1); } }
void gtk_ctree_expand_to_depth(GtkCTree *ctree,GtkCTreeNode *node,gint depth){ ctree_depth_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,TRUE,depth,0); }
void gtk_ctree_collapse_to_depth(GtkCTree *ctree,GtkCTreeNode *node,gint depth){ ctree_depth_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,FALSE,depth,0); }
static gboolean ctree_viewable_node(struct OkGtkCTreeNode *n){ for(struct OkGtkCTreeNode *p=n?n->parent:NULL;p;p=p->parent)if(!p->expanded)return FALSE; return n!=NULL; }
gboolean gtk_ctree_is_viewable(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree; return ctree_viewable_node((struct OkGtkCTreeNode*)node); }
GtkVisibility gtk_ctree_node_is_visible(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree; struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n)return GTK_VISIBILITY_NONE; return ctree_viewable_node(n)?GTK_VISIBILITY_FULL:GTK_VISIBILITY_NONE; }
static void ctree_collect_visible(OkLCTree *t,struct OkGtkCTreeNode *n,GList **out){ if(!n)return; *out=g_list_append(*out,n); if(n->expanded)for(GList *l=n->children;l;l=l->next)ctree_collect_visible(t,l->data,out); }
GtkCTreeNode *gtk_ctree_node_nth(GtkCTree *ctree,guint row){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(!t)return NULL; GList *v=NULL; for(GList *l=t->roots;l;l=l->next)ctree_collect_visible(t,l->data,&v); GtkCTreeNode *r=g_list_nth_data(v,row); g_list_free(v); return r; }
GtkCTreeNode *gtk_ctree_last(GtkCTree *ctree,GtkCTreeNode *node){ OkLCTree *t=lct_get((GtkWidget*)ctree); struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!t)return NULL; if(!n)return t->roots?g_list_last(t->roots)->data:NULL; while(n&&n->children){ n=g_list_last(n->children)->data; } return (GtkCTreeNode*)n; }
void gtk_ctree_node_moveto(GtkCTree *ctree,GtkCTreeNode *node,gint column,gfloat row_align,gfloat col_align){ (void)ctree;(void)node;(void)column;(void)row_align;(void)col_align; }
void gtk_ctree_select(GtkCTree *ctree,GtkCTreeNode *node){ struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; OkLCTree *t=lct_get((GtkWidget*)ctree); if(!t||!n||!n->selectable||t->mode==GTK_SELECTION_NONE)return; if(t->mode==GTK_SELECTION_SINGLE||t->mode==GTK_SELECTION_BROWSE){ GList *v=NULL; for(GList *l=t->roots;l;l=l->next)ctree_collect_visible(t,l->data,&v); for(GList *l=v;l;l=l->next)((struct OkGtkCTreeNode*)l->data)->selected=FALSE; g_list_free(v);} n->selected=TRUE; ctree_emit(t->w,"tree_select_row",n); }
void gtk_ctree_unselect(GtkCTree *ctree,GtkCTreeNode *node){ struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!n)return; n->selected=FALSE; ctree_emit((GtkWidget*)ctree,"tree_unselect_row",n); }
static void ctree_select_rec(OkLCTree *t,struct OkGtkCTreeNode *n,gboolean sel){ if(!n)return; if(sel)gtk_ctree_select((GtkCTree*)t->w,(GtkCTreeNode*)n); else gtk_ctree_unselect((GtkCTree*)t->w,(GtkCTreeNode*)n); for(GList *l=n->children;l;l=l->next)ctree_select_rec(t,l->data,sel); }
void gtk_ctree_select_recursive(GtkCTree *ctree,GtkCTreeNode *node){ ctree_select_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,TRUE); }
void gtk_ctree_unselect_recursive(GtkCTree *ctree,GtkCTreeNode *node){ ctree_select_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,FALSE); }
void gtk_ctree_real_select_recursive(GtkCTree *ctree,GtkCTreeNode *node,gint state){ ctree_select_rec(lct_get((GtkWidget*)ctree),(struct OkGtkCTreeNode*)node,state>0); }
void gtk_ctree_set_drag_compare_func(GtkCTree *ctree,GtkCTreeCompareDragFunc cmp){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t)t->drag_cmp=cmp; }
void gtk_ctree_set_expander_style(GtkCTree *ctree,gint s){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t)t->expander_style=s; }
void gtk_ctree_set_indent(GtkCTree *ctree,gint indent){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t)t->indent=indent; }
void gtk_ctree_set_line_style(GtkCTree *ctree,gint s){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t)t->line_style=s; }
void gtk_ctree_set_spacing(GtkCTree *ctree,gint spacing){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t)t->spacing=spacing; }
void gtk_ctree_set_show_stub(GtkCTree *ctree,gboolean show){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t)t->show_stub=show!=0; }
gboolean gtk_ctree_is_hot_spot(GtkCTree *ctree,gint x,gint y){ (void)ctree;(void)x;(void)y; return FALSE; }
void gtk_ctree_sort_node(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree;(void)node; }
void gtk_ctree_sort_recursive(GtkCTree *ctree,GtkCTreeNode *node){ (void)ctree;(void)node; }
static void ctree_traverse(OkLCTree *t,struct OkGtkCTreeNode *n,GtkCTreeFunc func,gpointer data,gboolean pre,int depth,int cur){ if(!n)return; if(pre)func((GtkCTree*)t->w,(GtkCTreeNode*)n,data); if(depth<0||cur<depth)for(GList *l=n->children;l;l=l->next)ctree_traverse(t,l->data,func,data,pre,depth,cur+1); if(!pre)func((GtkCTree*)t->w,(GtkCTreeNode*)n,data); }
void gtk_ctree_pre_recursive(GtkCTree *ctree,GtkCTreeNode *node,GtkCTreeFunc func,gpointer data){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t&&func)ctree_traverse(t,(struct OkGtkCTreeNode*)node,func,data,TRUE,-1,0); }
void gtk_ctree_post_recursive(GtkCTree *ctree,GtkCTreeNode *node,GtkCTreeFunc func,gpointer data){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t&&func)ctree_traverse(t,(struct OkGtkCTreeNode*)node,func,data,FALSE,-1,0); }
void gtk_ctree_pre_recursive_to_depth(GtkCTree *ctree,GtkCTreeNode *node,gint depth,GtkCTreeFunc func,gpointer data){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t&&func)ctree_traverse(t,(struct OkGtkCTreeNode*)node,func,data,TRUE,depth,0); }
void gtk_ctree_post_recursive_to_depth(GtkCTree *ctree,GtkCTreeNode *node,gint depth,GtkCTreeFunc func,gpointer data){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(t&&func)ctree_traverse(t,(struct OkGtkCTreeNode*)node,func,data,FALSE,depth,0); }
void gtk_ctree_move(GtkCTree *ctree,GtkCTreeNode *node,GtkCTreeNode *new_parent,GtkCTreeNode *new_sibling){ OkLCTree *t=lct_get((GtkWidget*)ctree); struct OkGtkCTreeNode *n=(struct OkGtkCTreeNode*)node; if(!t||!n||n==new_parent)return; if(n->parent)n->parent->children=g_list_remove(n->parent->children,n); else t->roots=g_list_remove(t->roots,n); ctree_insert_node_internal(t,n,(struct OkGtkCTreeNode*)new_parent,(struct OkGtkCTreeNode*)new_sibling); }
static struct OkGNode *ctree_gnode_export(OkLCTree *t,struct OkGtkCTreeNode *n,GNode *parent,struct OkGNode *sibling,GtkCTreeGNodeFunc func,gpointer data){ if(!n)return NULL; struct OkGNode *g=g_new0(struct OkGNode,1); g->parent=parent; if(sibling){ g->prev=sibling; sibling->next=g; } else if(parent){ g->prev=NULL; parent->children=g; } g->data=n; if(func)func((GtkCTree*)t->w,t->tree_col,(GNode*)g,(GtkCTreeNode*)n,data); struct OkGNode *last=NULL; for(GList *l=n->children;l;l=l->next){ struct OkGNode *c=ctree_gnode_export(t,l->data,(GNode*)g,NULL,func,data); if(c){ if(!g->children)g->children=c; last=c; } } (void)last; return g; }
GNode *gtk_ctree_export_to_gnode(GtkCTree *ctree,GNode *parent,GNode *sibling,GtkCTreeNode *node,GtkCTreeGNodeFunc func,gpointer data){ OkLCTree *t=lct_get((GtkWidget*)ctree); if(!t)return NULL; return (GNode*)ctree_gnode_export(t,(struct OkGtkCTreeNode*)node,parent,(struct OkGNode*)sibling,func,data); }
