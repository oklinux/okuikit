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
#ifndef GTK_WINDOW
#define GTK_WINDOW(w) ((GtkWindow *)(w))
#endif
#ifndef GTK_BIN
#define GTK_BIN(w) ((GtkBin *)(w))
#endif
#ifndef GTK_BOX
#define GTK_BOX(w) ((GtkBox *)(w))
#endif
#ifndef GTK_BUTTON
#define GTK_BUTTON(w) ((GtkButton *)(w))
#endif
#ifndef GTK_TOGGLE_BUTTON
#define GTK_TOGGLE_BUTTON(w) ((GtkToggleButton *)(w))
#endif
#ifndef GTK_CHECK_BUTTON
#define GTK_CHECK_BUTTON(w) ((GtkCheckButton *)(w))
#endif
#ifndef GTK_RADIO_BUTTON
#define GTK_RADIO_BUTTON(w) ((GtkRadioButton *)(w))
#endif
#ifndef GTK_LABEL
#define GTK_LABEL(w) ((GtkLabel *)(w))
#endif
#ifndef GTK_ENTRY
#define GTK_ENTRY(w) ((GtkEntry *)(w))
#endif
#ifndef GTK_MENU
#define GTK_MENU(w) ((GtkMenu *)(w))
#endif
#ifndef GTK_MENU_ITEM
#define GTK_MENU_ITEM(w) ((GtkMenuItem *)(w))
#endif
#ifndef GTK_MENU_SHELL
#define GTK_MENU_SHELL(w) ((GtkMenuShell *)(w))
#endif
#ifndef GTK_TABLE
#define GTK_TABLE(w) ((GtkTable *)(w))
#endif
#ifndef GTK_NOTEBOOK
#define GTK_NOTEBOOK(w) ((GtkNotebook *)(w))
#endif
#ifndef GTK_FRAME
#define GTK_FRAME(w) ((GtkFrame *)(w))
#endif
#ifndef GTK_IMAGE
#define GTK_IMAGE(w) ((GtkImage *)(w))
#endif
#ifndef GTK_DIALOG
#define GTK_DIALOG(w) ((GtkDialog *)(w))
#endif
#ifndef GTK_CLIST
#define GTK_CLIST(w) ((GtkCList *)(w))
#endif
#ifndef GTK_CTREE
#define GTK_CTREE(w) ((GtkCTree *)(w))
#endif
#ifndef GTK_TREE
#define GTK_TREE(w) ((GtkTree *)(w))
#endif
#ifndef GTK_LIST
#define GTK_LIST(w) ((GtkList *)(w))
#endif
#ifndef GTK_TEXT
#define GTK_TEXT(w) ((GtkText *)(w))
#endif
#ifndef GTK_OBJECT_CAST
#define GTK_OBJECT_CAST(o) ((GtkObject *)(o))
#endif
#ifndef GTK_WIDGET_CAST
#define GTK_WIDGET_CAST(w) ((GtkWidget *)(w))
#endif
#ifndef GTK_SELECTION_EXTENDED
#define GTK_SELECTION_EXTENDED 4
#endif
#ifndef GTK_TYPE_OBJECT
#define GTK_TYPE_OBJECT ((GType)22)
#endif
#ifndef GTK_TYPE_WINDOW
#define GTK_TYPE_WINDOW ((GtkType)3)
#endif
#ifndef GTK_TYPE_BUTTON
#define GTK_TYPE_BUTTON ((GtkType)4)
#endif
#ifndef GTK_TYPE_TOGGLE_BUTTON
#define GTK_TYPE_TOGGLE_BUTTON ((GtkType)5)
#endif
#ifndef GTK_TYPE_CHECK_BUTTON
#define GTK_TYPE_CHECK_BUTTON ((GtkType)6)
#endif
#ifndef GTK_TYPE_RADIO_BUTTON
#define GTK_TYPE_RADIO_BUTTON ((GtkType)7)
#endif
#ifndef GTK_TYPE_LABEL
#define GTK_TYPE_LABEL ((GtkType)8)
#endif
#ifndef GTK_TYPE_ENTRY
#define GTK_TYPE_ENTRY ((GtkType)9)
#endif
#ifndef GTK_TYPE_BOX
#define GTK_TYPE_BOX ((GtkType)10)
#endif
#ifndef GTK_TYPE_TABLE
#define GTK_TYPE_TABLE ((GtkType)11)
#endif
#ifndef GTK_TYPE_CONTAINER
#define GTK_TYPE_CONTAINER ((GtkType)12)
#endif
#ifndef GTK_TYPE_MENU
#define GTK_TYPE_MENU ((GtkType)13)
#endif
#ifndef GTK_TYPE_MENU_ITEM
#define GTK_TYPE_MENU_ITEM ((GtkType)14)
#endif
#ifndef GTK_TYPE_NOTEBOOK
#define GTK_TYPE_NOTEBOOK ((GtkType)15)
#endif
#ifndef GTK_TYPE_CLIST
#define GTK_TYPE_CLIST ((GtkType)16)
#endif
#ifndef GTK_TYPE_CTREE
#define GTK_TYPE_CTREE ((GtkType)17)
#endif
#ifndef GTK_TYPE_TEXT
#define GTK_TYPE_TEXT ((GtkType)18)
#endif
#ifndef GTK_TYPE_LIST
#define GTK_TYPE_LIST ((GtkType)19)
#endif
#ifndef GTK_TYPE_FRAME
#define GTK_TYPE_FRAME ((GtkType)20)
#endif
#ifndef GTK_TYPE_DIALOG
#define GTK_TYPE_DIALOG ((GtkType)21)
#endif
#ifndef GTK_TYPE_SCROLLED_WINDOW
#define GTK_TYPE_SCROLLED_WINDOW ((GtkType)23)
#endif
#ifndef GTK_TYPE_VIEWPORT
#define GTK_TYPE_VIEWPORT ((GtkType)24)
#endif
#ifndef GTK_TYPE_IMAGE
#define GTK_TYPE_IMAGE ((GtkType)25)
#endif
#ifndef GTK_TYPE_PROGRESS_BAR
#define GTK_TYPE_PROGRESS_BAR ((GtkType)26)
#endif
#ifndef GTK_TYPE_ADJUSTMENT
#define GTK_TYPE_ADJUSTMENT ((GtkType)27)
#endif
#ifndef GTK_TYPE_TOOLTIPS
#define GTK_TYPE_TOOLTIPS ((GtkType)28)
#endif
#ifndef GTK_SIGNAL_OFFSET
#define GTK_SIGNAL_OFFSET (8 * sizeof(guint))
#endif
#ifndef GTK_RUN_FIRST
#define GTK_RUN_FIRST (1 << 0)
#endif
#ifndef GTK_RUN_LAST
#define GTK_RUN_LAST (1 << 1)
#endif
#ifndef GTK_RUN_BOTH
#define GTK_RUN_BOTH (GTK_RUN_FIRST | GTK_RUN_LAST)
#endif
#ifndef GTK_RUN_NO_RECURSE
#define GTK_RUN_NO_RECURSE (1 << 2)
#endif
#ifndef GTK_RUN_ACTION
#define GTK_RUN_ACTION (1 << 3)
#endif
#ifndef GTK_RUN_NO_HOOKS
#define GTK_RUN_NO_HOOKS (1 << 4)
#endif
#ifndef GTK_CALLBACK_DATA
#define GTK_CALLBACK_DATA (1 << 0)
#endif
#ifndef GTK_CALLBACK_RUN_INTERNAL
#define GTK_CALLBACK_RUN_INTERNAL (1 << 1)
#endif
#ifndef GTK_CALLBACK_RUN_CLEANUP
#define GTK_CALLBACK_RUN_CLEANUP (1 << 2)
#endif
#ifndef GTK_CALLBACK_RUN_FIRST
#define GTK_CALLBACK_RUN_FIRST (1 << 3)
#endif
#ifndef GTK_CALLBACK_RUN_LAST
#define GTK_CALLBACK_RUN_LAST (1 << 4)
#endif
#ifndef GTK_CALLBACK_RUN_BOTH
#define GTK_CALLBACK_RUN_BOTH (GTK_CALLBACK_RUN_FIRST | GTK_CALLBACK_RUN_LAST)
#endif
#ifndef GTK_CALLBACK_RUN_NO_RECURSE
#define GTK_CALLBACK_RUN_NO_RECURSE (1 << 5)
#endif
#ifndef GTK_CALLBACK_RUN_NO_HOOKS
#define GTK_CALLBACK_RUN_NO_HOOKS (1 << 6)
#endif
#ifndef GTK_CALLBACK_RUN_ACTION
#define GTK_CALLBACK_RUN_ACTION (1 << 7)
#endif
#ifndef GTK_ARG_READABLE
#define GTK_ARG_READABLE (1 << 0)
#endif
#ifndef GTK_ARG_WRITABLE
#define GTK_ARG_WRITABLE (1 << 1)
#endif
#ifndef GTK_ARG_CONSTRUCT
#define GTK_ARG_CONSTRUCT (1 << 2)
#endif
#ifndef GTK_ARG_CONSTRUCT_ONLY
#define GTK_ARG_CONSTRUCT_ONLY (1 << 3)
#endif
#ifndef GTK_ARG_CHILD_ARG
#define GTK_ARG_CHILD_ARG (1 << 4)
#endif
#ifndef GTK_TYPE_INVALID
#define GTK_TYPE_INVALID 0
#endif
#ifndef GTK_TYPE_NONE
#define GTK_TYPE_NONE 4
#endif
#ifndef GTK_TYPE_CHAR
#define GTK_TYPE_CHAR 6
#endif
#ifndef GTK_TYPE_UCHAR
#define GTK_TYPE_UCHAR 7
#endif
#ifndef GTK_TYPE_BOOL
#define GTK_TYPE_BOOL 8
#endif
#ifndef GTK_TYPE_INT
#define GTK_TYPE_INT 9
#endif
#ifndef GTK_TYPE_UINT
#define GTK_TYPE_UINT 10
#endif
#ifndef GTK_TYPE_LONG
#define GTK_TYPE_LONG 11
#endif
#ifndef GTK_TYPE_ULONG
#define GTK_TYPE_ULONG 12
#endif
#ifndef GTK_TYPE_FLOAT
#define GTK_TYPE_FLOAT 13
#endif
#ifndef GTK_TYPE_DOUBLE
#define GTK_TYPE_DOUBLE 14
#endif
#ifndef GTK_TYPE_STRING
#define GTK_TYPE_STRING 16
#endif
#ifndef GTK_TYPE_ENUM
#define GTK_TYPE_ENUM 17
#endif
#ifndef GTK_TYPE_FLAGS
#define GTK_TYPE_FLAGS 18
#endif
#ifndef GTK_TYPE_BOXED
#define GTK_TYPE_BOXED 19
#endif
#ifndef GTK_TYPE_POINTER
#define GTK_TYPE_POINTER 20
#endif
#ifndef GTK_TYPE_FOREIGN
#define GTK_TYPE_FOREIGN 21
#endif
#ifndef GTK_TYPE_CALLBACK
#define GTK_TYPE_CALLBACK 23
#endif
#ifndef GTK_TYPE_SIGNAL
#define GTK_TYPE_SIGNAL 24
#endif
#ifndef GTK_TYPE_ARGS
#define GTK_TYPE_ARGS 25
#endif
#ifndef GTK_TYPE_TYPE
#define GTK_TYPE_TYPE 26
#endif

