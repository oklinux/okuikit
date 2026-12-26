/* GTK1/GTK2 legacy UI helpers: container aliases, selectors, dialogs, menus, toolbars, misc widgets. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"
extern void gtk_object_destroy(GtkObject *object);

static void lset_p(GtkWidget *w,const char *k,gpointer v){ if(w)g_object_set_data((GObject*)w,k,v); }
static gpointer lget_p(GtkWidget *w,const char *k){ return w?g_object_get_data((GObject*)w,k):NULL; }

/* alignment / misc */
GType gtk_alignment_get_type(void){ return 0x1060; }
GtkWidget *gtk_alignment_new(gfloat xalign,gfloat yalign,gfloat xscale,gfloat yscale){ GtkWidget *w=gtk_box_new(GTK_ORIENTATION_VERTICAL,0); float *a=g_new(float,4); a[0]=xalign;a[1]=yalign;a[2]=xscale;a[3]=yscale; lset_p(w,"__ok_align",a); return w; }
void gtk_alignment_set(GtkAlignment *al,gfloat xa,gfloat ya,gfloat xs,gfloat ys){ float *a=(float*)lget_p((GtkWidget*)al,"__ok_align"); if(!a){a=g_new(float,4);lset_p((GtkWidget*)al,"__ok_align",a);} a[0]=xa;a[1]=ya;a[2]=xs;a[3]=ys; }
void gtk_alignment_set_padding(GtkAlignment *al,guint top,guint bottom,guint left,guint right){ lset_p((GtkWidget*)al,"__ok_align_pad",GINT_TO_POINTER((top<<24)^(bottom<<16)^(left<<8)^right)); }
void gtk_alignment_get_padding(GtkAlignment *al,guint *top,guint *bottom,guint *left,guint *right){ guint v=GPOINTER_TO_UINT(lget_p((GtkWidget*)al,"__ok_align_pad")); if(top)*top=(v>>24)&0xff; if(bottom)*bottom=(v>>16)&0xff; if(left)*left=(v>>8)&0xff; if(right)*right=v&0xff; }
typedef struct OkLMisc { float xalign,yalign,xpad,ypad; } OkLMisc;
static OkLMisc *lmisc_ensure(GtkWidget *w){ OkLMisc *m=lget_p(w,"__ok_misc"); if(!m){m=g_new0(OkLMisc,1);lset_p(w,"__ok_misc",m);} return m; }
GType gtk_misc_get_type(void){ return 0x1061; }
void gtk_misc_set_alignment(GtkMisc *m,gfloat x,gfloat y){ OkLMisc *s=lmisc_ensure((GtkWidget*)m); s->xalign=x;s->yalign=y; }
void gtk_misc_get_alignment(GtkMisc *m,gfloat *x,gfloat *y){ OkLMisc *s=lmisc_ensure((GtkWidget*)m); if(x)*x=s->xalign; if(y)*y=s->yalign; }
void gtk_misc_set_padding(GtkMisc *m,gint x,gint y){ OkLMisc *s=lmisc_ensure((GtkWidget*)m); s->xpad=x;s->ypad=y; }
void gtk_misc_get_padding(GtkMisc *m,gint *x,gint *y){ OkLMisc *s=lmisc_ensure((GtkWidget*)m); if(x)*x=(gint)s->xpad; if(y)*y=(gint)s->ypad; }
void gtk_drawing_area_size(GtkDrawingArea *d,gint w,gint h){ gtk_widget_set_size_request((GtkWidget*)d,w,h); }

