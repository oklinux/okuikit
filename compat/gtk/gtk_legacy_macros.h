/* Common GTK1/GTK2 compatibility casts and constants layered on okuikit. */
#ifndef OKGTK_LEGACY_MACROS_H
#define OKGTK_LEGACY_MACROS_H
#ifndef GTK_OBJECT
#define GTK_OBJECT(obj) ((GtkObject *)(obj))
#endif
#ifndef GTK_WIDGET
#define GTK_WIDGET(w) ((GtkWidget *)(w))
#endif
#ifndef GTK_CONTAINER
#define GTK_CONTAINER(w) ((GtkContainer *)(w))
#endif
#define GTK_WINDOW(w) ((GtkWindow *)(w))
#define GTK_BIN(w) ((GtkBin *)(w))
#define GTK_BOX(w) ((GtkBox *)(w))
#define GTK_BUTTON(w) ((GtkButton *)(w))
#define GTK_TOGGLE_BUTTON(w) ((GtkToggleButton *)(w))
#define GTK_CHECK_BUTTON(w) ((GtkCheckButton *)(w))
#define GTK_RADIO_BUTTON(w) ((GtkRadioButton *)(w))
#define GTK_LABEL(w) ((GtkLabel *)(w))
#define GTK_ENTRY(w) ((GtkEntry *)(w))
#define GTK_MENU(w) ((GtkMenu *)(w))
#define GTK_MENU_ITEM(w) ((GtkMenuItem *)(w))
#define GTK_MENU_SHELL(w) ((GtkMenuShell *)(w))
#define GTK_TABLE(w) ((GtkTable *)(w))
#define GTK_NOTEBOOK(w) ((GtkNotebook *)(w))
#define GTK_FRAME(w) ((GtkFrame *)(w))
#define GTK_IMAGE(w) ((GtkImage *)(w))
#define GTK_DIALOG(w) ((GtkDialog *)(w))
#define GTK_CLIST(w) ((GtkCList *)(w))
#define GTK_CTREE(w) ((GtkCTree *)(w))
#define GTK_TREE(w) ((GtkTree *)(w))
#define GTK_LIST(w) ((GtkList *)(w))
#define GTK_TEXT(w) ((GtkText *)(w))
#define GTK_OBJECT_CAST(o) ((GtkObject *)(o))
#define GTK_WIDGET_CAST(w) ((GtkWidget *)(w))
#ifndef GTK_SELECTION_EXTENDED
#define GTK_SELECTION_EXTENDED 4
#endif
#ifndef GTK_TYPE_OBJECT
#define GTK_TYPE_OBJECT ((GType)22)
#endif
#define GTK_TYPE_WINDOW ((GtkType)3)
#define GTK_TYPE_BUTTON ((GtkType)4)
#define GTK_TYPE_TOGGLE_BUTTON ((GtkType)5)
#define GTK_TYPE_CHECK_BUTTON ((GtkType)6)
#define GTK_TYPE_RADIO_BUTTON ((GtkType)7)
#define GTK_TYPE_LABEL ((GtkType)8)
#define GTK_TYPE_ENTRY ((GtkType)9)
#define GTK_TYPE_BOX ((GtkType)10)
#define GTK_TYPE_TABLE ((GtkType)11)
#define GTK_TYPE_CONTAINER ((GtkType)12)
#define GTK_TYPE_MENU ((GtkType)13)
#define GTK_TYPE_MENU_ITEM ((GtkType)14)
#define GTK_TYPE_NOTEBOOK ((GtkType)15)
#define GTK_TYPE_CLIST ((GtkType)16)
#define GTK_TYPE_CTREE ((GtkType)17)
#define GTK_TYPE_TEXT ((GtkType)18)
#define GTK_TYPE_LIST ((GtkType)19)
#define GTK_TYPE_FRAME ((GtkType)20)
#define GTK_TYPE_DIALOG ((GtkType)21)
#define GTK_TYPE_SCROLLED_WINDOW ((GtkType)23)
#define GTK_TYPE_VIEWPORT ((GtkType)24)
#define GTK_TYPE_IMAGE ((GtkType)25)
#define GTK_TYPE_PROGRESS_BAR ((GtkType)26)
#define GTK_TYPE_ADJUSTMENT ((GtkType)27)
#define GTK_TYPE_TOOLTIPS ((GtkType)28)
#define GTK_SIGNAL_OFFSET (8 * sizeof(guint))
#define GTK_RUN_FIRST (1 << 0)
#define GTK_RUN_LAST (1 << 1)
#define GTK_RUN_BOTH (GTK_RUN_FIRST | GTK_RUN_LAST)
#define GTK_RUN_NO_RECURSE (1 << 2)
#define GTK_RUN_ACTION (1 << 3)
#define GTK_RUN_NO_HOOKS (1 << 4)
#define GTK_CALLBACK_DATA (1 << 0)
#define GTK_CALLBACK_RUN_INTERNAL (1 << 1)
#define GTK_CALLBACK_RUN_CLEANUP (1 << 2)
#define GTK_CALLBACK_RUN_FIRST (1 << 3)
#define GTK_CALLBACK_RUN_LAST (1 << 4)
#define GTK_CALLBACK_RUN_BOTH (GTK_CALLBACK_RUN_FIRST | GTK_CALLBACK_RUN_LAST)
#define GTK_CALLBACK_RUN_NO_RECURSE (1 << 5)
#define GTK_CALLBACK_RUN_NO_HOOKS (1 << 6)
#define GTK_CALLBACK_RUN_ACTION (1 << 7)
#define GTK_ARG_READABLE (1 << 0)
#define GTK_ARG_WRITABLE (1 << 1)
#define GTK_ARG_CONSTRUCT (1 << 2)
#define GTK_ARG_CONSTRUCT_ONLY (1 << 3)
#define GTK_ARG_CHILD_ARG (1 << 4)
#define GTK_TYPE_INVALID 0
#define GTK_TYPE_NONE 4
#define GTK_TYPE_CHAR 6
#define GTK_TYPE_UCHAR 7
#define GTK_TYPE_BOOL 8
#define GTK_TYPE_INT 9
#define GTK_TYPE_UINT 10
#define GTK_TYPE_LONG 11
#define GTK_TYPE_ULONG 12
#define GTK_TYPE_FLOAT 13
#define GTK_TYPE_DOUBLE 14
#define GTK_TYPE_STRING 16
#define GTK_TYPE_ENUM 17
#define GTK_TYPE_FLAGS 18
#define GTK_TYPE_BOXED 19
#define GTK_TYPE_POINTER 20
#define GTK_TYPE_FOREIGN 21
#define GTK_TYPE_CALLBACK 23
#define GTK_TYPE_SIGNAL 24
#define GTK_TYPE_ARGS 25
#define GTK_TYPE_TYPE 26