typedef void (*OkLegacyItemFactoryCallback)(gpointer, guint, GtkWidget*);
struct _GtkItemFactoryEntry { gchar *path; gchar *accelerator; OkLegacyItemFactoryCallback callback; guint callback_action; gchar *item_type; };
struct _GtkArg { GtkType type; gchar *name; union { gchar *string; gint int_data; guint uint_data; gpointer pointer_data; } d; };
#ifndef GTK_CELL_EMPTY
#define GTK_CELL_EMPTY 0
#endif
#ifndef GTK_CELL_TEXT
#define GTK_CELL_TEXT 1
#endif
#ifndef GTK_CELL_PIXMAP
#define GTK_CELL_PIXMAP 2
#endif
#ifndef GTK_CELL_PIXTEXT
#define GTK_CELL_PIXTEXT 3
#endif
#ifndef GTK_CELL_WIDGET
#define GTK_CELL_WIDGET 4
#endif
#ifndef GTK_VISIBILITY_NONE
#define GTK_VISIBILITY_NONE 0
#endif
#ifndef GTK_VISIBILITY_PARTIAL
#define GTK_VISIBILITY_PARTIAL 1
#endif
#ifndef GTK_VISIBILITY_FULL
#define GTK_VISIBILITY_FULL 2
#endif
#ifndef GTK_EXPAND
#define GTK_EXPAND 1
#endif
#ifndef GTK_FILL
#define GTK_FILL 2
#endif
#ifndef GTK_SHRINK
#define GTK_SHRINK 4
#endif
#ifndef GTK_UPDATE_CONTINUOUS
#define GTK_UPDATE_CONTINUOUS 0
#endif
#ifndef GTK_UPDATE_DISCONTINUOUS
#define GTK_UPDATE_DISCONTINUOUS 1
#endif
#ifndef GTK_UPDATE_DELAYED
#define GTK_UPDATE_DELAYED 2
#endif
#ifndef GTK_PROGRESS_LEFT_TO_RIGHT
#define GTK_PROGRESS_LEFT_TO_RIGHT 0
#endif
#ifndef GTK_PROGRESS_RIGHT_TO_LEFT
#define GTK_PROGRESS_RIGHT_TO_LEFT 1
#endif
#ifndef GTK_PROGRESS_BOTTOM_TO_TOP
#define GTK_PROGRESS_BOTTOM_TO_TOP 2
#endif
#ifndef GTK_PROGRESS_TOP_TO_BOTTOM
#define GTK_PROGRESS_TOP_TO_BOTTOM 3
#endif
#ifndef GTK_PROGRESS_CONTINUOUS
#define GTK_PROGRESS_CONTINUOUS 0
#endif
#ifndef GTK_PROGRESS_DISCRETE
#define GTK_PROGRESS_DISCRETE 1
#endif
#ifndef GTK_TOOLBAR_CHILD_SPACE
#define GTK_TOOLBAR_CHILD_SPACE 1
#endif
#ifndef GTK_TOOLBAR_CHILD_BUTTON
#define GTK_TOOLBAR_CHILD_BUTTON 2
#endif
#ifndef GTK_TOOLBAR_CHILD_TOGGLEBUTTON
#define GTK_TOOLBAR_CHILD_TOGGLEBUTTON 3
#endif
#ifndef GTK_TOOLBAR_CHILD_RADIOBUTTON
#define GTK_TOOLBAR_CHILD_RADIOBUTTON 4
#endif
#ifndef GTK_TOOLBAR_CHILD_WIDGET
#define GTK_TOOLBAR_CHILD_WIDGET 5
#endif
#endif