/* box / paned / separator / button box / ruler / scale / scrollbar */
GType gtk_hbox_get_type(void){ return 0x1062; }
GType gtk_vbox_get_type(void){ return 0x1063; }
void gtk_box_pack_start_defaults(GtkBox *b,GtkWidget *c){ gtk_box_pack_start(b,c,TRUE,TRUE,0); gtk_widget_show(c); }
void gtk_box_pack_end_defaults(GtkBox *b,GtkWidget *c){ gtk_box_pack_end(b,c,TRUE,TRUE,0); gtk_widget_show(c); }
GType gtk_hpaned_get_type(void){ return 0x1064; }
GType gtk_vpaned_get_type(void){ return 0x1065; }
GtkWidget *gtk_hpaned_new(void){ return gtk_paned_new(GTK_ORIENTATION_HORIZONTAL); }
GtkWidget *gtk_vpaned_new(void){ return gtk_paned_new(GTK_ORIENTATION_VERTICAL); }
void gtk_paned_compute_position(GtkPaned *p,gint allocation,gint child1_req,gint child2_req){ gint pos=(allocation-child2_req); if(pos<child1_req)pos=child1_req; if(pos<0)pos=0; gtk_paned_set_position(p,pos); }
void gtk_paned_set_gutter_size(GtkPaned *p,guint size){ (void)p;(void)size; }
void gtk_paned_set_handle_size(GtkPaned *p,guint size){ (void)p;(void)size; }
GType gtk_hseparator_get_type(void){ return 0x1066; }
GType gtk_vseparator_get_type(void){ return 0x1067; }
GType gtk_hbutton_box_get_type(void){ return 0x1068; }
GType gtk_vbutton_box_get_type(void){ return 0x1069; }
static gint g_hbb_layout=0,g_vbb_layout=0,g_hbb_spacing=-1,g_vbb_spacing=-1;
void gtk_hbutton_box_set_layout_default(gint layout){ g_hbb_layout=layout; }
gint gtk_hbutton_box_get_layout_default(void){ return g_hbb_layout; }
void gtk_hbutton_box_set_spacing_default(gint spacing){ g_hbb_spacing=spacing; }
gint gtk_hbutton_box_get_spacing_default(void){ return g_hbb_spacing; }
void gtk_vbutton_box_set_layout_default(gint layout){ g_vbb_layout=layout; }
gint gtk_vbutton_box_get_layout_default(void){ return g_vbb_layout; }
void gtk_vbutton_box_set_spacing_default(gint spacing){ g_vbb_spacing=spacing; }
gint gtk_vbutton_box_get_spacing_default(void){ return g_vbb_spacing; }
extern GtkWidget *gtk_ruler_new(int orientation);
GType gtk_hruler_get_type(void){ return 0x106a; }
GType gtk_vruler_get_type(void){ return 0x106b; }
GtkWidget *gtk_hruler_new(void){ return gtk_ruler_new(0); }
GtkWidget *gtk_vruler_new(void){ return gtk_ruler_new(1); }
GType gtk_hscale_get_type(void){ return 0x106c; }
GType gtk_vscale_get_type(void){ return 0x106d; }
GtkWidget *gtk_hscale_new(GtkAdjustment *a){ return gtk_scale_new(GTK_ORIENTATION_HORIZONTAL,a); }
GtkWidget *gtk_vscale_new(GtkAdjustment *a){ return gtk_scale_new(GTK_ORIENTATION_VERTICAL,a); }
GtkWidget *gtk_hscale_new_with_range(gdouble min,gdouble max,gdouble step){ return gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL,min,max,step); }
GtkWidget *gtk_vscale_new_with_range(gdouble min,gdouble max,gdouble step){ return gtk_scale_new_with_range(GTK_ORIENTATION_VERTICAL,min,max,step); }
GType gtk_hscrollbar_get_type(void){ return 0x106e; }
GType gtk_vscrollbar_get_type(void){ return 0x106f; }
GtkWidget *gtk_hscrollbar_new(GtkAdjustment *a){ return gtk_scrollbar_new(GTK_ORIENTATION_HORIZONTAL,a); }
GtkWidget *gtk_vscrollbar_new(GtkAdjustment *a){ return gtk_scrollbar_new(GTK_ORIENTATION_VERTICAL,a); }
void gtk_scale_draw_value(GtkScale *s){ (void)s; }
gint gtk_scale_get_value_width(GtkScale *s){ (void)s; return 0; }
void gtk_fixed_set_has_window(GtkFixed *f,gboolean v){ lset_p((GtkWidget*)f,"__ok_fixed_has_window",GINT_TO_POINTER(v!=0)); }
gboolean gtk_fixed_get_has_window(GtkFixed *f){ return GPOINTER_TO_INT(lget_p((GtkWidget*)f,"__ok_fixed_has_window"))!=0; }