typedef void (*OkLegacyItemFactoryCallback)(gpointer, guint, GtkWidget*);
struct _GtkItemFactoryEntry { gchar *path; gchar *accelerator; OkLegacyItemFactoryCallback callback; guint callback_action; gchar *item_type; };
struct _GtkArg { GtkType type; gchar *name; union { gchar *string; gint int_data; guint uint_data; gpointer pointer_data; } d; };
#define GTK_CELL_EMPTY 0
#define GTK_CELL_TEXT 1
#define GTK_CELL_PIXMAP 2
#define GTK_CELL_PIXTEXT 3
#define GTK_CELL_WIDGET 4
#define GTK_VISIBILITY_NONE 0
#define GTK_VISIBILITY_PARTIAL 1
#define GTK_VISIBILITY_FULL 2
#define GTK_EXPAND 1
#define GTK_FILL 2
#define GTK_SHRINK 4
#define GTK_UPDATE_CONTINUOUS 0
#define GTK_UPDATE_DISCONTINUOUS 1
#define GTK_UPDATE_DELAYED 2
#define GTK_PROGRESS_LEFT_TO_RIGHT 0
#define GTK_PROGRESS_RIGHT_TO_LEFT 1
#define GTK_PROGRESS_BOTTOM_TO_TOP 2
#define GTK_PROGRESS_TOP_TO_BOTTOM 3
#define GTK_PROGRESS_CONTINUOUS 0
#define GTK_PROGRESS_DISCRETE 1
#define GTK_TOOLBAR_CHILD_SPACE 1
#define GTK_TOOLBAR_CHILD_BUTTON 2
#define GTK_TOOLBAR_CHILD_TOGGLEBUTTON 3
#define GTK_TOOLBAR_CHILD_RADIOBUTTON 4
#define GTK_TOOLBAR_CHILD_WIDGET 5
#endif
