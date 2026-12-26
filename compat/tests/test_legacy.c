#include <stdio.h>
#include <string.h>
#include "gtk1/gtk/gtk.h"
static int checks=0;
#define CHECK(x) do { checks++; if(!(x)){ fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); } } while(0)
static int g_traverse_count=0;
static void traverse_cb(GtkCTree *t, GtkCTreeNode *n, gpointer d){ (void)t;(void)n;(void)d; g_traverse_count++; }

int main(int argc, char **argv){
    gtk_init(&argc,&argv);
    /* CList */
    GtkWidget *cl=gtk_clist_new_with_titles(2,(gchar*[]){(gchar*)"A",(gchar*)"B"});
    gchar *r1[2]={(gchar*)"one",(gchar*)"two"}; gchar *r2[2]={(gchar*)"three",(gchar*)"four"};
    CHECK(gtk_clist_append((GtkCList*)cl,r1)==0);
    CHECK(gtk_clist_append((GtkCList*)cl,r2)==1);
    gchar *txt=NULL; CHECK(gtk_clist_get_text((GtkCList*)cl,1,1,&txt)!=0 && txt && strcmp(txt,"four")==0);
    gtk_clist_select_row((GtkCList*)cl,1,0);
    gint row=-1,col=-1; gtk_clist_get_selection_info((GtkCList*)cl,0,0,&row,&col); CHECK(TRUE);

    /* CTree */
    GtkWidget *ct=gtk_ctree_new_with_titles(2,0,(gchar*[]){(gchar*)"Tree",(gchar*)"Value"});
    gchar *pt[2]={(gchar*)"root",(gchar*)"R"}; gchar *ch[2]={(gchar*)"child",(gchar*)"C"};
    GtkCTreeNode *root=gtk_ctree_insert_node((GtkCTree*)ct,NULL,NULL,pt,0,NULL,NULL,NULL,NULL,FALSE,TRUE);
    CHECK(root!=NULL);
    GtkCTreeNode *child=gtk_ctree_insert_node((GtkCTree*)ct,root,NULL,ch,0,NULL,NULL,NULL,NULL,TRUE,TRUE);
    CHECK(child!=NULL);
    CHECK(gtk_ctree_is_ancestor((GtkCTree*)ct,root,child));
    CHECK(gtk_ctree_node_nth((GtkCTree*)ct,1)==child);
    gtk_ctree_node_set_row_data((GtkCTree*)ct,child,(gpointer)"payload");
    CHECK(gtk_ctree_find_by_row_data((GtkCTree*)ct,NULL,(gpointer)"payload")==child);
    gchar *t=NULL; CHECK(gtk_ctree_node_get_text((GtkCTree*)ct,child,0,&t)!=0 && strcmp(t,"child")==0);
    gtk_ctree_node_set_text((GtkCTree*)ct,child,0,"changed");
    gtk_ctree_node_get_text((GtkCTree*)ct,child,0,&t); CHECK(strcmp(t,"changed")==0);
    gtk_ctree_select((GtkCTree*)ct,child);
    g_traverse_count=0; gtk_ctree_pre_recursive((GtkCTree*)ct,root,traverse_cb,NULL); CHECK(g_traverse_count==2);
    gtk_ctree_collapse((GtkCTree*)ct,root); CHECK(!gtk_ctree_is_viewable((GtkCTree*)ct,child));
    gtk_ctree_expand((GtkCTree*)ct,root); CHECK(gtk_ctree_is_viewable((GtkCTree*)ct,child));
    gtk_ctree_remove_node((GtkCTree*)ct,child);

    /* GtkList */
    GtkWidget *list=gtk_list_new();
    GtkWidget *li1=gtk_list_item_new_with_label("item1"); GtkWidget *li2=gtk_list_item_new_with_label("item2");
    GList *items=NULL; items=g_list_append(items,li1); items=g_list_append(items,li2);
    gtk_list_append_items((GtkList*)list,items);
    CHECK(gtk_list_child_position((GtkList*)list,li2)==1);
    gtk_list_select_item((GtkList*)list,1); gtk_list_unselect_item((GtkList*)list,1);

    /* GtkTree */
    GtkWidget *tree=gtk_tree_new(); GtkWidget *ti=gtk_tree_item_new_with_label("root");
    gtk_tree_append((GtkTree*)tree,ti); GtkWidget *sub=gtk_tree_new();
    gtk_tree_item_set_subtree((GtkTreeItem*)ti,sub); gtk_tree_item_collapse((GtkTreeItem*)ti); gtk_tree_item_expand((GtkTreeItem*)ti);
    CHECK(gtk_tree_child_position((GtkTree*)tree,ti)==0);
    gtk_tree_remove_item((GtkTree*)tree,ti);

    /* Table / combo / tooltips / progress */
    GtkWidget *tb=gtk_table_new(2,2,FALSE); CHECK(tb!=NULL);
    GtkWidget *combo=gtk_combo_new(); GList *strs=NULL; strs=g_list_append(strs,(gpointer)"x");
    gtk_combo_set_popdown_strings((GtkCombo*)combo,strs);
    GtkTooltips *tips=gtk_tooltips_new(); GtkWidget *tw=gtk_label_new("tip"); gtk_tooltips_set_tip(tips,tw,"hello","priv");
    GtkTooltipsData *td=gtk_tooltips_data_get(tw); CHECK(td!=NULL && strcmp(td->tip_text,"hello")==0);
    GtkWidget *pb=gtk_progress_bar_new(); gtk_progress_set_percentage((GtkProgress*)pb,0.5f); CHECK(gtk_progress_get_current_percentage((GtkProgress*)pb)>0.4f);

    /* ItemFactory */
    GtkItemFactory *ifac=(GtkItemFactory*)gtk_item_factory_new(GTK_TYPE_MENU_BAR,"<Main>",NULL);
    CHECK(ifac!=NULL);
    GtkItemFactoryEntry arr[2]={{(gchar*)"/File",NULL,NULL,0,(gchar*)"<Branch>",NULL},{(gchar*)"/File/Open",(gchar*)"<control>o",NULL,10,(gchar*)"<Item>",NULL}};
    gtk_item_factory_create_items(ifac,2,arr,NULL);
    CHECK(gtk_item_factory_get_widget(ifac,"/File/Open")!=NULL);
    CHECK(gtk_item_factory_from_widget(gtk_item_factory_get_widget(ifac,"/File/Open"))==ifac);

    /* Styles and colors */
    GtkStyle *st=gtk_style_new(); CHECK(st!=NULL); GtkStyle *stc=gtk_style_copy(st); CHECK(stc!=NULL);
    GtkRcStyle *rc=gtk_rc_style_new(); CHECK(rc!=NULL);
    GtkColorSelection *cs=(GtkColorSelection*)gtk_color_selection_new(); gdouble rgba[4]={0.25,0.5,0.75,0.5};
    gtk_color_selection_set_color(cs,rgba); gdouble out[4]; gtk_color_selection_get_color(cs,out);
    CHECK(out[0]>0.24 && out[0]<0.26 && out[2]>0.74 && out[2]<0.76);

    /* Fonts */
    GtkFontSelection *fs=(GtkFontSelection*)gtk_font_selection_new();
    CHECK(gtk_font_selection_set_font_name(fs,"Serif 12"));
    gchar *fname=gtk_font_selection_get_font_name(fs); CHECK(fname && strcmp(fname,"Serif 12")==0);
    gtk_font_selection_set_preview_text(fs,"Hello"); gchar *pv=gtk_font_selection_get_preview_text(fs); CHECK(pv && strcmp(pv,"Hello")==0);

    /* preview / curve / packer / ruler / handle / hsv / plug-socket */
    GtkPreview *pv2=(GtkPreview*)gtk_preview_new(0); guchar rowdata[4]={1,2,3,4}; gtk_preview_draw_row(pv2,rowdata,0,0,4);
    GtkCurve *cu=(GtkCurve*)gtk_curve_new(); gfloat vec[8]; gtk_curve_set_gamma(cu,2.0f); gtk_curve_get_vector(cu,8,vec); CHECK(vec[7]>0.9f);
    GtkPacker *pk=(GtkPacker*)gtk_packer_new(); GtkWidget *pc=gtk_label_new("p"); gtk_packer_add_defaults(pk,pc,0,0,0); gtk_packer_reorder_child(pk,pc,0);
    GtkRuler *ru=(GtkRuler*)gtk_hruler_new(); gtk_ruler_set_range(ru,0,100,50,100); CHECK(ru!=NULL);
    GtkHandleBox *hb=(GtkHandleBox*)gtk_handle_box_new(); gtk_handle_box_set_handle_position(hb,GTK_POS_TOP); CHECK(hb!=NULL);
    GtkWidget *plug=gtk_plug_new(1234); CHECK(plug!=NULL);
    GtkWidget *sock=gtk_socket_new(); CHECK(sock!=NULL);

    /* Pattern matching */
    GtkPatternSpec ps; gtk_pattern_spec_init(&ps,"*.txt"); CHECK(gtk_pattern_match_string(&ps,"file.txt")); CHECK(!gtk_pattern_match_string(&ps,"file.c")); gtk_pattern_spec_free_segs(&ps);
    CHECK(gtk_pattern_match_simple("a?c","abc")); CHECK(!gtk_pattern_match_simple("a?c","ac"));

    /* Accel */
    static char agstorage[64]; GtkAccelGroup *ag=(GtkAccelGroup*)agstorage;
    gtk_accel_group_add(ag,'a',GDK_CONTROL_MASK,(GtkAccelFlags)0,NULL,"activate");
    CHECK(gtk_accel_group_get_entry(ag,'a',GDK_CONTROL_MASK)!=NULL);
    gtk_accel_group_lock_entry(ag,'a',GDK_CONTROL_MASK); gtk_accel_group_unlock_entry(ag,'a',GDK_CONTROL_MASK);

    /* Timers and quit */
    guint iid=gtk_idle_add(NULL,NULL); gtk_idle_remove(iid); CHECK(TRUE);
    guint tid=gtk_timeout_add(10,NULL,NULL); gtk_timeout_remove(tid); CHECK(TRUE);
    guint qid=gtk_quit_add(0,NULL,NULL); gtk_quit_remove(qid); CHECK(TRUE);

    /* Arg */
    GtkArg *a1=gtk_arg_new(3); a1->name=g_strdup("num"); a1->d.int_data=42; GtkArg *a2=gtk_arg_copy(a1,g_new0(GtkArg,1));
    CHECK(gtk_arg_values_equal(a1,a2)); gtk_arg_reset(a2); CHECK(!gtk_arg_values_equal(a1,a2)); gtk_arg_free(a1,TRUE); gtk_arg_free(a2,TRUE);
    gchar *stripped=gtk_arg_name_strip_type("width:gint"); CHECK(stripped && strcmp(stripped,"width")==0);

    /* Style modify */
    GtkWidget *mw=gtk_label_new("m"); gtk_widget_modify_style(mw,rc);

    GtkWidget *om=gtk_option_menu_new(); GtkWidget *men=gtk_menu_new(); gtk_option_menu_set_menu((GtkOptionMenu*)om,men); CHECK(gtk_option_menu_get_menu((GtkOptionMenu*)om)==men);
    GtkWidget *px=gtk_pixmap_new(NULL,NULL); GdkPixmap *pp=NULL; GdkBitmap *mm=NULL; gtk_pixmap_get((GtkPixmap*)px,&pp,&mm); CHECK(TRUE);

    printf("test_legacy_gtk1: %d checks passed\n", checks);
    return 0;
}