/* arrow / gamma curve / progress / table getters */
GType gtk_arrow_get_type(void){ return 0x1070; }
GType gtk_gamma_curve_get_type(void){ return 0x1071; }
GtkWidget *gtk_gamma_curve_new(void){ extern GtkWidget *gtk_curve_new(void); return gtk_curve_new(); }
GtkOrientation gtk_progress_bar_get_orientation(GtkProgressBar *p){ return (GtkOrientation)GPOINTER_TO_INT(lget_p((GtkWidget*)p,"__ok_progress_orientation")); }
extern void gtk_table_get_size_impl(void);
guint gtk_table_get_row_spacing(GtkTable *t,guint row){ (void)row; return t?(guint)GPOINTER_TO_INT(lget_p((GtkWidget*)t,"__ok_table_rowsp")):0; }
guint gtk_table_get_col_spacing(GtkTable *t,guint col){ (void)col; return t?(guint)GPOINTER_TO_INT(lget_p((GtkWidget*)t,"__ok_table_colsp")):0; }
guint gtk_table_get_default_row_spacing(GtkTable *t){ return gtk_table_get_row_spacing(t,0); }
guint gtk_table_get_default_col_spacing(GtkTable *t){ return gtk_table_get_col_spacing(t,0); }
gboolean gtk_table_get_homogeneous(GtkTable *t){ return t?GPOINTER_TO_INT(lget_p((GtkWidget*)t,"__ok_table_homog"))!=0:FALSE; }
void gtk_table_get_size(GtkTable *t,guint *rows,guint *cols){ if(rows)*rows=t?(guint)GPOINTER_TO_INT(lget_p((GtkWidget*)t,"__ok_table_rows")):0; if(cols)*cols=t?(guint)GPOINTER_TO_INT(lget_p((GtkWidget*)t,"__ok_table_cols")):0; }

/* combo box text / entry wrappers */
GtkWidget *gtk_combo_box_new_text(void){ return gtk_combo_box_text_new(); }
void gtk_combo_box_append_text(GtkComboBox *cb,const gchar *text){ gtk_combo_box_text_append_text((GtkComboBoxText*)cb,text); }
void gtk_combo_box_prepend_text(GtkComboBox *cb,const gchar *text){ gtk_combo_box_text_prepend_text((GtkComboBoxText*)cb,text); }
void gtk_combo_box_insert_text(GtkComboBox *cb,gint pos,const gchar *text){ gtk_combo_box_text_insert_text((GtkComboBoxText*)cb,pos,text); }
void gtk_combo_box_remove_text(GtkComboBox *cb,gint pos){ gtk_combo_box_text_remove((GtkComboBoxText*)cb,pos); }
gchar *gtk_combo_box_get_active_text(GtkComboBox *cb){ return gtk_combo_box_text_get_active_text((GtkComboBoxText*)cb); }
GType gtk_combo_box_entry_get_type(void){ return 0x1073; }
GtkWidget *gtk_combo_box_entry_new(void){ return gtk_combo_box_text_new_with_entry(); }
GtkWidget *gtk_combo_box_entry_new_text(void){ return gtk_combo_box_text_new_with_entry(); }
GtkWidget *gtk_combo_box_entry_new_with_model(GtkTreeModel *model,gint col){ (void)model;(void)col; return gtk_combo_box_text_new_with_entry(); }
void gtk_combo_box_entry_set_text_column(GtkComboBoxEntry *e,gint col){ if(e)g_object_set_data((GObject*)e,"__ok_combo_text_col",GINT_TO_POINTER(col)); }
gint gtk_combo_box_entry_get_text_column(GtkComboBoxEntry *e){ return GPOINTER_TO_INT(lget_p((GtkWidget*)e,"__ok_combo_text_col")); }

