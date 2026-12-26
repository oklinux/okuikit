#include <stdio.h>
#include <string.h>
#include "gtk2/gtk/gtk.h"
static int checks=0;
#define CHECK(x) do { checks++; if(!(x)){ fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); } } while(0)
static int g_activate_count=0;
static void on_action(GtkAction *a, gpointer d){ (void)a;(void)d; g_activate_count++; }

int main(int argc, char **argv){
    gtk_init(&argc,&argv);
    /* Actions */
    GtkWidget *act=gtk_action_new("Open","Open","Open file","document-open");
    CHECK(act!=NULL && strcmp(gtk_action_get_name((GtkAction*)act),"Open")==0);
    gtk_action_set_sensitive((GtkAction*)act,FALSE); CHECK(!gtk_action_is_sensitive((GtkAction*)act));
    gtk_action_set_sensitive((GtkAction*)act,TRUE);
    gtk_action_set_tooltip((GtkAction*)act,"tip"); CHECK(strcmp(gtk_action_get_tooltip((GtkAction*)act),"tip")==0);
    GtkActionGroup *agp=(GtkActionGroup*)gtk_action_group_new("grp");
    gtk_action_group_add_action(agp,(GtkAction*)act);
    CHECK(gtk_action_group_get_action(agp,"Open")==(GtkAction*)act);
    CHECK(g_list_length(gtk_action_group_list_actions(agp))==1);
    GtkActionEntry entries[1]={{"Quit","Quit","Quit app","window-close",on_action,NULL}};
    gtk_action_group_add_actions(agp,entries,1,NULL);
    GtkAction *quit=gtk_action_group_get_action(agp,"Quit"); CHECK(quit!=NULL);
    gtk_action_activate(quit); CHECK(g_activate_count==1);
    GtkWidget *tg=gtk_toggle_action_new("T","Toggle","tip","stock");
    CHECK(!gtk_toggle_action_get_active((GtkAction*)tg)); gtk_toggle_action_set_active((GtkAction*)tg,TRUE); CHECK(gtk_toggle_action_get_active((GtkAction*)tg));
    GtkWidget *rg=gtk_radio_action_new("R","Radio","tip","stock",7);
    CHECK(gtk_radio_action_get_current_value((GtkAction*)rg)==7);
    GtkWidget *ui=gtk_ui_manager_new(); gtk_ui_manager_insert_action_group(ui,agp,0);
    CHECK(g_list_length(gtk_ui_manager_get_action_groups(ui))==1);
    CHECK(gtk_ui_manager_get_action(ui,"Open")!=(GtkAction*)NULL);
    CHECK(gtk_ui_manager_get_widget(ui,"/File/Open")!=NULL);

    /* ColorSelection GTK2 */
    GtkColorSelection *cs=(GtkColorSelection*)gtk_color_selection_new();
    GdkColor col={0,0x1111,0x2222,0x3333}; gtk_color_selection_set_current_color(cs,&col);
    GdkColor got; gtk_color_selection_get_current_color(cs,&got); CHECK(got.red==0x1111 && got.blue==0x3333);
    gtk_color_selection_set_has_opacity_control(cs,TRUE); CHECK(gtk_color_selection_get_has_opacity_control(cs));
    GtkWidget *cd=gtk_color_selection_dialog_new("Pick"); CHECK(gtk_color_selection_dialog_get_color_selection(cd)!=NULL);

    /* Font selection */
    GtkFontSelection *fs=(GtkFontSelection*)gtk_font_selection_new();
    CHECK(gtk_font_selection_set_font_name(fs,"Serif 12"));
    gchar *fname=gtk_font_selection_get_font_name(fs); CHECK(fname && strcmp(fname,"Serif 12")==0);
    CHECK(gtk_font_selection_get_size(fs)>0);

    /* combo box text/entry */
    GtkWidget *cb=gtk_combo_box_new_text(); gtk_combo_box_append_text((GtkComboBox*)cb,"a"); gtk_combo_box_append_text((GtkComboBox*)cb,"b");
    gtk_combo_box_set_active((GtkComboBox*)cb,1); gchar *at=gtk_combo_box_get_active_text((GtkComboBox*)cb); CHECK(at && strcmp(at,"b")==0);
    GtkWidget *cbe=gtk_combo_box_entry_new_text(); gtk_combo_box_entry_set_text_column((GtkComboBoxEntry*)cbe,0); CHECK(gtk_combo_box_entry_get_text_column((GtkComboBoxEntry*)cbe)==0);

    /* image menu item / option menu / pixmap */
    GtkWidget *imi=gtk_image_menu_item_new_with_label("Item"); GtkWidget *im=gtk_image_new_from_icon_name("document-open",GTK_ICON_SIZE_BUTTON);
    gtk_image_menu_item_set_image((GtkImageMenuItem*)imi,im); CHECK(gtk_image_menu_item_get_image((GtkImageMenuItem*)imi)==im);
    GtkWidget *ru=(GtkWidget*)gtk_hruler_new(); gtk_ruler_set_range((GtkRuler*)ru,0,100,50,100); double lo=0,up=0,pos=0,max=0; gtk_ruler_get_range((GtkRuler*)ru,&lo,&up,&pos,&max); CHECK(up==100 && pos==50);
    GtkWidget *hb=gtk_handle_box_new(); gtk_handle_box_set_handle_position((GtkHandleBox*)hb,GTK_POS_TOP); CHECK(gtk_handle_box_get_handle_position((GtkHandleBox*)hb)==GTK_POS_TOP);
    GtkWidget *hv=gtk_hsv_new(); gtk_hsv_set_color((GtkHSV*)hv,0.1,0.2,0.3); double hh=0,ss=0,vv=0; gtk_hsv_get_color((GtkHSV*)hv,&hh,&ss,&vv); CHECK(vv>0.29 && vv<0.31);
    GtkWidget *plug=gtk_plug_new(1234); CHECK(gtk_plug_get_id(plug)==1234);
    GtkWidget *sock=gtk_socket_new(); gtk_socket_add_id(sock,4321); CHECK(gtk_socket_get_id(sock)==4321);

    /* table getters / range policy / button box */
    GtkWidget *tb=gtk_table_new(2,2,TRUE); CHECK(gtk_table_get_homogeneous((GtkTable*)tb));
    gtk_range_set_update_policy((GtkRange*)tb,GTK_UPDATE_CONTINUOUS); CHECK(gtk_range_get_update_policy((GtkRange*)tb)==GTK_UPDATE_CONTINUOUS);
    GtkWidget *bb=gtk_hbutton_box_new(); gtk_hbutton_box_set_spacing_default(5); CHECK(gtk_hbutton_box_get_spacing_default()==5);

    /* Status icon / stock / recent */
    GtkWidget *si=gtk_status_icon_new(); gtk_status_icon_set_title(si,"Title"); CHECK(strcmp(gtk_status_icon_get_title(si),"Title")==0);
    gtk_status_icon_set_tooltip_text(si,"Tip"); CHECK(strcmp(gtk_status_icon_get_tooltip_text(si),"Tip")==0);
    gtk_status_icon_set_visible(si,FALSE); CHECK(!gtk_status_icon_get_visible(si));
    GtkStockItem sti={(gchar*)"my-stock",(gchar*)"My Stock",0,'m',NULL}; gtk_stock_add(&sti,1); GtkStockItem found; CHECK(gtk_stock_lookup("my-stock",&found));
    GtkRecentManager *rm=gtk_recent_manager_get_for_screen(NULL); gtk_recent_manager_set_limit(rm,12); CHECK(gtk_recent_manager_get_limit(rm)==12);

    /* style colors/widget modifiers */
    GtkStyle *st=gtk_style_new(); GdkColor c; CHECK(gtk_style_lookup_color(st,"black",&c));
    GtkWidget *mw=gtk_label_new("m"); GdkColor red={0,0xffff,0,0}; gtk_widget_modify_fg(mw,GTK_STATE_NORMAL,&red);
    CHECK(!gtk_widget_has_rc_style(mw));
    gtk_widget_modify_style(mw,gtk_rc_style_new());
    GdkColor red2={0,0xffff,0,0}; gtk_widget_modify_fg(mw,GTK_STATE_NORMAL,&red2);

    printf("test_legacy_gtk2: %d checks passed\n", checks);
    return 0;
}