/* image menu item / option menu / pixmap / tearoff / tips query */
GType gtk_image_menu_item_get_type(void){ return 0x1074; }
void gtk_image_menu_item_set_image(GtkImageMenuItem *i,GtkWidget *image){ if(i)g_object_set_data((GObject*)i,"__ok_image_menu_item_image",image); }
GtkWidget *gtk_image_menu_item_get_image(GtkImageMenuItem *i){ return i?(GtkWidget*)g_object_get_data((GObject*)i,"__ok_image_menu_item_image"):NULL; }
gboolean gtk_image_menu_item_get_always_show_image(GtkImageMenuItem *i){ return i?g_object_get_data((GObject*)i,"__ok_image_menu_always")!=NULL:FALSE; }
gboolean gtk_image_menu_item_get_use_stock(GtkImageMenuItem *i){ return i?g_object_get_data((GObject*)i,"__ok_image_menu_stock")!=NULL:FALSE; }
void gtk_image_menu_item_set_use_stock(GtkImageMenuItem *i,gboolean v){ if(i)g_object_set_data((GObject*)i,"__ok_image_menu_stock",GINT_TO_POINTER(v!=0)); }
void gtk_image_menu_item_set_accel_group(GtkImageMenuItem *i,GtkAccelGroup *g){ (void)i;(void)g; }
GType gtk_option_menu_get_type(void){ return 0x1075; }
GtkWidget *gtk_option_menu_new(void){ return gtk_combo_box_new(); }
void gtk_option_menu_set_menu(GtkOptionMenu *m,GtkWidget *menu){ if(m)g_object_set_data((GObject*)m,"__ok_option_menu",menu); }
GtkWidget *gtk_option_menu_get_menu(GtkOptionMenu *m){ return m?(GtkWidget*)g_object_get_data((GObject*)m,"__ok_option_menu"):NULL; }
void gtk_option_menu_remove_menu(GtkOptionMenu *m){ if(m)g_object_set_data((GObject*)m,"__ok_option_menu",NULL); }
void gtk_option_menu_set_history(GtkOptionMenu *m,guint index){ if(m)gtk_combo_box_set_active((GtkComboBox*)m,(gint)index); }
GType gtk_pixmap_get_type(void){ return 0x1076; }
GtkWidget *gtk_pixmap_new(GdkPixmap *pixmap,GdkBitmap *mask){ GtkWidget *w=gtk_image_new(); lset_p(w,"__ok_pixmap",pixmap); lset_p(w,"__ok_pixmap_mask",mask); return w; }
void gtk_pixmap_set(GtkPixmap *p,GdkPixmap *pixmap,GdkBitmap *mask){ lset_p((GtkWidget*)p,"__ok_pixmap",pixmap); lset_p((GtkWidget*)p,"__ok_pixmap_mask",mask); }
void gtk_pixmap_get(GtkPixmap *p,GdkPixmap **pixmap,GdkBitmap **mask){ if(pixmap)*pixmap=(GdkPixmap*)lget_p((GtkWidget*)p,"__ok_pixmap"); if(mask)*mask=(GdkBitmap*)lget_p((GtkWidget*)p,"__ok_pixmap_mask"); }
void gtk_pixmap_set_build_insensitive(GtkPixmap *p,guint build){ lset_p((GtkWidget*)p,"__ok_pixmap_build",GINT_TO_POINTER((int)build)); }
GType gtk_tearoff_menu_item_get_type(void){ return 0x1077; }
GtkWidget *gtk_tearoff_menu_item_new(void){ return gtk_menu_item_new(); }
GType gtk_tips_query_get_type(void){ return 0x1078; }
GtkWidget *gtk_tips_query_new(void){ return gtk_label_new(""); }
void gtk_tips_query_set_caller(GtkTipsQuery *q,GtkWidget *caller){ lset_p((GtkWidget*)q,"__ok_tips_caller",caller); }
void gtk_tips_query_set_labels(GtkTipsQuery *q,const gchar *inactive,const gchar *no_tip){ if(q){ lset_p((GtkWidget*)q,"__ok_tips_inactive",g_strdup(inactive?inactive:"")); lset_p((GtkWidget*)q,"__ok_tips_no_tip",g_strdup(no_tip?no_tip:"")); } }
void gtk_tips_query_start_query(GtkTipsQuery *q){ lset_p((GtkWidget*)q,"__ok_tips_running",GINT_TO_POINTER(1)); }
void gtk_tips_query_stop_query(GtkTipsQuery *q){ lset_p((GtkWidget*)q,"__ok_tips_running",GINT_TO_POINTER(0)); }

/* range legacy */
static GtkUpdateType range_policy(GtkWidget *w){ return (GtkUpdateType)GPOINTER_TO_INT(lget_p(w,"__ok_range_policy")); }
void gtk_range_set_update_policy(GtkRange *r,GtkUpdateType p){ lset_p((GtkWidget*)r,"__ok_range_policy",GINT_TO_POINTER(p)); }
GtkUpdateType gtk_range_get_update_policy(GtkRange *r){ return range_policy((GtkWidget*)r); }
void gtk_range_clear_background(GtkRange *r){ (void)r; }
void gtk_range_default_hmotion(GtkRange *r,gint dx,gint dy){ (void)r;(void)dx;(void)dy; }
void gtk_range_default_vmotion(GtkRange *r,gint dx,gint dy){ (void)r;(void)dx;(void)dy; }
void gtk_range_default_hslider_update(GtkRange *r){ (void)r; }
void gtk_range_default_vslider_update(GtkRange *r){ (void)r; }
void gtk_range_draw_background(GtkRange *r){ (void)r; }
void gtk_range_draw_slider(GtkRange *r){ (void)r; }
void gtk_range_draw_step_back(GtkRange *r){ (void)r; }
void gtk_range_draw_step_forw(GtkRange *r){ (void)r; }
void gtk_range_draw_trough(GtkRange *r){ (void)r; }
void gtk_range_slider_update(GtkRange *r){ (void)r; }
gint gtk_range_default_htrough_click(GtkRange *r,gint x,gint y,gfloat *jump){ (void)x;(void)y; if(jump)*jump=0; return 0; }
gint gtk_range_default_vtrough_click(GtkRange *r,gint x,gint y,gfloat *jump){ (void)x;(void)y; if(jump)*jump=0; return 0; }
gint gtk_range_trough_click(GtkRange *r,gint x,gint y,gfloat *jump){ return gtk_range_default_htrough_click(r,x,y,jump); }

/* radio groups, spin, dialog separator, calendar */
GSList *gtk_radio_button_group(GtkRadioButton *r){ return r?(GSList*)lget_p((GtkWidget*)r,"__ok_radio_group"):NULL; }
GSList *gtk_radio_menu_item_group(GtkRadioMenuItem *r){ return r?(GSList*)lget_p((GtkWidget*)r,"__ok_radio_group"):NULL; }
gfloat gtk_spin_button_get_value_as_float(GtkSpinButton *s){ return gtk_spin_button_get_value(s); }
void gtk_spin_button_set_shadow_type(GtkSpinButton *s,int type){ lset_p((GtkWidget*)s,"__ok_shadow_type",GINT_TO_POINTER(type)); }
void gtk_dialog_set_has_separator(GtkDialog *d,gboolean v){ if(d)g_object_set_data((GObject*)d,"__ok_has_separator",GINT_TO_POINTER(v!=0)); }
gboolean gtk_dialog_get_has_separator(GtkDialog *d){ return d?GPOINTER_TO_INT(g_object_get_data((GObject*)d,"__ok_has_separator"))!=0:FALSE; }
void gtk_calendar_display_options(GtkCalendar *c,GtkCalendarDisplayOptions flags){ if(c)gtk_calendar_set_display_options(c,flags); }

/* about / input dialog / file selection */
const gchar *gtk_about_dialog_get_name(GtkAboutDialog *a){ return a?(const gchar*)lget_p((GtkWidget*)a,"__ok_about_name"):NULL; }
void gtk_about_dialog_set_name(GtkAboutDialog *a,const gchar *name){ if(!a)return; lset_p((GtkWidget*)a,"__ok_about_name",g_strdup(name?name:"")); /* name stored in legacy side state */ }
void gtk_about_dialog_set_email_hook(gpointer f,gpointer d){ (void)f;(void)d; }
void gtk_about_dialog_set_url_hook(gpointer f,gpointer d){ (void)f;(void)d; }
GType gtk_input_dialog_get_type(void){ return 0x107a; }
GtkWidget *gtk_input_dialog_new(void){ GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL); gtk_window_set_title((GtkWindow*)w,"Input"); GtkWidget *e=gtk_entry_new(); lset_p(w,"__ok_input_entry",e); gtk_container_add((GtkContainer*)w,e); return w; }
GType gtk_file_selection_get_type(void){ return 0x107b; }
GtkWidget *gtk_file_selection_new(const gchar *title){ GtkWidget *w=gtk_window_new(GTK_WINDOW_TOPLEVEL); if(title)gtk_window_set_title((GtkWindow*)w,title); lset_p(w,"__ok_file_sel_filename",g_strdup("")); return w; }
void gtk_file_selection_set_filename(GtkWidget *fs,const gchar *name){ if(fs){ g_free(lget_p(fs,"__ok_file_sel_filename")); lset_p(fs,"__ok_file_sel_filename",g_strdup(name?name:"")); } }
const gchar *gtk_file_selection_get_filename(GtkWidget *fs){ return fs?(const gchar*)lget_p(fs,"__ok_file_sel_filename"):NULL; }
void gtk_file_selection_complete(GtkWidget *fs,const gchar *pattern){ (void)fs;(void)pattern; }
void gtk_file_selection_hide_fileop_buttons(GtkWidget *fs){ lset_p(fs,"__ok_file_sel_buttons",GINT_TO_POINTER(0)); }
void gtk_file_selection_show_fileop_buttons(GtkWidget *fs){ lset_p(fs,"__ok_file_sel_buttons",GINT_TO_POINTER(1)); }
GtkWidget *gtk_file_chooser_dialog_new_with_backend(const gchar *title,GtkWindow *parent,GtkFileChooserAction action,const gchar *backend,const gchar *first,...){ (void)backend; return gtk_file_chooser_dialog_new(title,parent,action,first); }
GtkWidget *gtk_file_chooser_button_new_with_backend(const gchar *title,GtkFileChooserAction action,const gchar *backend){ (void)backend; return gtk_file_chooser_button_new(title,action); }
GtkWidget *gtk_file_chooser_widget_new_with_backend(GtkFileChooserAction action,const gchar *backend){ (void)backend; return gtk_file_chooser_widget_new(action); }

/* recent manager/action/chooser */
static gint g_recent_limit=30; static gboolean g_recent_show_numbers=FALSE;
GtkRecentManager *gtk_recent_manager_get_for_screen(GdkScreen *s){ static int dummy; (void)s; return (GtkRecentManager*)&dummy; }
gint gtk_recent_manager_get_limit(GtkRecentManager *m){ (void)m; return g_recent_limit; }
void gtk_recent_manager_set_limit(GtkRecentManager *m,gint lim){ (void)m; g_recent_limit=lim; }
void gtk_recent_manager_set_screen(GtkRecentManager *m,GdkScreen *s){ (void)m;(void)s; }
GType gtk_recent_action_get_type(void){ return 0x107d; }
GtkAction *gtk_recent_action_new(const gchar *name,const gchar *label,const gchar *tooltip,const gchar *stock){ extern GtkWidget *gtk_action_new(const gchar*,const gchar*,const gchar*,const gchar*); return gtk_action_new(name,label,tooltip,stock); }
GtkAction *gtk_recent_action_new_for_manager(const gchar *name,const gchar *label,const gchar *tooltip,const gchar *stock,GtkRecentManager *m){ (void)m; return gtk_recent_action_new(name,label,tooltip,stock); }
gboolean gtk_recent_action_get_show_numbers(GtkRecentAction *a){ (void)a; return g_recent_show_numbers; }
void gtk_recent_action_set_show_numbers(GtkRecentAction *a,gboolean v){ (void)a; g_recent_show_numbers=v!=0; }
gboolean gtk_recent_chooser_get_show_numbers(GtkRecentChooser *c){ (void)c; return g_recent_show_numbers; }
void gtk_recent_chooser_set_show_numbers(GtkRecentChooser *c,gboolean v){ (void)c; g_recent_show_numbers=v!=0; }

/* toolbar / tooltip extras */
GtkOrientation gtk_toolbar_get_orientation(GtkToolbar *t){ return t?gtk_orientable_get_orientation((GtkOrientable*)t):GTK_ORIENTATION_HORIZONTAL; }
gboolean gtk_toolbar_get_tooltips(GtkToolbar *t){ return GPOINTER_TO_INT(lget_p((GtkWidget*)t,"__ok_toolbar_tooltips"))!=0; }
void gtk_toolbar_insert_stock(GtkToolbar *t,const gchar *stock,const gchar *tooltip,const gchar *priv,gpointer cb,gpointer data,gint pos){ (void)stock;(void)tooltip;(void)priv;(void)cb;(void)data; (void)t;(void)pos; }
void gtk_toolbar_remove_space(GtkToolbar *t,gint pos){ (void)t;(void)pos; }
void gtk_tool_item_set_tooltip(GtkToolItem *i,GtkTooltips *tips,const gchar *text,const gchar *priv){ (void)i;(void)tips;(void)text;(void)priv; }
void gtk_menu_tool_button_set_arrow_tooltip(GtkMenuToolButton *b,GtkTooltips *tips,const gchar *text,const gchar *priv){ (void)b;(void)tips;(void)text;(void)priv; }

/* misc widgets and helpers */
GType gtk_data_get_type(void){ return 0x107e; }
GType gtk_identifier_get_type(void){ return 0x107f; }
GType gtk_cell_view_get_type_unused(void){ return 0; }
GList *gtk_cell_view_get_cell_renderers(GtkCellView *cv){ (void)cv; return NULL; }
void gtk_cell_renderer_editing_canceled(GtkCellRenderer *r){ if(r)okgtk_emit_void((GObject*)r,"editing_canceled"); }
GtkOrientation gtk_icon_view_get_orientation(GtkIconView *v){ return gtk_orientable_get_orientation((GtkOrientable*)v); }
void gtk_icon_view_set_orientation(GtkIconView *v,GtkOrientation o){ gtk_orientable_set_orientation((GtkOrientable*)v,o); }
void gtk_link_button_set_uri_hook(gpointer f,gpointer d,gpointer destroy){ (void)f;(void)d;(void)destroy; }
void gtk_layout_freeze(GtkLayout *l){ lset_p((GtkWidget*)l,"__ok_layout_frozen",GINT_TO_POINTER(1)); }
void gtk_layout_thaw(GtkLayout *l){ lset_p((GtkWidget*)l,"__ok_layout_frozen",GINT_TO_POINTER(0)); }
GdkPixmap *gtk_offscreen_window_get_pixmap(GtkOffscreenWindow *w){ (void)w; return NULL; }
gboolean gtk_container_propagate_expose(GtkContainer *c,GtkWidget *child,GdkEventExpose *ev){ (void)c;(void)child;(void)ev; return FALSE; }
guint gtk_label_parse_uline(GtkLabel *l,const gchar *text){ if(!l||!text)return 0; guint key=0; char *out=g_new0(char,strlen(text)+1); char *o=out; for(const char *p=text;*p;p++){ if(*p=='_'&&p[1]){ p++; key=(guint)g_ascii_tolower(*p); } *o++=*p; } *o=0; gtk_label_set_text(l,out); g_free(out); return key; }
void gtk_trace_referencing(GtkWidget *w,gboolean trace){ (void)w;(void)trace; }
gboolean gtk_tree_view_column_get_cell_renderers(GtkTreeViewColumn *c){ (void)c; return FALSE; }
void gtk_tree_view_tree_to_widget_coords(GtkTreeView *tv,gint tx,gint ty,gint *wx,gint *wy){ (void)tv; if(wx)*wx=tx; if(wy)*wy=ty; }
void gtk_tree_view_widget_to_tree_coords(GtkTreeView *tv,gint wx,gint wy,gint *tx,gint *ty){ (void)tv; if(tx)*tx=wx; if(ty)*ty=wy; }
void gtk_text_layout_draw(GtkTextLayout *l,GtkWidget *w,GdkDrawable *d,GdkGC *gc,gint xo,gint yo,gint x,gint y,gint width,gint height,GList **widgets){ (void)l;(void)w;(void)d;(void)gc;(void)xo;(void)yo;(void)x;(void)y;(void)width;(void)height;(void)widgets; }
GtkWidget *gtk_theme_engine_get(const gchar *name){ (void)name; return NULL; }
gpointer gtk_theme_engine_ref(gpointer e){ return e; }
void gtk_theme_engine_unref(gpointer e){ (void)e; }

/* drag / selection / idle / timeout / quit / input / init hooks */
void gtk_drag_set_default_icon(GdkPixmap *p,GdkBitmap *m,GdkColor *fg,GdkColor *bg,gint x,gint y){ (void)p;(void)m;(void)fg;(void)bg;(void)x;(void)y; }
void gtk_drag_set_icon_pixmap(GdkDragContext *ctx,gpointer colormap,GdkPixmap *pixmap,GdkBitmap *mask,gint x,gint y){ (void)ctx;(void)colormap;(void)pixmap;(void)mask;(void)x;(void)y; }
void gtk_drag_source_set_icon(GtkWidget *w,gpointer cm,GdkPixmap *p,GdkBitmap *m){ (void)w;(void)cm;(void)p;(void)m; }
gboolean gtk_drag_dest_handle_event(GtkWidget *w,GdkEvent *ev){ (void)w;(void)ev; return FALSE; }
gboolean gtk_drag_source_handle_event(GtkWidget *w,GdkEvent *ev){ (void)w;(void)ev; return FALSE; }
void gtk_selection_clear(GtkWidget *w,GdkEventSelection *ev){ (void)w;(void)ev; }
void gtk_selection_incr_event(GdkWindow *w,GdkEventProperty *ev){ (void)w;(void)ev; }
void gtk_selection_notify(GtkWidget *w,GdkEventSelection *ev){ (void)w;(void)ev; }
void gtk_selection_property_notify(GtkWidget *w,GdkEventProperty *ev){ (void)w;(void)ev; }
void gtk_selection_request(GtkWidget *w,GdkEventSelection *ev){ (void)w;(void)ev; }

/* idle / timeout / quit / input registries */
typedef struct OkLSource { guint id; gpointer func,data,destroy; gint prio; gboolean active; } OkLSource;
static GList *g_ltimeouts,*g_lidles,*g_lquits,*g_linputs; static guint g_lsource_id=100;
static guint source_add(GList **list,gpointer func,gpointer data,gpointer destroy,gint prio){ OkLSource *s=g_new0(OkLSource,1); s->id=++g_lsource_id;s->func=func;s->data=data;s->destroy=destroy;s->prio=prio;s->active=1; *list=g_list_append(*list,s); return s->id; }
static gboolean source_remove(GList **list,guint id){ for(GList *l=*list;l;l=l->next){ OkLSource *s=l->data; if(s->id==id){ *list=g_list_remove(*list,s); if(s->destroy)((GtkDestroyNotify)s->destroy)(s->data); g_free(s); return TRUE; } } return FALSE; }
static gboolean source_remove_data(GList **list,gpointer data){ for(GList *l=*list;l;l=l->next){ OkLSource *s=l->data; if(s->data==data){ *list=g_list_remove(*list,s); if(s->destroy)((GtkDestroyNotify)s->destroy)(s->data); g_free(s); return TRUE; } } return FALSE; }
guint gtk_idle_add(gpointer func,gpointer data){ return source_add(&g_lidles,func,data,NULL,0); }
guint gtk_idle_add_full(gint prio,gpointer func,gpointer data,gpointer destroy){ return source_add(&g_lidles,func,data,destroy,prio); }
guint gtk_idle_add_priority(gint prio,gpointer func,gpointer data){ return source_add(&g_lidles,func,data,NULL,prio); }
gboolean gtk_idle_remove(guint id){ return source_remove(&g_lidles,id); }
void gtk_idle_remove_by_data(gpointer data){ source_remove_data(&g_lidles,data); }
guint gtk_timeout_add(guint32 interval,gpointer func,gpointer data){ (void)interval; return source_add(&g_ltimeouts,func,data,NULL,0); }
guint gtk_timeout_add_full(gint prio,guint32 interval,gpointer func,gpointer data,gpointer destroy){ return source_add(&g_ltimeouts,func,data,destroy,prio); }
gboolean gtk_timeout_remove(guint id){ return source_remove(&g_ltimeouts,id); }
guint gtk_input_add_full(gint source,gint cond,gpointer func,gpointer data,gpointer destroy){ return source_add(&g_linputs,func,data,destroy,source); }
void gtk_input_remove(guint id){ source_remove(&g_linputs,id); }
guint gtk_quit_add(guint main_level,gpointer func,gpointer data){ (void)main_level; return source_add(&g_lquits,func,data,NULL,0); }
guint gtk_quit_add_full(guint level,gpointer func,gpointer data,gpointer destroy){ return source_add(&g_lquits,func,data,destroy,(gint)level); }
void gtk_quit_add_destroy(guint level,GtkObject *obj){ (void)level; if(obj)gtk_object_destroy(obj); }
gboolean gtk_quit_remove(guint id){ return source_remove(&g_lquits,id); }
void gtk_quit_remove_by_data(gpointer data){ source_remove_data(&g_lquits,data); }
void gtk_init_add(gpointer func,gpointer data){ source_add(&g_lidles,func,data,NULL,0); }
gchar *gtk_set_locale(void){ return g_strdup("C"); }
void gtk_exit(gint code){ lset_p(NULL,"__x",GINT_TO_POINTER(code)); }
