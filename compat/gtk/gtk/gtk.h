#ifndef OKGTK_GTK_H
#define OKGTK_GTK_H

#include <glib.h>
#include <glib-object.h>
#include <cairo.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GTK_MAJOR_VERSION 3
#define GTK_MINOR_VERSION 24
#define GTK_MICRO_VERSION 0
#define GTK_CHECK_VERSION(x, y, z) \
    ((GTK_MAJOR_VERSION > (x)) || \
     (GTK_MAJOR_VERSION == (x) && GTK_MINOR_VERSION > (y)) || \
     (GTK_MAJOR_VERSION == (x) && GTK_MINOR_VERSION == (y) && GTK_MICRO_VERSION >= (z)))

typedef struct _GtkWidget GtkWidget;
typedef GtkWidget GtkWindow;
typedef GtkWidget GtkContainer;
typedef GtkWidget GtkBin;
typedef GtkWidget GtkBox;
typedef GtkWidget GtkGrid;
typedef GtkWidget GtkFixed;
typedef GtkWidget GtkOverlay;
typedef GtkWidget GtkScrolledWindow;
typedef GtkWidget GtkLabel;
typedef GtkWidget GtkButton;
typedef GtkWidget GtkToggleButton;
typedef GtkWidget GtkCheckButton;
typedef GtkWidget GtkRadioButton;
typedef GtkWidget GtkEntry;
typedef GtkWidget GtkEditable;
typedef GtkWidget GtkSwitch;
typedef GtkWidget GtkProgressBar;
typedef GtkWidget GtkRange;
typedef GtkWidget GtkScale;
typedef GtkWidget GtkSeparator;
typedef GtkWidget GtkNotebook;
typedef GtkWidget GtkComboBox;
typedef GtkWidget GtkComboBoxText;
typedef GtkWidget GtkFrame;
typedef GtkWidget GtkImage;
typedef GtkWidget GtkDialog;
typedef GtkWidget GtkMessageDialog;
typedef GtkWidget GtkExpander;
typedef GtkWidget GtkOverlay;
typedef GtkWidget GtkApplicationWindow;
typedef GtkWidget GtkRevealer;
typedef GtkWidget GtkStack;
typedef GtkWidget GtkStackSwitcher;
typedef GtkWidget GtkHeaderBar;
typedef GtkWidget GtkSpinButton;
typedef GtkWidget GtkTreeView;
typedef GtkWidget GtkTextView;
typedef GtkWidget GtkPaned;
typedef GtkWidget GtkListBox;
typedef GtkWidget GtkListBoxRow;
typedef GtkWidget GtkFlowBox;
typedef GtkWidget GtkFlowBoxChild;
typedef GtkWidget GtkActionBar;
typedef GtkWidget GtkInfoBar;
typedef GtkWidget GtkSearchBar;
typedef GtkWidget GtkSearchEntry;
typedef GtkWidget GtkSpinner;
typedef GtkWidget GtkLevelBar;
typedef GtkWidget GtkStatusbar;
typedef GtkWidget GtkMenuShell;
typedef GtkWidget GtkMenuBar;
typedef GtkWidget GtkMenu;
typedef GtkWidget GtkMenuItem;
typedef GtkWidget GtkCheckMenuItem;
typedef GtkWidget GtkRadioMenuItem;
typedef GtkWidget GtkSeparatorMenuItem;
typedef GtkWidget GtkImageMenuItem;
typedef GtkWidget GtkMenuButton;
typedef GtkWidget GtkToolbar;
typedef GtkWidget GtkToolItem;
typedef GtkWidget GtkToolButton;
typedef GtkWidget GtkToggleToolButton;
typedef GtkWidget GtkMenuToolButton;
typedef GtkWidget GtkSeparatorToolItem;
typedef GtkWidget GtkDrawingArea;
typedef GtkWidget GtkPopover;
typedef GtkWidget GtkCalendar;
typedef GtkWidget GtkColorButton;
typedef GtkWidget GtkFontButton;
typedef GtkWidget GtkLinkButton;
typedef GtkWidget GtkButtonBox;
typedef GtkWidget GtkAspectFrame;
typedef GtkWidget GtkEventBox;
typedef GtkWidget GtkViewport;
typedef GtkWidget GtkArrow;
typedef GtkWidget GtkScaleButton;
typedef GtkWidget GtkVolumeButton;
typedef GtkWidget GtkRadioToolButton;
typedef GtkWidget GtkPopoverMenu;
typedef GtkWidget GtkAboutDialog;
typedef GtkWidget GtkLayout;
typedef GtkWidget GtkFileChooserDialog;
typedef GtkWidget GtkFileChooserButton;
typedef struct _GtkFileFilter GtkFileFilter;
typedef struct _GtkSizeGroup GtkSizeGroup;
typedef struct _GtkEntryCompletion GtkEntryCompletion;

typedef struct _GtkAdjustment GtkAdjustment;
typedef struct _GtkListStore GtkListStore;
typedef struct _GtkTreeStore GtkTreeStore;
typedef struct _GtkTextBuffer GtkTextBuffer;
typedef struct _GtkTextTagTable GtkTextTagTable;
typedef struct _GtkTextMark GtkTextMark;
typedef struct _GtkTreeModel GtkTreeModel;
typedef struct _GtkTreePath GtkTreePath;
typedef struct _GtkTreeViewColumn GtkTreeViewColumn;
typedef struct _GtkTreeSelection GtkTreeSelection;
typedef struct _GtkCellRenderer GtkCellRenderer;
typedef struct _GtkFileChooser GtkFileChooser;
typedef struct _GtkFileFilter GtkFileFilter;
typedef struct _GtkAccelGroup GtkAccelGroup;
typedef struct _PangoFontDescription PangoFontDescription;

/* GtkTreeIter / GtkTextIter are stack allocated by GTK applications. */
typedef struct _GtkTreeIter {
    gint stamp;
    gint row;
} GtkTreeIter;

typedef struct _GtkTextIter {
    GtkTextBuffer *buffer;
    gint offset;
} GtkTextIter;

typedef struct _GdkRectangle {
    gint x, y;
    gint width, height;
} GdkRectangle;

typedef struct _GtkStyleContext GtkStyleContext;
typedef struct _GtkApplication GtkApplication;
typedef GtkApplication GApplication;

typedef struct _GdkWindow GdkWindow;
typedef struct _GdkDevice GdkDevice;
typedef struct _GdkDisplay GdkDisplay;
typedef struct _GdkScreen GdkScreen;
typedef union _GdkEvent GdkEvent;
typedef struct _GdkEventAny GdkEventAny;
typedef struct _GdkEventButton GdkEventButton;
typedef struct _GdkEventMotion GdkEventMotion;
typedef struct _GdkEventKey GdkEventKey;
typedef struct _GdkEventScroll GdkEventScroll;
typedef struct _GdkEventConfigure GdkEventConfigure;

typedef enum {
    GDK_NOTHING = -1,
    GDK_DELETE = 0,
    GDK_DESTROY = 1,
    GDK_EXPOSE = 2,
    GDK_MOTION_NOTIFY = 3,
    GDK_BUTTON_PRESS = 4,
    GDK_2BUTTON_PRESS = 5,
    GDK_3BUTTON_PRESS = 6,
    GDK_BUTTON_RELEASE = 7,
    GDK_KEY_PRESS = 8,
    GDK_KEY_RELEASE = 9,
    GDK_ENTER_NOTIFY = 10,
    GDK_LEAVE_NOTIFY = 11,
    GDK_FOCUS_CHANGE = 12,
    GDK_CONFIGURE = 13,
    GDK_MAP = 14,
    GDK_UNMAP = 15,
    GDK_SCROLL = 31,
    GDK_WINDOW_STATE = 32
} GdkEventType;

typedef enum {
    GDK_SCROLL_UP,
    GDK_SCROLL_DOWN,
    GDK_SCROLL_LEFT,
    GDK_SCROLL_RIGHT,
    GDK_SCROLL_SMOOTH
} GdkScrollDirection;

struct _GdkEventAny { GdkEventType type; GdkWindow *window; gint8 send_event; };
struct _GdkEventButton {
    GdkEventType type;
    GdkWindow *window;
    gint8 send_event;
    guint32 time;
    gdouble x, y;
    gdouble *axes;
    guint state;
    guint button;
    GdkDevice *device;
    gdouble x_root, y_root;
};
struct _GdkEventMotion {
    GdkEventType type;
    GdkWindow *window;
    gint8 send_event;
    guint32 time;
    gdouble x, y;
    gdouble *axes;
    guint state;
    gint16 is_hint;
    GdkDevice *device;
    gdouble x_root, y_root;
};
struct _GdkEventKey {
    GdkEventType type;
    GdkWindow *window;
    gint8 send_event;
    guint32 time;
    guint state;
    guint keyval;
    gint length;
    gchar *string;
    guint16 hardware_keycode;
    guint8 group;
};
struct _GdkEventScroll {
    GdkEventType type;
    GdkWindow *window;
    gint8 send_event;
    guint32 time;
    gdouble x, y;
    guint state;
    GdkScrollDirection direction;
    GdkDevice *device;
    gdouble x_root, y_root;
};
struct _GdkEventConfigure {
    GdkEventType type;
    GdkWindow *window;
    gint8 send_event;
    gint x, y, width, height;
};
union _GdkEvent {
    GdkEventType type;
    GdkEventAny any;
    GdkEventButton button;
    GdkEventMotion motion;
    GdkEventKey key;
    GdkEventScroll scroll;
    GdkEventConfigure configure;
};
typedef GdkRectangle GtkAllocation;
typedef struct _GdkCursor GdkCursor;
typedef enum { GDK_COLORSPACE_RGB } GdkColorspace;
typedef struct _GdkPixbuf GdkPixbuf;
typedef GdkPixbuf GdkPixbufAnimation;
typedef struct _GdkColor { guint32 pixel; guint16 red, green, blue; } GdkColor;
typedef struct _GdkRGBA { gdouble red, green, blue, alpha; } GdkRGBA;

typedef enum {
    GTK_WINDOW_TOPLEVEL,
    GTK_WINDOW_POPUP
} GtkWindowType;

typedef enum {
    GTK_WIN_POS_NONE,
    GTK_WIN_POS_CENTER,
    GTK_WIN_POS_MOUSE,
    GTK_WIN_POS_CENTER_ALWAYS,
    GTK_WIN_POS_CENTER_ON_PARENT
} GtkWindowPosition;

typedef enum {
    GTK_ORIENTATION_HORIZONTAL = 0,
    GTK_ORIENTATION_VERTICAL = 1
} GtkOrientation;

typedef enum {
    GTK_ALIGN_FILL,
    GTK_ALIGN_START,
    GTK_ALIGN_END,
    GTK_ALIGN_CENTER,
    GTK_ALIGN_BASELINE
} GtkAlign;

typedef enum {
    GTK_RELIEF_NORMAL,
    GTK_RELIEF_HALF,
    GTK_RELIEF_NONE
} GtkReliefStyle;

typedef enum {
    GTK_POS_LEFT,
    GTK_POS_RIGHT,
    GTK_POS_TOP,
    GTK_POS_BOTTOM
} GtkPositionType;

typedef enum {
    GTK_JUSTIFY_LEFT,
    GTK_JUSTIFY_RIGHT,
    GTK_JUSTIFY_CENTER,
    GTK_JUSTIFY_FILL
} GtkJustification;

typedef enum {
    GTK_SHADOW_NONE,
    GTK_SHADOW_IN,
    GTK_SHADOW_OUT,
    GTK_SHADOW_ETCHED_IN,
    GTK_SHADOW_ETCHED_OUT
} GtkShadowType;

typedef enum {
    GTK_MESSAGE_INFO,
    GTK_MESSAGE_WARNING,
    GTK_MESSAGE_QUESTION,
    GTK_MESSAGE_ERROR,
    GTK_MESSAGE_OTHER
} GtkMessageType;

typedef enum {
    GTK_BUTTONS_NONE,
    GTK_BUTTONS_OK,
    GTK_BUTTONS_CLOSE,
    GTK_BUTTONS_CANCEL,
    GTK_BUTTONS_YES_NO,
    GTK_BUTTONS_OK_CANCEL
} GtkButtonsType;

typedef enum {
    GTK_RESPONSE_NONE = -1,
    GTK_RESPONSE_REJECT = -2,
    GTK_RESPONSE_ACCEPT = -3,
    GTK_RESPONSE_DELETE_EVENT = -4,
    GTK_RESPONSE_OK = -5,
    GTK_RESPONSE_CANCEL = -6,
    GTK_RESPONSE_CLOSE = -7,
    GTK_RESPONSE_YES = -8,
    GTK_RESPONSE_NO = -9,
    GTK_RESPONSE_APPLY = -10,
    GTK_RESPONSE_HELP = -11
} GtkResponseType;

typedef enum {
    GTK_DIALOG_MODAL = 1 << 0,
    GTK_DIALOG_DESTROY_WITH_PARENT = 1 << 1,
    GTK_DIALOG_USE_HEADER_BAR = 1 << 2
} GtkDialogFlags;

typedef enum {
    GTK_POLICY_ALWAYS,
    GTK_POLICY_AUTOMATIC,
    GTK_POLICY_NEVER,
    GTK_POLICY_EXTERNAL
} GtkPolicyType;

typedef enum {
    GTK_SELECTION_NONE,
    GTK_SELECTION_SINGLE,
    GTK_SELECTION_BROWSE,
    GTK_SELECTION_MULTIPLE
} GtkSelectionMode;

typedef enum {
    GTK_ICON_SIZE_INVALID,
    GTK_ICON_SIZE_MENU,
    GTK_ICON_SIZE_SMALL_TOOLBAR,
    GTK_ICON_SIZE_LARGE_TOOLBAR,
    GTK_ICON_SIZE_BUTTON,
    GTK_ICON_SIZE_DND,
    GTK_ICON_SIZE_DIALOG
} GtkIconSize;

typedef enum {
    GTK_SPIN_STEP_FORWARD,
    GTK_SPIN_STEP_BACKWARD,
    GTK_SPIN_PAGE_FORWARD,
    GTK_SPIN_PAGE_BACKWARD,
    GTK_SPIN_HOME,
    GTK_SPIN_END,
    GTK_SPIN_USER_DEFINED
} GtkSpinType;

typedef enum {
    GTK_PACK_START,
    GTK_PACK_END
} GtkPackType;

typedef enum {
    GTK_INPUT_PURPOSE_FREE_FORM,
    GTK_INPUT_PURPOSE_DIGITS,
    GTK_INPUT_PURPOSE_NUMBER
} GtkInputPurpose;

typedef enum {
    GTK_WRAP_NONE,
    GTK_WRAP_CHAR,
    GTK_WRAP_WORD,
    GTK_WRAP_WORD_CHAR
} GtkWrapMode;

typedef enum {
    GTK_TREE_VIEW_COLUMN_GROW_ONLY,
    GTK_TREE_VIEW_COLUMN_AUTOSIZE,
    GTK_TREE_VIEW_COLUMN_FIXED
} GtkTreeViewColumnSizing;

typedef enum {
    GTK_TREE_VIEW_GRID_LINES_NONE,
    GTK_TREE_VIEW_GRID_LINES_HORIZONTAL,
    GTK_TREE_VIEW_GRID_LINES_VERTICAL,
    GTK_TREE_VIEW_GRID_LINES_BOTH
} GtkTreeViewGridLines;

typedef enum {
    G_APPLICATION_FLAGS_NONE = 0,
    G_APPLICATION_DEFAULT_FLAGS = 0,
    G_APPLICATION_IS_SERVICE = 1 << 0,
    G_APPLICATION_IS_LAUNCHER = 1 << 1,
    G_APPLICATION_HANDLES_OPEN = 1 << 2,
    G_APPLICATION_HANDLES_COMMAND_LINE = 1 << 3,
    G_APPLICATION_NON_UNIQUE = 1 << 4
} GApplicationFlags;

#define GDK_BUTTON_PRESS_MASK (1 << 8)
#define GDK_BUTTON_RELEASE_MASK (1 << 9)
#define GDK_POINTER_MOTION_MASK (1 << 6)
#define GDK_KEY_PRESS_MASK (1 << 0)
#define GDK_KEY_RELEASE_MASK (1 << 1)
#define GDK_STRUCTURE_MASK (1 << 5)
#define GDK_SHIFT_MASK (1 << 0)
#define GDK_LOCK_MASK (1 << 1)
#define GDK_CONTROL_MASK (1 << 2)
#define GDK_MOD1_MASK (1 << 3)
#define GDK_BUTTON1_MASK (1 << 8)
#define GDK_BUTTON2_MASK (1 << 9)
#define GDK_BUTTON3_MASK (1 << 10)
#define GDK_KEY_Escape 0xff1b
#define GDK_KEY_Tab 0xff09
#define GDK_KEY_Return 0xff0d
#define GDK_KEY_BackSpace 0xff08
#define GDK_KEY_Delete 0xffff
#define GDK_KEY_Left 0xff51
#define GDK_KEY_Up 0xff52
#define GDK_KEY_Right 0xff53
#define GDK_KEY_Down 0xff54
#define GDK_KEY_Home 0xff50
#define GDK_KEY_End 0xff57
#define GDK_KEY_Page_Up 0xff55
#define GDK_KEY_Page_Down 0xff56
#define GDK_KEY_space 0x20

/* cast macros (all widget subtypes are simulated by the same structure) */
#define GTK_WIDGET(obj) ((GtkWidget *)(obj))
#define GTK_WINDOW(obj) ((GtkWindow *)(obj))
#define GTK_CONTAINER(obj) ((GtkContainer *)(obj))
#define GTK_BIN(obj) ((GtkBin *)(obj))
#define GTK_BOX(obj) ((GtkBox *)(obj))
#define GTK_GRID(obj) ((GtkGrid *)(obj))
#define GTK_FIXED(obj) ((GtkFixed *)(obj))
#define GTK_OVERLAY(obj) ((GtkOverlay *)(obj))
#define GTK_SCROLLED_WINDOW(obj) ((GtkScrolledWindow *)(obj))
#define GTK_FRAME(obj) ((GtkFrame *)(obj))
#define GTK_LABEL(obj) ((GtkLabel *)(obj))
#define GTK_BUTTON(obj) ((GtkButton *)(obj))
#define GTK_TOGGLE_BUTTON(obj) ((GtkToggleButton *)(obj))
#define GTK_CHECK_BUTTON(obj) ((GtkCheckButton *)(obj))
#define GTK_RADIO_BUTTON(obj) ((GtkRadioButton *)(obj))
#define GTK_ENTRY(obj) ((GtkEntry *)(obj))
#define GTK_EDITABLE(obj) ((GtkEditable *)(obj))
#define GTK_SWITCH(obj) ((GtkSwitch *)(obj))
#define GTK_PROGRESS_BAR(obj) ((GtkProgressBar *)(obj))
#define GTK_RANGE(obj) ((GtkRange *)(obj))
#define GTK_SCALE(obj) ((GtkScale *)(obj))
#define GTK_SEPARATOR(obj) ((GtkSeparator *)(obj))
#define GTK_NOTEBOOK(obj) ((GtkNotebook *)(obj))
#define GTK_COMBO_BOX(obj) ((GtkComboBox *)(obj))
#define GTK_COMBO_BOX_TEXT(obj) ((GtkComboBoxText *)(obj))
#define GTK_IMAGE(obj) ((GtkImage *)(obj))
#define GTK_EXPANDER(obj) ((GtkExpander *)(obj))
#define GTK_REVEALER(obj) ((GtkRevealer *)(obj))
#define GTK_STACK(obj) ((GtkStack *)(obj))
#define GTK_STACK_SWITCHER(obj) ((GtkStackSwitcher *)(obj))
#define GTK_HEADER_BAR(obj) ((GtkHeaderBar *)(obj))
#define GTK_SPIN_BUTTON(obj) ((GtkSpinButton *)(obj))
#define GTK_TREE_VIEW(obj) ((GtkTreeView *)(obj))
#define GTK_TEXT_VIEW(obj) ((GtkTextView *)(obj))
#define GTK_PANED(obj) ((GtkPaned *)(obj))
#define GTK_LIST_BOX(obj) ((GtkListBox *)(obj))
#define GTK_LIST_BOX_ROW(obj) ((GtkListBoxRow *)(obj))
#define GTK_FLOW_BOX(obj) ((GtkFlowBox *)(obj))
#define GTK_FLOW_BOX_CHILD(obj) ((GtkFlowBoxChild *)(obj))
#define GTK_ACTION_BAR(obj) ((GtkActionBar *)(obj))
#define GTK_INFO_BAR(obj) ((GtkInfoBar *)(obj))
#define GTK_SEARCH_BAR(obj) ((GtkSearchBar *)(obj))
#define GTK_SEARCH_ENTRY(obj) ((GtkSearchEntry *)(obj))
#define GTK_SPINNER(obj) ((GtkSpinner *)(obj))
#define GTK_LEVEL_BAR(obj) ((GtkLevelBar *)(obj))
#define GTK_STATUSBAR(obj) ((GtkStatusbar *)(obj))
#define GTK_MENU_SHELL(obj) ((GtkMenuShell *)(obj))
#define GTK_MENU_BAR(obj) ((GtkMenuBar *)(obj))
#define GTK_MENU(obj) ((GtkMenu *)(obj))
#define GTK_MENU_ITEM(obj) ((GtkMenuItem *)(obj))
#define GTK_CHECK_MENU_ITEM(obj) ((GtkCheckMenuItem *)(obj))
#define GTK_RADIO_MENU_ITEM(obj) ((GtkRadioMenuItem *)(obj))
#define GTK_SEPARATOR_MENU_ITEM(obj) ((GtkSeparatorMenuItem *)(obj))
#define GTK_IMAGE_MENU_ITEM(obj) ((GtkImageMenuItem *)(obj))
#define GTK_MENU_BUTTON(obj) ((GtkMenuButton *)(obj))
#define GTK_TOOLBAR(obj) ((GtkToolbar *)(obj))
#define GTK_TOOL_ITEM(obj) ((GtkToolItem *)(obj))
#define GTK_TOOL_BUTTON(obj) ((GtkToolButton *)(obj))
#define GTK_TOGGLE_TOOL_BUTTON(obj) ((GtkToggleToolButton *)(obj))
#define GTK_MENU_TOOL_BUTTON(obj) ((GtkMenuToolButton *)(obj))
#define GTK_SEPARATOR_TOOL_ITEM(obj) ((GtkSeparatorToolItem *)(obj))
#define GTK_DRAWING_AREA(obj) ((GtkDrawingArea *)(obj))
#define GTK_POPOVER(obj) ((GtkPopover *)(obj))
#define GTK_CALENDAR(obj) ((GtkCalendar *)(obj))
#define GTK_COLOR_BUTTON(obj) ((GtkColorButton *)(obj))
#define GTK_FONT_BUTTON(obj) ((GtkFontButton *)(obj))
#define GTK_LINK_BUTTON(obj) ((GtkLinkButton *)(obj))
#define GTK_BUTTON_BOX(obj) ((GtkButtonBox *)(obj))
#define GTK_ASPECT_FRAME(obj) ((GtkAspectFrame *)(obj))
#define GTK_EVENT_BOX(obj) ((GtkEventBox *)(obj))
#define GTK_VIEWPORT(obj) ((GtkViewport *)(obj))
#define GTK_ARROW(obj) ((GtkArrow *)(obj))
#define GTK_SCALE_BUTTON(obj) ((GtkScaleButton *)(obj))
#define GTK_VOLUME_BUTTON(obj) ((GtkVolumeButton *)(obj))
#define GTK_RADIO_TOOL_BUTTON(obj) ((GtkRadioToolButton *)(obj))
#define GTK_POPOVER_MENU(obj) ((GtkPopoverMenu *)(obj))
#define GTK_ABOUT_DIALOG(obj) ((GtkAboutDialog *)(obj))
#define GTK_LAYOUT(obj) ((GtkLayout *)(obj))
#define GTK_FILE_CHOOSER_DIALOG(obj) ((GtkFileChooserDialog *)(obj))
#define GTK_FILE_CHOOSER_BUTTON(obj) ((GtkFileChooserButton *)(obj))
#define GTK_TREE_MODEL(obj) ((GtkTreeModel *)(obj))
#define GTK_LIST_STORE(obj) ((GtkListStore *)(obj))
#define GTK_TREE_STORE(obj) ((GtkTreeStore *)(obj))
#define GTK_TREE_VIEW_COLUMN(obj) ((GtkTreeViewColumn *)(obj))
#define GTK_TREE_SELECTION(obj) ((GtkTreeSelection *)(obj))
#define GTK_CELL_RENDERER(obj) ((GtkCellRenderer *)(obj))
#define GTK_TEXT_BUFFER(obj) ((GtkTextBuffer *)(obj))
#define GTK_TEXT_MARK(obj) ((GtkTextMark *)(obj))
#define GTK_TEXT_TAG_TABLE(obj) ((GtkTextTagTable *)(obj))
#define GTK_DIALOG(obj) ((GtkDialog *)(obj))
#define GTK_MESSAGE_DIALOG(obj) ((GtkMessageDialog *)(obj))
#define GTK_APPLICATION(obj) ((GtkApplication *)(obj))
#define G_APPLICATION(obj) ((GApplication *)(obj))
#define G_IS_APPLICATION(obj) ((obj) != NULL)
#define GTK_APPLICATION_WINDOW(obj) ((GtkApplicationWindow *)(obj))
#define GTK_STYLE_CONTEXT(obj) ((GtkStyleContext *)(obj))

/* type tags for g_object_new() */
enum {
    GTK_TYPE_WINDOW = 1001,
    GTK_TYPE_BUTTON,
    GTK_TYPE_TOGGLE_BUTTON,
    GTK_TYPE_CHECK_BUTTON,
    GTK_TYPE_RADIO_BUTTON,
    GTK_TYPE_LABEL,
    GTK_TYPE_ENTRY,
    GTK_TYPE_BOX,
    GTK_TYPE_GRID,
    GTK_TYPE_FIXED,
    GTK_TYPE_FRAME,
    GTK_TYPE_SEPARATOR,
    GTK_TYPE_SWITCH,
    GTK_TYPE_PROGRESS_BAR,
    GTK_TYPE_SCALE,
    GTK_TYPE_NOTEBOOK,
    GTK_TYPE_COMBO_BOX_TEXT,
    GTK_TYPE_SCROLLED_WINDOW,
    GTK_TYPE_IMAGE,
    GTK_TYPE_DIALOG,
    GTK_TYPE_MESSAGE_DIALOG,
    GTK_TYPE_APPLICATION,
    GTK_TYPE_TREE_VIEW,
    GTK_TYPE_TEXT_VIEW,
    GTK_TYPE_TEXT_BUFFER,
    GTK_TYPE_MENU_BAR,
    GTK_TYPE_MENU,
    GTK_TYPE_MENU_ITEM,
    GTK_TYPE_CHECK_MENU_ITEM,
    GTK_TYPE_RADIO_MENU_ITEM,
    GTK_TYPE_SEPARATOR_MENU_ITEM,
    GTK_TYPE_MENU_BUTTON,
    GTK_TYPE_TOOLBAR,
    GTK_TYPE_TOOL_BUTTON,
    GTK_TYPE_TOGGLE_TOOL_BUTTON,
    GTK_TYPE_MENU_TOOL_BUTTON,
    GTK_TYPE_SEPARATOR_TOOL_ITEM,
    GTK_TYPE_DRAWING_AREA,
    GTK_TYPE_POPOVER,
    GTK_TYPE_CALENDAR,
    GTK_TYPE_COLOR_BUTTON,
    GTK_TYPE_FONT_BUTTON,
    GTK_TYPE_LINK_BUTTON,
    GTK_TYPE_EVENT_BOX,
    GTK_TYPE_VIEWPORT,
    GTK_TYPE_ARROW,
    GTK_TYPE_SCALE_BUTTON,
    GTK_TYPE_VOLUME_BUTTON,
    GTK_TYPE_RADIO_TOOL_BUTTON,
    GTK_TYPE_POPOVER_MENU,
    GTK_TYPE_ABOUT_DIALOG,
    GTK_TYPE_LAYOUT,
    GTK_TYPE_FILE_CHOOSER_DIALOG,
    GTK_TYPE_FILE_CHOOSER_BUTTON
};

/* main loop and init */
void gtk_init(int *argc, char ***argv);
gboolean gtk_init_check(int *argc, char ***argv);
void gtk_main(void);
void gtk_main_quit(void);
gboolean gtk_main_iteration(void);
gboolean gtk_main_iteration_do(gboolean blocking);
gboolean gtk_events_pending(void);

/* application */
GtkApplication *gtk_application_new(const gchar *application_id, GApplicationFlags flags);
int g_application_run(GApplication *application, int argc, char **argv);
void g_application_quit(GApplication *application);
void g_application_hold(GApplication *application);
void g_application_release(GApplication *application);
gboolean g_application_set_application_id(GApplication *application, const gchar *application_id);

/* windows */
GtkWidget *gtk_window_new(GtkWindowType type);
GtkWidget *gtk_application_window_new(GtkApplication *application);
void gtk_window_set_title(GtkWindow *window, const gchar *title);
const gchar *gtk_window_get_title(GtkWindow *window);
void gtk_window_set_default_size(GtkWindow *window, gint width, gint height);
void gtk_window_set_titlebar(GtkWindow *window, GtkWidget *titlebar);
GtkWidget *gtk_window_get_titlebar(GtkWindow *window);
void gtk_window_set_position(GtkWindow *window, GtkWindowPosition position);
void gtk_window_set_resizable(GtkWindow *window, gboolean resizable);
gboolean gtk_window_get_resizable(GtkWindow *window);
void gtk_window_set_decorated(GtkWindow *window, gboolean setting);
void gtk_window_set_border_width(GtkWindow *window, guint border_width);
void gtk_window_set_application(GtkWindow *window, GtkApplication *application);
void gtk_window_present(GtkWindow *window);
void gtk_window_close(GtkWindow *window);
void gtk_window_move(GtkWindow *window, gint x, gint y);
void gtk_window_resize(GtkWindow *window, gint width, gint height);
gboolean gtk_window_set_focus(GtkWindow *window, GtkWidget *focus);
GtkWidget *gtk_window_get_focus(GtkWindow *window);
void gtk_window_set_default(GtkWindow *window, GtkWidget *default_widget);
void gtk_window_add_accel_group(GtkWindow *window, GtkAccelGroup *accel_group);
void gtk_window_set_keep_above(GtkWindow *window, gboolean setting);
void gtk_window_maximize(GtkWindow *window);
void gtk_window_set_modal(GtkWindow *window, gboolean modal);
void gtk_window_set_icon_name(GtkWindow *window, const gchar *name);

/* widget base */
void gtk_widget_show(GtkWidget *widget);
void gtk_widget_show_all(GtkWidget *widget);
void gtk_widget_hide(GtkWidget *widget);
void gtk_widget_set_visible(GtkWidget *widget, gboolean visible);
gboolean gtk_widget_get_visible(GtkWidget *widget);
void gtk_widget_set_sensitive(GtkWidget *widget, gboolean sensitive);
gboolean gtk_widget_get_sensitive(GtkWidget *widget);
void gtk_widget_set_can_focus(GtkWidget *widget, gboolean can_focus);
gboolean gtk_widget_get_can_focus(GtkWidget *widget);
gboolean gtk_widget_grab_focus(GtkWidget *widget);
void gtk_widget_grab_default(GtkWidget *widget);
void gtk_widget_destroy(GtkWidget *widget);
void gtk_widget_set_size_request(GtkWidget *widget, gint width, gint height);
void gtk_widget_get_size_request(GtkWidget *widget, gint *width, gint *height);
void gtk_widget_set_hexpand(GtkWidget *widget, gboolean expand);
void gtk_widget_set_vexpand(GtkWidget *widget, gboolean expand);
void gtk_widget_set_halign(GtkWidget *widget, GtkAlign align);
void gtk_widget_set_valign(GtkWidget *widget, GtkAlign align);
void gtk_widget_set_margin_start(GtkWidget *widget, gint margin);
void gtk_widget_set_margin_end(GtkWidget *widget, gint margin);
void gtk_widget_set_margin_top(GtkWidget *widget, gint margin);
void gtk_widget_set_margin_bottom(GtkWidget *widget, gint margin);
void gtk_widget_set_margin_left(GtkWidget *widget, gint margin);
void gtk_widget_set_margin_right(GtkWidget *widget, gint margin);
void gtk_widget_set_name(GtkWidget *widget, const gchar *name);
GtkWidget *gtk_widget_get_toplevel(GtkWidget *widget);
GtkWidget *gtk_widget_get_parent(GtkWidget *widget);
void gtk_widget_queue_draw(GtkWidget *widget);
void gtk_widget_queue_resize(GtkWidget *widget);
void gtk_widget_set_can_default(GtkWidget *widget, gboolean can_default);
void gtk_widget_show_now(GtkWidget *widget);
void gtk_widget_set_focus_on_click(GtkWidget *widget, gboolean focus_on_click);
void gtk_widget_set_tooltip_text(GtkWidget *widget, const gchar *text);
GtkWidget *gtk_widget_get_ancestor(GtkWidget *widget, GType widget_type);
gboolean gtk_widget_is_visible(GtkWidget *widget);
void gtk_widget_add_events(GtkWidget *widget, gint events);
void gtk_widget_set_events(GtkWidget *widget, gint events);
void gtk_widget_realize(GtkWidget *widget);
void gtk_widget_set_opacity(GtkWidget *widget, gdouble opacity);
void gtk_widget_get_allocation(GtkWidget *widget, void *allocation);
void gtk_widget_set_app_paintable(GtkWidget *widget, gboolean app_paintable);

/* style context (no-op CSS hooks) */
GtkStyleContext *gtk_widget_get_style_context(GtkWidget *widget);
void gtk_style_context_add_class(GtkStyleContext *context, const gchar *class_name);
void gtk_style_context_remove_class(GtkStyleContext *context, const gchar *class_name);
void gtk_style_context_set_state(GtkStyleContext *context, guint flags);

/* containers */
void gtk_container_add(GtkContainer *container, GtkWidget *widget);
void gtk_container_remove(GtkContainer *container, GtkWidget *widget);
void gtk_container_set_border_width(GtkContainer *container, guint border_width);
guint gtk_container_get_border_width(GtkContainer *container);
GList *gtk_container_get_children(GtkContainer *container);
void gtk_container_foreach(GtkContainer *container, GCallback callback, gpointer callback_data);
void gtk_container_check_resize(GtkContainer *container);
GtkWidget *gtk_bin_get_child(GtkBin *bin);

/* box */
GtkWidget *gtk_box_new(GtkOrientation orientation, gint spacing);
void gtk_box_pack_start(GtkBox *box, GtkWidget *child, gboolean expand, gboolean fill, guint padding);
void gtk_box_pack_end(GtkBox *box, GtkWidget *child, gboolean expand, gboolean fill, guint padding);
void gtk_box_set_spacing(GtkBox *box, gint spacing);
gint gtk_box_get_spacing(GtkBox *box);
void gtk_box_set_homogeneous(GtkBox *box, gboolean homogeneous);
gboolean gtk_box_get_homogeneous(GtkBox *box);

/* grid */
GtkWidget *gtk_grid_new(void);
void gtk_grid_attach(GtkGrid *grid, GtkWidget *child, gint left, gint top, gint width, gint height);
void gtk_grid_attach_next_to(GtkGrid *grid, GtkWidget *child, GtkWidget *sibling,
                             GtkPositionType side, gint width, gint height);
void gtk_grid_set_row_spacing(GtkGrid *grid, guint spacing);
void gtk_grid_set_column_spacing(GtkGrid *grid, guint spacing);
void gtk_grid_set_row_homogeneous(GtkGrid *grid, gboolean homogeneous);
void gtk_grid_set_column_homogeneous(GtkGrid *grid, gboolean homogeneous);

/* fixed */
GtkWidget *gtk_fixed_new(void);
void gtk_fixed_put(GtkFixed *fixed, GtkWidget *widget, gint x, gint y);
void gtk_fixed_move(GtkFixed *fixed, GtkWidget *widget, gint x, gint y);

/* overlay */
GtkWidget *gtk_overlay_new(void);
void gtk_overlay_add_overlay(GtkOverlay *overlay, GtkWidget *widget);
void gtk_overlay_set_overlay_pass_through(GtkOverlay *overlay, GtkWidget *widget, gboolean pass_through);

/* scrolled window */
GtkWidget *gtk_scrolled_window_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment);
void gtk_scrolled_window_set_policy(GtkScrolledWindow *scrolled_window,
                                    GtkPolicyType hscrollbar_policy, GtkPolicyType vscrollbar_policy);
void gtk_scrolled_window_set_shadow_type(GtkScrolledWindow *scrolled_window, GtkShadowType type);
void gtk_scrolled_window_set_min_content_height(GtkScrolledWindow *scrolled_window, gint height);
void gtk_scrolled_window_set_min_content_width(GtkScrolledWindow *scrolled_window, gint width);

/* frame */
GtkWidget *gtk_frame_new(const gchar *label);
void gtk_frame_set_label(GtkFrame *frame, const gchar *label);
const gchar *gtk_frame_get_label(GtkFrame *frame);
void gtk_frame_set_shadow_type(GtkFrame *frame, GtkShadowType type);
void gtk_frame_set_label_align(GtkFrame *frame, gfloat xalign, gfloat yalign);

/* label */
GtkWidget *gtk_label_new(const gchar *str);
void gtk_label_set_text(GtkLabel *label, const gchar *str);
const gchar *gtk_label_get_text(GtkLabel *label);
void gtk_label_set_markup(GtkLabel *label, const gchar *str);
void gtk_label_set_mnemonic_widget(GtkLabel *label, GtkWidget *widget);
void gtk_label_set_xalign(GtkLabel *label, gfloat xalign);
void gtk_label_set_yalign(GtkLabel *label, gfloat yalign);
void gtk_label_set_justify(GtkLabel *label, GtkJustification jtype);
void gtk_label_set_line_wrap(GtkLabel *label, gboolean wrap);
void gtk_label_set_selectable(GtkLabel *label, gboolean setting);
void gtk_label_set_ellipsize(GtkLabel *label, gint mode);
void gtk_label_set_max_width_chars(GtkLabel *label, gint n_chars);
void gtk_label_set_width_chars(GtkLabel *label, gint n_chars);

/* button family */
GtkWidget *gtk_button_new(void);
GtkWidget *gtk_button_new_with_label(const gchar *label);
GtkWidget *gtk_button_new_with_mnemonic(const gchar *label);
GtkWidget *gtk_button_new_from_icon_name(const gchar *icon_name, GtkIconSize size);
void gtk_button_set_label(GtkButton *button, const gchar *label);
const gchar *gtk_button_get_label(GtkButton *button);
void gtk_button_clicked(GtkButton *button);
void gtk_button_set_relief(GtkButton *button, GtkReliefStyle relief);
void gtk_button_set_use_underline(GtkButton *button, gboolean use_underline);
void gtk_button_set_image(GtkButton *button, GtkWidget *image);
void gtk_button_set_always_show_image(GtkButton *button, gboolean always_show);
void gtk_button_set_focus_on_click(GtkButton *button, gboolean focus_on_click);

GtkWidget *gtk_toggle_button_new(void);
GtkWidget *gtk_toggle_button_new_with_label(const gchar *label);
GtkWidget *gtk_toggle_button_new_with_mnemonic(const gchar *label);
void gtk_toggle_button_set_active(GtkToggleButton *toggle_button, gboolean is_active);
gboolean gtk_toggle_button_get_active(GtkToggleButton *toggle_button);
void gtk_toggle_button_toggled(GtkToggleButton *toggle_button);
void gtk_toggle_button_set_mode(GtkToggleButton *toggle_button, gboolean draw_indicator);

GtkWidget *gtk_check_button_new(void);
GtkWidget *gtk_check_button_new_with_label(const gchar *label);
GtkWidget *gtk_check_button_new_with_mnemonic(const gchar *label);

GtkWidget *gtk_radio_button_new(GSList *group);
GtkWidget *gtk_radio_button_new_with_label(GSList *group, const gchar *label);
GtkWidget *gtk_radio_button_new_with_mnemonic(GSList *group, const gchar *label);
GtkWidget *gtk_radio_button_new_from_widget(GtkRadioButton *radio_group_member);
GtkWidget *gtk_radio_button_new_with_label_from_widget(GtkRadioButton *radio_group_member, const gchar *label);
void gtk_radio_button_set_group(GtkRadioButton *radio_button, GSList *group);
GSList *gtk_radio_button_get_group(GtkRadioButton *radio_button);

/* entry */
GtkWidget *gtk_entry_new(void);
void gtk_entry_set_text(GtkEntry *entry, const gchar *text);
const gchar *gtk_entry_get_text(GtkEntry *entry);
void gtk_entry_set_placeholder_text(GtkEntry *entry, const gchar *text);
void gtk_entry_set_width_chars(GtkEntry *entry, gint n_chars);
void gtk_entry_set_max_width_chars(GtkEntry *entry, gint n_chars);
void gtk_entry_set_max_length(GtkEntry *entry, gint max);
gint gtk_entry_get_max_length(GtkEntry *entry);
void gtk_entry_set_visibility(GtkEntry *entry, gboolean visible);
void gtk_entry_set_invisible_char(GtkEntry *entry, gunichar ch);
void gtk_entry_set_activates_default(GtkEntry *entry, gboolean setting);
void gtk_entry_set_alignment(GtkEntry *entry, gfloat xalign);
void gtk_entry_set_editable(GtkEntry *entry, gboolean editable);
void gtk_editable_set_editable(GtkEditable *editable, gboolean is_editable);

/* switch */
GtkWidget *gtk_switch_new(void);
void gtk_switch_set_active(GtkSwitch *sw, gboolean is_active);
gboolean gtk_switch_get_active(GtkSwitch *sw);
void gtk_switch_set_state(GtkSwitch *sw, gboolean state);
gboolean gtk_switch_get_state(GtkSwitch *sw);

/* progress bar / scale */
GtkWidget *gtk_progress_bar_new(void);
void gtk_progress_bar_set_fraction(GtkProgressBar *pbar, gdouble fraction);
gdouble gtk_progress_bar_get_fraction(GtkProgressBar *pbar);
void gtk_progress_bar_set_text(GtkProgressBar *pbar, const gchar *text);
void gtk_progress_bar_set_show_text(GtkProgressBar *pbar, gboolean show_text);
void gtk_progress_bar_set_inverted(GtkProgressBar *pbar, gboolean inverted);
void gtk_progress_bar_pulse(GtkProgressBar *pbar);

GtkWidget *gtk_scale_new(GtkOrientation orientation, GtkAdjustment *adjustment);
GtkWidget *gtk_scale_new_with_range(GtkOrientation orientation, gdouble min, gdouble max, gdouble step);
void gtk_range_set_value(GtkRange *range, gdouble value);
gdouble gtk_range_get_value(GtkRange *range);
void gtk_range_set_range(GtkRange *range, gdouble min, gdouble max);
void gtk_range_set_increments(GtkRange *range, gdouble step, gdouble page);
void gtk_scale_set_digits(GtkScale *scale, gint digits);
void gtk_scale_set_draw_value(GtkScale *scale, gboolean draw_value);
void gtk_scale_set_value_pos(GtkScale *scale, GtkPositionType pos);
GtkAdjustment *gtk_adjustment_new(gdouble value, gdouble lower, gdouble upper, gdouble step_increment, gdouble page_increment, gdouble page_size);

/* separator */
GtkWidget *gtk_separator_new(GtkOrientation orientation);

/* notebook */
GtkWidget *gtk_notebook_new(void);
gint gtk_notebook_append_page(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label);
gint gtk_notebook_append_page_with_id(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, const gchar *id);
gint gtk_notebook_prepend_page(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label);
void gtk_notebook_remove_page(GtkNotebook *notebook, gint page_num);
void gtk_notebook_set_current_page(GtkNotebook *notebook, gint page_num);
gint gtk_notebook_get_current_page(GtkNotebook *notebook);
gint gtk_notebook_get_n_pages(GtkNotebook *notebook);
GtkWidget *gtk_notebook_get_nth_page(GtkNotebook *notebook, gint page_num);
gint gtk_notebook_page_num(GtkNotebook *notebook, GtkWidget *child);
void gtk_notebook_set_show_tabs(GtkNotebook *notebook, gboolean show_tabs);
void gtk_notebook_set_tab_pos(GtkNotebook *notebook, GtkPositionType pos);
void gtk_notebook_set_scrollable(GtkNotebook *notebook, gboolean scrollable);
void gtk_notebook_set_show_border(GtkNotebook *notebook, gboolean show_border);
void gtk_notebook_set_tab_label_text(GtkNotebook *notebook, GtkWidget *child, const gchar *tab_text);
void gtk_notebook_next_page(GtkNotebook *notebook);
void gtk_notebook_prev_page(GtkNotebook *notebook);

/* combo box text */
GtkWidget *gtk_combo_box_text_new(void);
GtkWidget *gtk_combo_box_text_new_with_entry(void);
void gtk_combo_box_text_append(GtkComboBoxText *combo_box, const gchar *id, const gchar *text);
void gtk_combo_box_text_append_text(GtkComboBoxText *combo_box, const gchar *text);
void gtk_combo_box_text_prepend(GtkComboBoxText *combo_box, const gchar *id, const gchar *text);
void gtk_combo_box_text_prepend_text(GtkComboBoxText *combo_box, const gchar *text);
void gtk_combo_box_text_insert(GtkComboBoxText *combo_box, gint position, const gchar *id, const gchar *text);
void gtk_combo_box_text_insert_text(GtkComboBoxText *combo_box, gint position, const gchar *text);
void gtk_combo_box_text_remove(GtkComboBoxText *combo_box, gint position);
void gtk_combo_box_text_remove_all(GtkComboBoxText *combo_box);
gchar *gtk_combo_box_text_get_active_text(GtkComboBoxText *combo_box);
gchar *gtk_combo_box_get_active_id(GtkComboBox *combo_box);
gboolean gtk_combo_box_set_active_id(GtkComboBox *combo_box, const gchar *active_id);
gint gtk_combo_box_get_active(GtkComboBox *combo_box);
void gtk_combo_box_set_active(GtkComboBox *combo_box, gint index_);
void gtk_combo_box_set_entry_text_column(GtkComboBox *combo_box, gint text_column);

/* image */
GtkWidget *gtk_image_new(void);
GtkWidget *gtk_image_new_from_icon_name(const gchar *icon_name, GtkIconSize size);
GtkWidget *gtk_image_new_from_file(const gchar *filename);
GtkWidget *gtk_image_new_from_stock(const gchar *stock_id, GtkIconSize size);
void gtk_image_set_from_icon_name(GtkImage *image, const gchar *icon_name, GtkIconSize size);
void gtk_image_set_from_file(GtkImage *image, const gchar *filename);
void gtk_image_clear(GtkImage *image);
void gtk_image_set_pixel_size(GtkImage *image, gint pixel_size);

/* expander */
GtkWidget *gtk_expander_new(const gchar *label);
GtkWidget *gtk_expander_new_with_mnemonic(const gchar *label);
void gtk_expander_set_expanded(GtkExpander *expander, gboolean expanded);
gboolean gtk_expander_get_expanded(GtkExpander *expander);
void gtk_expander_set_label(GtkExpander *expander, const gchar *label);
const gchar *gtk_expander_get_label(GtkExpander *expander);

/* revealer */
GtkWidget *gtk_revealer_new(void);
void gtk_revealer_set_reveal_child(GtkRevealer *revealer, gboolean reveal_child);
gboolean gtk_revealer_get_reveal_child(GtkRevealer *revealer);
void gtk_revealer_set_transition_type(GtkRevealer *revealer, gint transition);
void gtk_revealer_set_transition_duration(GtkRevealer *revealer, guint duration);

/* stack / stack switcher */
GtkWidget *gtk_stack_new(void);
void gtk_stack_add_named(GtkStack *stack, GtkWidget *child, const gchar *name);
void gtk_stack_add_titled(GtkStack *stack, GtkWidget *child, const gchar *name, const gchar *title);
void gtk_stack_set_visible_child_name(GtkStack *stack, const gchar *name);
const gchar *gtk_stack_get_visible_child_name(GtkStack *stack);
void gtk_stack_set_visible_child(GtkStack *stack, GtkWidget *child);
GtkWidget *gtk_stack_get_visible_child(GtkStack *stack);
void gtk_stack_set_transition_type(GtkStack *stack, gint transition);
void gtk_stack_set_transition_duration(GtkStack *stack, guint duration);
GtkWidget *gtk_stack_switcher_new(void);
void gtk_stack_switcher_set_stack(GtkStackSwitcher *switcher, GtkStack *stack);
GtkStack *gtk_stack_switcher_get_stack(GtkStackSwitcher *switcher);

/* header bar */
GtkWidget *gtk_header_bar_new(void);
void gtk_header_bar_set_title(GtkHeaderBar *bar, const gchar *title);
const gchar *gtk_header_bar_get_title(GtkHeaderBar *bar);
void gtk_header_bar_set_subtitle(GtkHeaderBar *bar, const gchar *subtitle);
const gchar *gtk_header_bar_get_subtitle(GtkHeaderBar *bar);
void gtk_header_bar_set_show_close_button(GtkHeaderBar *bar, gboolean setting);
void gtk_header_bar_pack_start(GtkHeaderBar *bar, GtkWidget *child);
void gtk_header_bar_pack_end(GtkHeaderBar *bar, GtkWidget *child);
void gtk_header_bar_set_decoration_layout(GtkHeaderBar *bar, const gchar *layout);
void gtk_header_bar_set_custom_title(GtkHeaderBar *bar, GtkWidget *title_widget);

/* spin button */
GtkWidget *gtk_spin_button_new(GtkAdjustment *adjustment, gdouble climb_rate, guint digits);
GtkWidget *gtk_spin_button_new_with_range(gdouble min, gdouble max, gdouble step);
void gtk_spin_button_set_range(GtkSpinButton *spin_button, gdouble min, gdouble max);
void gtk_spin_button_set_increments(GtkSpinButton *spin_button, gdouble step, gdouble page);
void gtk_spin_button_set_value(GtkSpinButton *spin_button, gdouble value);
gdouble gtk_spin_button_get_value(GtkSpinButton *spin_button);
gint gtk_spin_button_get_value_as_int(GtkSpinButton *spin_button);
void gtk_spin_button_set_digits(GtkSpinButton *spin_button, guint digits);
guint gtk_spin_button_get_digits(GtkSpinButton *spin_button);
void gtk_spin_button_set_numeric(GtkSpinButton *spin_button, gboolean numeric);
void gtk_spin_button_spin(GtkSpinButton *spin_button, gint direction, gdouble increment);
void gtk_spin_button_update(GtkSpinButton *spin_button);
void gtk_spin_button_set_width_chars(GtkSpinButton *spin_button, gint n_chars);
void gtk_spin_button_set_alignment(GtkSpinButton *spin_button, gfloat xalign, gfloat yalign);

/* list store / tree model */
GtkListStore *gtk_list_store_new(gint n_columns, ...);
GtkListStore *gtk_list_store_newv(gint n_columns, GType *types);
void gtk_list_store_append(GtkListStore *list_store, GtkTreeIter *iter);
void gtk_list_store_prepend(GtkListStore *list_store, GtkTreeIter *iter);
void gtk_list_store_insert(GtkListStore *list_store, GtkTreeIter *iter, gint position);
void gtk_list_store_insert_with_values(GtkListStore *list_store, GtkTreeIter *iter, gint position, ...);
void gtk_list_store_set(GtkListStore *list_store, GtkTreeIter *iter, ...);
void gtk_list_store_set_value(GtkListStore *list_store, GtkTreeIter *iter, gint column, GValue *value);
gboolean gtk_list_store_remove(GtkListStore *list_store, GtkTreeIter *iter);
void gtk_list_store_clear(GtkListStore *list_store);
gboolean gtk_list_store_get_iter(GtkListStore *list_store, GtkTreeIter *iter, GtkTreePath *path);
gboolean gtk_list_store_iter_is_valid(GtkListStore *list_store, GtkTreeIter *iter);
GtkTreePath *gtk_list_store_get_path(GtkListStore *list_store, GtkTreeIter *iter);
gboolean gtk_list_store_get_value(GtkListStore *list_store, GtkTreeIter *iter, gint column, GValue *value);

GType gtk_tree_model_get_column_type(GtkTreeModel *tree_model, gint index_);
gint gtk_tree_model_get_n_columns(GtkTreeModel *tree_model);
gboolean gtk_tree_model_get_iter_first(GtkTreeModel *tree_model, GtkTreeIter *iter);
gboolean gtk_tree_model_iter_next(GtkTreeModel *tree_model, GtkTreeIter *iter);
gboolean gtk_tree_model_iter_previous(GtkTreeModel *tree_model, GtkTreeIter *iter);
gboolean gtk_tree_model_iter_nth_child(GtkTreeModel *tree_model, GtkTreeIter *iter,
                                      GtkTreeIter *parent, gint n);
gboolean gtk_tree_model_iter_children(GtkTreeModel *tree_model, GtkTreeIter *iter, GtkTreeIter *parent);
gint gtk_tree_model_iter_n_children(GtkTreeModel *tree_model, GtkTreeIter *iter);
gboolean gtk_tree_model_iter_has_child(GtkTreeModel *tree_model, GtkTreeIter *iter);
void gtk_tree_model_get(GtkTreeModel *tree_model, GtkTreeIter *iter, ...);
void gtk_tree_model_get_value(GtkTreeModel *tree_model, GtkTreeIter *iter, gint column, GValue *value);
GtkTreePath *gtk_tree_model_get_path(GtkTreeModel *tree_model, GtkTreeIter *iter);
gchar *gtk_tree_model_get_string_from_iter(GtkTreeModel *tree_model, GtkTreeIter *iter);
gboolean gtk_tree_model_get_iter(GtkTreeModel *tree_model, GtkTreeIter *iter, GtkTreePath *path);

/* tree path */
GtkTreePath *gtk_tree_path_new(void);
GtkTreePath *gtk_tree_path_new_from_string(const gchar *path);
GtkTreePath *gtk_tree_path_new_from_indices(gint first, ...);
GtkTreePath *gtk_tree_path_copy(const GtkTreePath *path);
void gtk_tree_path_free(GtkTreePath *path);
gint gtk_tree_path_get_depth(GtkTreePath *path);
gint *gtk_tree_path_get_indices(GtkTreePath *path);
gint *gtk_tree_path_get_indices_with_depth(GtkTreePath *path, gint *depth);
gchar *gtk_tree_path_to_string(GtkTreePath *path);
gboolean gtk_tree_path_compare(const GtkTreePath *a, const GtkTreePath *b);
void gtk_tree_path_next(GtkTreePath *path);
gboolean gtk_tree_path_prev(GtkTreePath *path);

/* tree view */
GtkWidget *gtk_tree_view_new(void);
GtkWidget *gtk_tree_view_new_with_model(GtkTreeModel *model);
GtkTreeModel *gtk_tree_view_get_model(GtkTreeView *tree_view);
void gtk_tree_view_set_model(GtkTreeView *tree_view, GtkTreeModel *model);
GtkTreeSelection *gtk_tree_view_get_selection(GtkTreeView *tree_view);
gint gtk_tree_view_append_column(GtkTreeView *tree_view, GtkTreeViewColumn *column);
gint gtk_tree_view_insert_column(GtkTreeView *tree_view, GtkTreeViewColumn *column, gint position);
gint gtk_tree_view_insert_column_with_attributes(GtkTreeView *tree_view, gint position,
                                                 const gchar *title, GtkCellRenderer *cell, ...);
gboolean gtk_tree_view_remove_column(GtkTreeView *tree_view, GtkTreeViewColumn *column);
GtkTreeViewColumn *gtk_tree_view_get_column(GtkTreeView *tree_view, gint n);
GList *gtk_tree_view_get_columns(GtkTreeView *tree_view);
void gtk_tree_view_set_headers_visible(GtkTreeView *tree_view, gboolean headers_visible);
gboolean gtk_tree_view_get_headers_visible(GtkTreeView *tree_view);
void gtk_tree_view_set_headers_clickable(GtkTreeView *tree_view, gboolean setting);
void gtk_tree_view_set_reorderable(GtkTreeView *tree_view, gboolean reorderable);
void gtk_tree_view_set_enable_search(GtkTreeView *tree_view, gboolean enable_search);
void gtk_tree_view_set_search_column(GtkTreeView *tree_view, gint column);
void gtk_tree_view_set_rubber_banding(GtkTreeView *tree_view, gboolean enable);
void gtk_tree_view_set_fixed_height_mode(GtkTreeView *tree_view, gboolean enable);
void gtk_tree_view_set_cursor(GtkTreeView *tree_view, GtkTreePath *path,
                              GtkTreeViewColumn *focus_column, gboolean start_editing);
gboolean gtk_tree_view_get_cursor(GtkTreeView *tree_view, GtkTreePath **path, GtkTreeViewColumn **focus_column);
void gtk_tree_view_scroll_to_cell(GtkTreeView *tree_view, GtkTreePath *path,
                                  GtkTreeViewColumn *column, gboolean use_align,
                                  gfloat row_align, gfloat col_align);
void gtk_tree_view_columns_autosize(GtkTreeView *tree_view);

/* tree view column / cell renderer */
GtkTreeViewColumn *gtk_tree_view_column_new(void);
GtkTreeViewColumn *gtk_tree_view_column_new_with_attributes(const gchar *title, GtkCellRenderer *cell, ...);
void gtk_tree_view_column_set_title(GtkTreeViewColumn *tree_column, const gchar *title);
const gchar *gtk_tree_view_column_get_title(GtkTreeViewColumn *tree_column);
void gtk_tree_view_column_pack_start(GtkTreeViewColumn *tree_column, GtkCellRenderer *cell, gboolean expand);
void gtk_tree_view_column_pack_end(GtkTreeViewColumn *tree_column, GtkCellRenderer *cell, gboolean expand);
void gtk_tree_view_column_add_attribute(GtkTreeViewColumn *tree_column, GtkCellRenderer *cell,
                                        const gchar *attribute, gint column);
void gtk_tree_view_column_set_attributes(GtkTreeViewColumn *tree_column, GtkCellRenderer *cell, ...);
void gtk_tree_view_column_clear_attributes(GtkTreeViewColumn *tree_column, GtkCellRenderer *cell);
void gtk_tree_view_column_set_expand(GtkTreeViewColumn *tree_column, gboolean expand);
gboolean gtk_tree_view_column_get_expand(GtkTreeViewColumn *tree_column);
void gtk_tree_view_column_set_resizable(GtkTreeViewColumn *tree_column, gboolean resizable);
void gtk_tree_view_column_set_clickable(GtkTreeViewColumn *tree_column, gboolean clickable);
void gtk_tree_view_column_set_visible(GtkTreeViewColumn *tree_column, gboolean visible);
void gtk_tree_view_column_set_min_width(GtkTreeViewColumn *tree_column, gint min_width);
void gtk_tree_view_column_set_max_width(GtkTreeViewColumn *tree_column, gint max_width);
void gtk_tree_view_column_set_fixed_width(GtkTreeViewColumn *tree_column, gint fixed_width);
void gtk_tree_view_column_set_sizing(GtkTreeViewColumn *tree_column, GtkTreeViewColumnSizing type);
void gtk_tree_view_column_set_sort_column_id(GtkTreeViewColumn *tree_column, gint sort_column_id);
gint gtk_tree_view_column_get_sort_column_id(GtkTreeViewColumn *tree_column);
void gtk_tree_view_column_set_spacing(GtkTreeViewColumn *tree_column, gint spacing);
void gtk_tree_view_column_set_alignment(GtkTreeViewColumn *tree_column, gfloat xalign);
GtkCellRenderer *gtk_cell_renderer_text_new(void);
void gtk_cell_renderer_set_alignment(GtkCellRenderer *cell, gfloat xalign, gfloat yalign);
void gtk_cell_renderer_set_padding(GtkCellRenderer *cell, gint xpad, gint ypad);
void gtk_cell_renderer_set_visible(GtkCellRenderer *cell, gboolean visible);

/* tree selection */
GtkTreeSelection *gtk_tree_selection_new(GtkTreeView *tree_view);
void gtk_tree_selection_set_mode(GtkTreeSelection *selection, GtkSelectionMode type);
GtkSelectionMode gtk_tree_selection_get_mode(GtkTreeSelection *selection);
gboolean gtk_tree_selection_get_selected(GtkTreeSelection *selection, GtkTreeModel **model, GtkTreeIter *iter);
void gtk_tree_selection_select_iter(GtkTreeSelection *selection, GtkTreeIter *iter);
void gtk_tree_selection_unselect_iter(GtkTreeSelection *selection, GtkTreeIter *iter);
void gtk_tree_selection_select_path(GtkTreeSelection *selection, GtkTreePath *path);
void gtk_tree_selection_unselect_path(GtkTreeSelection *selection, GtkTreePath *path);
gboolean gtk_tree_selection_path_is_selected(GtkTreeSelection *selection, GtkTreePath *path);
void gtk_tree_selection_select_all(GtkTreeSelection *selection);
void gtk_tree_selection_unselect_all(GtkTreeSelection *selection);
gint gtk_tree_selection_count_selected_rows(GtkTreeSelection *selection);
GList *gtk_tree_selection_get_selected_rows(GtkTreeSelection *selection, GtkTreeModel **model);

/* text buffer / text iter / text view */
GtkTextTagTable *gtk_text_tag_table_new(void);
GtkTextBuffer *gtk_text_buffer_new(GtkTextTagTable *table);
void gtk_text_buffer_set_text(GtkTextBuffer *buffer, const gchar *text, gint len);
void gtk_text_buffer_insert(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *text, gint len);
void gtk_text_buffer_insert_at_cursor(GtkTextBuffer *buffer, const gchar *text, gint len);
void gtk_text_buffer_insert_markup(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *markup, gint len);
void gtk_text_buffer_delete(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end);
gboolean gtk_text_buffer_delete_selection(GtkTextBuffer *buffer, gboolean interactive, gboolean default_editable);
gboolean gtk_text_buffer_backspace(GtkTextBuffer *buffer, GtkTextIter *iter, gboolean interactive, gboolean default_editable);
gchar *gtk_text_buffer_get_text(GtkTextBuffer *buffer, const GtkTextIter *start, const GtkTextIter *end, gboolean include_hidden_chars);
gint gtk_text_buffer_get_char_count(GtkTextBuffer *buffer);
gint gtk_text_buffer_get_line_count(GtkTextBuffer *buffer);
void gtk_text_buffer_get_bounds(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end);
void gtk_text_buffer_get_start_iter(GtkTextBuffer *buffer, GtkTextIter *iter);
void gtk_text_buffer_get_end_iter(GtkTextBuffer *buffer, GtkTextIter *iter);
void gtk_text_buffer_get_iter_at_offset(GtkTextBuffer *buffer, GtkTextIter *iter, gint char_offset);
void gtk_text_buffer_get_iter_at_line(GtkTextBuffer *buffer, GtkTextIter *iter, gint line_number);
void gtk_text_buffer_get_iter_at_line_offset(GtkTextBuffer *buffer, GtkTextIter *iter, gint line_number, gint char_offset);
void gtk_text_buffer_get_iter_at_line_index(GtkTextBuffer *buffer, GtkTextIter *iter, gint line_number, gint byte_index);
GtkTextMark *gtk_text_buffer_get_insert(GtkTextBuffer *buffer);
GtkTextMark *gtk_text_buffer_get_selection_bound(GtkTextBuffer *buffer);
GtkTextMark *gtk_text_buffer_create_mark(GtkTextBuffer *buffer, const gchar *mark_name, const GtkTextIter *where, gboolean left_gravity);
GtkTextMark *gtk_text_buffer_get_mark(GtkTextBuffer *buffer, const gchar *name);
void gtk_text_buffer_move_mark(GtkTextBuffer *buffer, GtkTextMark *mark, const GtkTextIter *where);
void gtk_text_buffer_place_cursor(GtkTextBuffer *buffer, const GtkTextIter *where);
void gtk_text_buffer_get_iter_at_mark(GtkTextBuffer *buffer, GtkTextIter *iter, GtkTextMark *mark);
gboolean gtk_text_buffer_get_selection_bounds(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end);
gboolean gtk_text_mark_get_deleted(GtkTextMark *mark);
void gtk_text_mark_set_visible(GtkTextMark *mark, gboolean setting);
gboolean gtk_text_mark_get_visible(GtkTextMark *mark);

gint gtk_text_iter_get_offset(const GtkTextIter *iter);
gint gtk_text_iter_get_line(const GtkTextIter *iter);
gint gtk_text_iter_get_line_offset(const GtkTextIter *iter);
gint gtk_text_iter_get_line_index(const GtkTextIter *iter);
gunichar gtk_text_iter_get_char(const GtkTextIter *iter);
void gtk_text_iter_set_offset(GtkTextIter *iter, gint offset);
void gtk_text_iter_set_line(GtkTextIter *iter, gint line_number);
void gtk_text_iter_set_line_offset(GtkTextIter *iter, gint char_on_line);
gboolean gtk_text_iter_forward_char(GtkTextIter *iter);
gboolean gtk_text_iter_backward_char(GtkTextIter *iter);
gboolean gtk_text_iter_forward_line(GtkTextIter *iter);
gboolean gtk_text_iter_backward_line(GtkTextIter *iter);
gboolean gtk_text_iter_forward_to_end(GtkTextIter *iter);
gboolean gtk_text_iter_equal(const GtkTextIter *lhs, const GtkTextIter *rhs);
gint gtk_text_iter_compare(const GtkTextIter *lhs, const GtkTextIter *rhs);

GtkWidget *gtk_text_view_new(void);
GtkWidget *gtk_text_view_new_with_buffer(GtkTextBuffer *buffer);
GtkTextBuffer *gtk_text_view_get_buffer(GtkTextView *text_view);
void gtk_text_view_set_buffer(GtkTextView *text_view, GtkTextBuffer *buffer);
void gtk_text_view_set_editable(GtkTextView *text_view, gboolean setting);
gboolean gtk_text_view_get_editable(GtkTextView *text_view);
void gtk_text_view_set_cursor_visible(GtkTextView *text_view, gboolean setting);
gboolean gtk_text_view_get_cursor_visible(GtkTextView *text_view);
void gtk_text_view_set_wrap_mode(GtkTextView *text_view, GtkWrapMode wrap_mode);
GtkWrapMode gtk_text_view_get_wrap_mode(GtkTextView *text_view);
void gtk_text_view_set_left_margin(GtkTextView *text_view, gint left_margin);
gint gtk_text_view_get_left_margin(GtkTextView *text_view);
void gtk_text_view_set_right_margin(GtkTextView *text_view, gint right_margin);
gint gtk_text_view_get_right_margin(GtkTextView *text_view);
void gtk_text_view_set_top_margin(GtkTextView *text_view, gint top_margin);
gint gtk_text_view_get_top_margin(GtkTextView *text_view);
void gtk_text_view_set_bottom_margin(GtkTextView *text_view, gint bottom_margin);
gint gtk_text_view_get_bottom_margin(GtkTextView *text_view);
void gtk_text_view_set_indent(GtkTextView *text_view, gint indent);
void gtk_text_view_set_monospace(GtkTextView *text_view, gboolean monospace);
gboolean gtk_text_view_get_monospace(GtkTextView *text_view);
void gtk_text_view_set_accepts_tab(GtkTextView *text_view, gboolean accepts_tab);
gboolean gtk_text_view_get_accepts_tab(GtkTextView *text_view);
void gtk_text_view_set_pixels_above_lines(GtkTextView *text_view, gint pixels_above_lines);
void gtk_text_view_set_pixels_below_lines(GtkTextView *text_view, gint pixels_below_lines);
void gtk_text_view_scroll_to_mark(GtkTextView *text_view, GtkTextMark *mark, gdouble within_margin,
                                  gboolean use_align, gdouble xalign, gdouble yalign);
void gtk_text_view_scroll_to_iter(GtkTextView *text_view, GtkTextIter *iter, gdouble within_margin,
                                  gboolean use_align, gdouble xalign, gdouble yalign);
void gtk_text_view_scroll_mark_onscreen(GtkTextView *text_view, GtkTextMark *mark);
void gtk_text_view_scroll_to_point(GtkTextView *text_view, gint x, gint y);
void gtk_text_view_get_iter_location(GtkTextView *text_view, const GtkTextIter *iter, GdkRectangle *location);
void gtk_text_view_get_line_yrange(GtkTextView *text_view, const GtkTextIter *iter, gint *y, gint *height);
void gtk_text_view_get_line_at_y(GtkTextView *text_view, GtkTextIter *target_iter, gint y, gint *line_top);

/* dialog */
GtkWidget *gtk_dialog_new(void);
GtkWidget *gtk_dialog_new_with_buttons(const gchar *title, GtkWindow *parent, GtkDialogFlags flags,
                                       const gchar *first_button_text, ...);
void gtk_dialog_add_button(GtkDialog *dialog, const gchar *button_text, gint response_id);
void gtk_dialog_add_action_widget(GtkDialog *dialog, GtkWidget *child, gint response_id);
GtkWidget *gtk_dialog_get_content_area(GtkDialog *dialog);
GtkWidget *gtk_dialog_get_action_area(GtkDialog *dialog);
gint gtk_dialog_run(GtkDialog *dialog);
void gtk_dialog_response(GtkDialog *dialog, gint response_id);
void gtk_dialog_set_default_response(GtkDialog *dialog, gint response_id);
void gtk_dialog_set_alternative_button_order_from_array(GtkDialog *dialog, gint n_params, gint *new_order);
GtkWidget *gtk_message_dialog_new(GtkWindow *parent, GtkDialogFlags flags,
                                  GtkMessageType type, GtkButtonsType buttons,
                                  const gchar *message_format, ...);
GtkWidget *gtk_message_dialog_new_with_markup(GtkWindow *parent, GtkDialogFlags flags,
                                              GtkMessageType type, GtkButtonsType buttons,
                                              const gchar *message_format, ...);
void gtk_message_dialog_set_markup(GtkMessageDialog *message_dialog, const gchar *str);
void gtk_message_dialog_format_secondary_text(GtkMessageDialog *message_dialog, const gchar *message_format, ...);

/* paned / list box / flow box / action bar / info bar / search / spinner / level bar / statusbar */
GtkWidget *gtk_paned_new(GtkOrientation orientation);
void gtk_paned_add1(GtkPaned *paned, GtkWidget *child);
void gtk_paned_add2(GtkPaned *paned, GtkWidget *child);
void gtk_paned_pack1(GtkPaned *paned, GtkWidget *child, gboolean resize, gboolean shrink);
void gtk_paned_pack2(GtkPaned *paned, GtkWidget *child, gboolean resize, gboolean shrink);
void gtk_paned_set_position(GtkPaned *paned, gint position);
gint gtk_paned_get_position(GtkPaned *paned);
void gtk_paned_set_wide_handle(GtkPaned *paned, gboolean wide);
gboolean gtk_paned_get_wide_handle(GtkPaned *paned);
GtkWidget *gtk_paned_get_child1(GtkPaned *paned);
GtkWidget *gtk_paned_get_child2(GtkPaned *paned);

GtkWidget *gtk_list_box_new(void);
GtkWidget *gtk_list_box_row_new(void);
void gtk_list_box_row_set_child(GtkListBoxRow *row, GtkWidget *child);
GtkWidget *gtk_list_box_row_get_child(GtkListBoxRow *row);
gint gtk_list_box_row_get_index(GtkListBoxRow *row);
void gtk_list_box_row_set_activatable(GtkListBoxRow *row, gboolean setting);
gboolean gtk_list_box_row_get_activatable(GtkListBoxRow *row);
void gtk_list_box_row_set_selectable(GtkListBoxRow *row, gboolean setting);
gboolean gtk_list_box_row_get_selectable(GtkListBoxRow *row);
void gtk_list_box_row_changed(GtkListBoxRow *row);
void gtk_list_box_append(GtkListBox *box, GtkWidget *child);
void gtk_list_box_prepend(GtkListBox *box, GtkWidget *child);
void gtk_list_box_insert(GtkListBox *box, GtkWidget *child, gint position);
void gtk_list_box_remove(GtkListBox *box, GtkWidget *child);
GtkListBoxRow *gtk_list_box_get_row_at_index(GtkListBox *box, gint index_);
GtkListBoxRow *gtk_list_box_get_row_at_y(GtkListBox *box, gint y);
GtkListBoxRow *gtk_list_box_get_selected_row(GtkListBox *box);
GtkListBoxRow *gtk_list_box_get_active_row(GtkListBox *box);
void gtk_list_box_select_row(GtkListBox *box, GtkListBoxRow *row);
void gtk_list_box_select_all(GtkListBox *box);
void gtk_list_box_unselect_all(GtkListBox *box);
void gtk_list_box_unselect_row(GtkListBox *box, GtkListBoxRow *row);
void gtk_list_box_set_selection_mode(GtkListBox *box, GtkSelectionMode mode);
GtkSelectionMode gtk_list_box_get_selection_mode(GtkListBox *box);
void gtk_list_box_set_activate_on_single_click(GtkListBox *box, gboolean single);
gboolean gtk_list_box_get_activate_on_single_click(GtkListBox *box);
void gtk_list_box_set_placeholder(GtkListBox *box, GtkWidget *placeholder);
GList *gtk_list_box_get_selected_rows(GtkListBox *box);
void gtk_list_box_invalidate_filter(GtkListBox *box);
void gtk_list_box_invalidate_sort(GtkListBox *box);
void gtk_list_box_row_set_header(GtkListBoxRow *row, GtkWidget *header);
GtkWidget *gtk_list_box_row_get_header(GtkListBoxRow *row);

GtkWidget *gtk_flow_box_new(void);
GtkWidget *gtk_flow_box_child_new(void);
void gtk_flow_box_child_set_child(GtkFlowBoxChild *child, GtkWidget *widget);
GtkWidget *gtk_flow_box_child_get_child(GtkFlowBoxChild *child);
gint gtk_flow_box_child_get_index(GtkFlowBoxChild *child);
void gtk_flow_box_append(GtkFlowBox *box, GtkWidget *child);
void gtk_flow_box_prepend(GtkFlowBox *box, GtkWidget *child);
void gtk_flow_box_insert(GtkFlowBox *box, GtkWidget *child, gint position);
void gtk_flow_box_remove(GtkFlowBox *box, GtkWidget *child);
void gtk_flow_box_set_selection_mode(GtkFlowBox *box, GtkSelectionMode mode);
GtkSelectionMode gtk_flow_box_get_selection_mode(GtkFlowBox *box);
void gtk_flow_box_set_homogeneous(GtkFlowBox *box, gboolean homogeneous);
gboolean gtk_flow_box_get_homogeneous(GtkFlowBox *box);
void gtk_flow_box_set_min_children_per_line(GtkFlowBox *box, guint n_children);
void gtk_flow_box_set_max_children_per_line(GtkFlowBox *box, guint n_children);
void gtk_flow_box_set_column_spacing(GtkFlowBox *box, guint spacing);
void gtk_flow_box_set_row_spacing(GtkFlowBox *box, guint spacing);
void gtk_flow_box_select_child(GtkFlowBox *box, GtkFlowBoxChild *child);
void gtk_flow_box_unselect_child(GtkFlowBox *box, GtkFlowBoxChild *child);
void gtk_flow_box_select_all(GtkFlowBox *box);
void gtk_flow_box_unselect_all(GtkFlowBox *box);
GtkFlowBoxChild *gtk_flow_box_get_child_at_index(GtkFlowBox *box, gint idx);
GtkFlowBoxChild *gtk_flow_box_get_child_at_pos(GtkFlowBox *box, gint x, gint y);
GList *gtk_flow_box_get_selected_children(GtkFlowBox *box);
void gtk_flow_box_invalidate_filter(GtkFlowBox *box);
void gtk_flow_box_invalidate_sort(GtkFlowBox *box);

GtkWidget *gtk_action_bar_new(void);
void gtk_action_bar_pack_start(GtkActionBar *bar, GtkWidget *child);
void gtk_action_bar_pack_end(GtkActionBar *bar, GtkWidget *child);
void gtk_action_bar_set_center_widget(GtkActionBar *bar, GtkWidget *center_widget);
GtkWidget *gtk_action_bar_get_center_widget(GtkActionBar *bar);

GtkWidget *gtk_info_bar_new(void);
GtkWidget *gtk_info_bar_new_with_buttons(const gchar *first_button_text, ...);
GtkWidget *gtk_info_bar_get_content_area(GtkInfoBar *info_bar);
GtkWidget *gtk_info_bar_get_action_area(GtkInfoBar *info_bar);
void gtk_info_bar_add_button(GtkInfoBar *info_bar, const gchar *button_text, gint response_id);
void gtk_info_bar_add_action_widget(GtkInfoBar *info_bar, GtkWidget *child, gint response_id);
void gtk_info_bar_set_response_sensitive(GtkInfoBar *info_bar, gint response_id, gboolean setting);
void gtk_info_bar_set_default_response(GtkInfoBar *info_bar, gint response_id);
void gtk_info_bar_response(GtkInfoBar *info_bar, gint response_id);
void gtk_info_bar_set_message_type(GtkInfoBar *info_bar, GtkMessageType message_type);
GtkMessageType gtk_info_bar_get_message_type(GtkInfoBar *info_bar);
void gtk_info_bar_set_show_close_button(GtkInfoBar *info_bar, gboolean setting);
gboolean gtk_info_bar_get_show_close_button(GtkInfoBar *info_bar);
void gtk_info_bar_set_revealed(GtkInfoBar *info_bar, gboolean revealed);
gboolean gtk_info_bar_get_revealed(GtkInfoBar *info_bar);

GtkWidget *gtk_search_bar_new(void);
void gtk_search_bar_connect_entry(GtkSearchBar *bar, GtkEntry *entry);
GtkEntry *gtk_search_bar_get_entry(GtkSearchBar *bar);
void gtk_search_bar_set_search_mode(GtkSearchBar *bar, gboolean search_mode);
gboolean gtk_search_bar_get_search_mode(GtkSearchBar *bar);
void gtk_search_bar_set_show_close_button(GtkSearchBar *bar, gboolean visible);
gboolean gtk_search_bar_get_show_close_button(GtkSearchBar *bar);
gboolean gtk_search_bar_handle_event(GtkSearchBar *bar, GdkEvent *event);
GtkWidget *gtk_search_entry_new(void);
void gtk_search_entry_set_placeholder_text(GtkSearchEntry *entry, const gchar *text);

GtkWidget *gtk_spinner_new(void);
void gtk_spinner_start(GtkSpinner *spinner);
void gtk_spinner_stop(GtkSpinner *spinner);
gboolean gtk_spinner_get_spinning(GtkSpinner *spinner);
void gtk_spinner_set_spinning(GtkSpinner *spinner, gboolean spinning);

typedef enum {
    GTK_LEVEL_BAR_MODE_CONTINUOUS,
    GTK_LEVEL_BAR_MODE_DISCRETE
} GtkLevelBarMode;

GtkWidget *gtk_level_bar_new(void);
GtkWidget *gtk_level_bar_new_for_interval(gdouble min_value, gdouble max_value);
void gtk_level_bar_set_value(GtkLevelBar *bar, gdouble value);
gdouble gtk_level_bar_get_value(GtkLevelBar *bar);
void gtk_level_bar_set_min_value(GtkLevelBar *bar, gdouble value);
gdouble gtk_level_bar_get_min_value(GtkLevelBar *bar);
void gtk_level_bar_set_max_value(GtkLevelBar *bar, gdouble value);
gdouble gtk_level_bar_get_max_value(GtkLevelBar *bar);
void gtk_level_bar_set_mode(GtkLevelBar *bar, GtkLevelBarMode mode);
GtkLevelBarMode gtk_level_bar_get_mode(GtkLevelBar *bar);
void gtk_level_bar_add_offset_value(GtkLevelBar *bar, const gchar *name, gdouble value);
void gtk_level_bar_remove_offset_value(GtkLevelBar *bar, const gchar *name);
gboolean gtk_level_bar_get_offset_value(GtkLevelBar *bar, const gchar *name, gdouble *value);

GtkWidget *gtk_statusbar_new(void);
guint gtk_statusbar_get_context_id(GtkStatusbar *statusbar, const gchar *context_description);
guint gtk_statusbar_push(GtkStatusbar *statusbar, guint context_id, const gchar *text);
void gtk_statusbar_pop(GtkStatusbar *statusbar, guint context_id);
void gtk_statusbar_remove(GtkStatusbar *statusbar, guint context_id, guint message_id);
void gtk_statusbar_remove_all(GtkStatusbar *statusbar, guint context_id);
GtkWidget *gtk_statusbar_get_message_area(GtkStatusbar *statusbar);

typedef enum {
    GTK_FILE_CHOOSER_ACTION_OPEN,
    GTK_FILE_CHOOSER_ACTION_SAVE,
    GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER,
    GTK_FILE_CHOOSER_ACTION_CREATE_FOLDER
} GtkFileChooserAction;

typedef enum {
    GTK_ENTRY_ICON_PRIMARY,
    GTK_ENTRY_ICON_SECONDARY
} GtkEntryIconPosition;

typedef enum {
    GTK_IMAGE_EMPTY,
    GTK_IMAGE_PIXBUF,
    GTK_IMAGE_STOCK,
    GTK_IMAGE_ICON_NAME,
    GTK_IMAGE_GICON,
    GTK_IMAGE_ANIMATION
} GtkImageType;

typedef enum {
    GTK_ARROW_UP,
    GTK_ARROW_DOWN,
    GTK_ARROW_LEFT,
    GTK_ARROW_RIGHT,
    GTK_ARROW_NONE
} GtkArrowType;

typedef enum {
    GTK_SIZE_GROUP_NONE,
    GTK_SIZE_GROUP_HORIZONTAL,
    GTK_SIZE_GROUP_VERTICAL,
    GTK_SIZE_GROUP_BOTH
} GtkSizeGroupMode;

typedef enum {
    GTK_BUTTONBOX_SPREAD = 1,
    GTK_BUTTONBOX_EDGE,
    GTK_BUTTONBOX_START,
    GTK_BUTTONBOX_END,
    GTK_BUTTONBOX_CENTER,
    GTK_BUTTONBOX_EXPAND
} GtkButtonBoxStyle;

typedef enum {
    GTK_CALENDAR_SHOW_HEADING = 1 << 0,
    GTK_CALENDAR_SHOW_DAY_NAMES = 1 << 1,
    GTK_CALENDAR_NO_MONTH_CHANGE = 1 << 2,
    GTK_CALENDAR_SHOW_WEEK_NUMBERS = 1 << 5,
    GTK_CALENDAR_SHOW_DETAILS = 1 << 6,
    GTK_CALENDAR_SHOW_WEEKDAYS = 1 << 7
} GtkCalendarDisplayOptions;

/* popover */
GtkWidget *gtk_popover_new(GtkWidget *relative_to);
void gtk_popover_set_relative_to(GtkPopover *popover, GtkWidget *relative_to);
GtkWidget *gtk_popover_get_relative_to(GtkPopover *popover);
void gtk_popover_set_position(GtkPopover *popover, GtkPositionType position);
GtkPositionType gtk_popover_get_position(GtkPopover *popover);
void gtk_popover_set_modal(GtkPopover *popover, gboolean modal);
gboolean gtk_popover_get_modal(GtkPopover *popover);
void gtk_popover_set_constrain_to(GtkPopover *popover, gint constraint);
gint gtk_popover_get_constrain_to(GtkPopover *popover);
void gtk_popover_set_pointing_to(GtkPopover *popover, const GdkRectangle *rect);
gboolean gtk_popover_get_pointing_to(GtkPopover *popover, GdkRectangle *rect);
void gtk_popover_set_transitions_enabled(GtkPopover *popover, gboolean transitions_enabled);
void gtk_popover_popup(GtkPopover *popover);
void gtk_popover_popdown(GtkPopover *popover);
gboolean gtk_popover_get_visible(GtkPopover *popover);

/* calendar */
GtkWidget *gtk_calendar_new(void);
void gtk_calendar_select_month(GtkCalendar *calendar, guint month, guint year);
void gtk_calendar_select_day(GtkCalendar *calendar, guint day);
void gtk_calendar_mark_day(GtkCalendar *calendar, guint day);
void gtk_calendar_unmark_day(GtkCalendar *calendar, guint day);
void gtk_calendar_clear_marks(GtkCalendar *calendar);
gboolean gtk_calendar_get_day_is_marked(GtkCalendar *calendar, guint day);
void gtk_calendar_get_date(GtkCalendar *calendar, guint *year, guint *month, guint *day);
void gtk_calendar_set_display_options(GtkCalendar *calendar, GtkCalendarDisplayOptions flags);
GtkCalendarDisplayOptions gtk_calendar_get_display_options(GtkCalendar *calendar);
void gtk_calendar_set_detail_func(GtkCalendar *calendar, gpointer func, gpointer data, GDestroyNotify destroy);
void gtk_calendar_freeze(GtkCalendar *calendar);
void gtk_calendar_thaw(GtkCalendar *calendar);

/* button box / aspect frame / legacy box & separator constructors */
GtkWidget *gtk_button_box_new(GtkOrientation orientation);
GtkWidget *gtk_hbutton_box_new(void);
GtkWidget *gtk_vbutton_box_new(void);
void gtk_button_box_set_layout(GtkButtonBox *widget, GtkButtonBoxStyle layout_style);
GtkButtonBoxStyle gtk_button_box_get_layout(GtkButtonBox *widget);
void gtk_button_box_set_child_secondary(GtkButtonBox *widget, GtkWidget *child, gboolean is_secondary);
gboolean gtk_button_box_get_child_secondary(GtkButtonBox *widget, GtkWidget *child);
void gtk_button_box_set_child_non_homogeneous(GtkButtonBox *widget, GtkWidget *child, gboolean non_homogeneous);
gboolean gtk_button_box_get_child_non_homogeneous(GtkButtonBox *widget, GtkWidget *child);
GtkWidget *gtk_aspect_frame_new(const gchar *label, gfloat xalign, gfloat yalign, gfloat ratio, gboolean obey_child);
void gtk_aspect_frame_set(GtkAspectFrame *aspect_frame, gfloat xalign, gfloat yalign, gfloat ratio, gboolean obey_child);
GtkWidget *gtk_hbox_new(gboolean homogeneous, gint spacing);
GtkWidget *gtk_vbox_new(gboolean homogeneous, gint spacing);
GtkWidget *gtk_hseparator_new(void);
GtkWidget *gtk_vseparator_new(void);

/* color button / font button / link button */
GtkWidget *gtk_color_button_new(void);
GtkWidget *gtk_color_button_new_with_rgba(const GdkRGBA *rgba);
GtkWidget *gtk_color_button_new_with_color(const GdkColor *color);
void gtk_color_button_set_rgba(GtkColorButton *button, const GdkRGBA *color);
void gtk_color_button_get_rgba(GtkColorButton *button, GdkRGBA *color);
void gtk_color_button_set_color(GtkColorButton *button, const GdkColor *color);
void gtk_color_button_get_color(GtkColorButton *button, GdkColor *color);
void gtk_color_button_set_alpha(GtkColorButton *button, guint16 alpha);
guint16 gtk_color_button_get_alpha(GtkColorButton *button);
void gtk_color_button_set_use_alpha(GtkColorButton *button, gboolean use_alpha);
gboolean gtk_color_button_get_use_alpha(GtkColorButton *button);
void gtk_color_button_set_title(GtkColorButton *button, const gchar *title);
const gchar *gtk_color_button_get_title(GtkColorButton *button);
GtkWidget *gtk_font_button_new(void);
GtkWidget *gtk_font_button_new_with_font(const gchar *fontname);
gboolean gtk_font_button_set_font_name(GtkFontButton *button, const gchar *fontname);
const gchar *gtk_font_button_get_font_name(GtkFontButton *button);
void gtk_font_button_set_use_font(GtkFontButton *button, gboolean use_font);
gboolean gtk_font_button_get_use_font(GtkFontButton *button);
void gtk_font_button_set_use_size(GtkFontButton *button, gboolean use_size);
gboolean gtk_font_button_get_use_size(GtkFontButton *button);
void gtk_font_button_set_show_style(GtkFontButton *button, gboolean show_style);
gboolean gtk_font_button_get_show_style(GtkFontButton *button);
void gtk_font_button_set_show_size(GtkFontButton *button, gboolean show_size);
gboolean gtk_font_button_get_show_size(GtkFontButton *button);
void gtk_font_button_set_title(GtkFontButton *button, const gchar *title);
const gchar *gtk_font_button_get_title(GtkFontButton *button);
GtkWidget *gtk_link_button_new(const gchar *uri);
GtkWidget *gtk_link_button_new_with_label(const gchar *uri, const gchar *label);
void gtk_link_button_set_uri(GtkLinkButton *link_button, const gchar *uri);
const gchar *gtk_link_button_get_uri(GtkLinkButton *link_button);
void gtk_link_button_set_visited(GtkLinkButton *link_button, gboolean visited);
gboolean gtk_link_button_get_visited(GtkLinkButton *link_button);

/* event box / viewport / arrow */
GtkWidget *gtk_event_box_new(void);
void gtk_event_box_set_visible_window(GtkEventBox *event_box, gboolean visible_window);
gboolean gtk_event_box_get_visible_window(GtkEventBox *event_box);
void gtk_event_box_set_above_child(GtkEventBox *event_box, gboolean above_child);
gboolean gtk_event_box_get_above_child(GtkEventBox *event_box);
GtkWidget *gtk_viewport_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment);
void gtk_viewport_set_shadow_type(GtkViewport *viewport, GtkShadowType type);
GtkShadowType gtk_viewport_get_shadow_type(GtkViewport *viewport);
GtkWidget *gtk_arrow_new(GtkArrowType arrow_type, GtkShadowType shadow_type);
void gtk_arrow_set(GtkArrow *arrow, GtkArrowType arrow_type, GtkShadowType shadow_type);

/* size group / entry completion */
GtkSizeGroup *gtk_size_group_new(GtkSizeGroupMode mode);
void gtk_size_group_add_widget(GtkSizeGroup *size_group, GtkWidget *widget);
void gtk_size_group_remove_widget(GtkSizeGroup *size_group, GtkWidget *widget);
GList *gtk_size_group_get_widgets(GtkSizeGroup *size_group);
void gtk_size_group_set_mode(GtkSizeGroup *size_group, GtkSizeGroupMode mode);
GtkSizeGroupMode gtk_size_group_get_mode(GtkSizeGroup *size_group);
GtkEntryCompletion *gtk_entry_completion_new(void);
void gtk_entry_completion_set_model(GtkEntryCompletion *completion, GtkTreeModel *model);
GtkTreeModel *gtk_entry_completion_get_model(GtkEntryCompletion *completion);
void gtk_entry_completion_set_text_column(GtkEntryCompletion *completion, gint column);
gint gtk_entry_completion_get_text_column(GtkEntryCompletion *completion);
void gtk_entry_completion_set_minimum_key_length(GtkEntryCompletion *completion, gint length);
gint gtk_entry_completion_get_minimum_key_length(GtkEntryCompletion *completion);
void gtk_entry_completion_set_popup_completion(GtkEntryCompletion *completion, gboolean popup_completion);
gboolean gtk_entry_completion_get_popup_completion(GtkEntryCompletion *completion);
void gtk_entry_completion_set_inline_completion(GtkEntryCompletion *completion, gboolean inline_completion);
gboolean gtk_entry_completion_get_inline_completion(GtkEntryCompletion *completion);
void gtk_entry_completion_set_popup_set_width(GtkEntryCompletion *completion, gboolean popup_set_width);
gboolean gtk_entry_completion_get_popup_set_width(GtkEntryCompletion *completion);

/* scale button / volume button / radio tool button / popover menu */
GtkWidget *gtk_scale_button_new(GtkIconSize size, gdouble min, gdouble max, gdouble step, const gchar **icons);
void gtk_scale_button_set_value(GtkScaleButton *button, gdouble value);
gdouble gtk_scale_button_get_value(GtkScaleButton *button);
void gtk_scale_button_set_icons(GtkScaleButton *button, const gchar **icons);
const gchar **gtk_scale_button_get_icons(GtkScaleButton *button);
void gtk_scale_button_set_orientation(GtkScaleButton *button, GtkOrientation orientation);
GtkOrientation gtk_scale_button_get_orientation(GtkScaleButton *button);
GtkWidget *gtk_volume_button_new(void);
void gtk_volume_button_set_icon_name(GtkVolumeButton *button, const gchar *icon_name);
GtkWidget *gtk_radio_tool_button_new(GSList *group);
GtkWidget *gtk_radio_tool_button_new_with_label(GSList *group, const gchar *label);
GtkWidget *gtk_radio_tool_button_new_from_widget(GtkRadioToolButton *group);
GtkWidget *gtk_radio_tool_button_new_with_label_from_widget(GtkRadioToolButton *group, const gchar *label);
void gtk_radio_tool_button_set_group(GtkRadioToolButton *button, GSList *group);
GSList *gtk_radio_tool_button_get_group(GtkRadioToolButton *button);
GtkWidget *gtk_popover_menu_new(void);
gboolean gtk_popover_menu_add_child(GtkPopoverMenu *popover, GtkWidget *child, const gchar *id);
gboolean gtk_popover_menu_open_submenu(GtkPopoverMenu *popover, const gchar *name);
void gtk_menu_button_set_popover(GtkMenuButton *menu_button, GtkWidget *popover);
GtkWidget *gtk_menu_button_get_popover(GtkMenuButton *menu_button);

/* about dialog */
GtkWidget *gtk_about_dialog_new(void);
void gtk_about_dialog_set_program_name(GtkAboutDialog *about, const gchar *name);
const gchar *gtk_about_dialog_get_program_name(GtkAboutDialog *about);
void gtk_about_dialog_set_version(GtkAboutDialog *about, const gchar *version);
const gchar *gtk_about_dialog_get_version(GtkAboutDialog *about);
void gtk_about_dialog_set_comments(GtkAboutDialog *about, const gchar *comments);
const gchar *gtk_about_dialog_get_comments(GtkAboutDialog *about);
void gtk_about_dialog_set_copyright(GtkAboutDialog *about, const gchar *copyright);
const gchar *gtk_about_dialog_get_copyright(GtkAboutDialog *about);
void gtk_about_dialog_set_website(GtkAboutDialog *about, const gchar *website);
const gchar *gtk_about_dialog_get_website(GtkAboutDialog *about);
void gtk_about_dialog_set_website_label(GtkAboutDialog *about, const gchar *website_label);
const gchar *gtk_about_dialog_get_website_label(GtkAboutDialog *about);
void gtk_about_dialog_set_authors(GtkAboutDialog *about, const gchar **authors);
void gtk_about_dialog_set_license(GtkAboutDialog *about, const gchar *license);
const gchar *gtk_about_dialog_get_license(GtkAboutDialog *about);
void gtk_about_dialog_set_logo_icon_name(GtkAboutDialog *about, const gchar *icon_name);
void gtk_about_dialog_set_wrap_license(GtkAboutDialog *about, gboolean wrap_license);
gboolean gtk_about_dialog_get_wrap_license(GtkAboutDialog *about);

/* layout (fixed-position container with size bookkeeping) */
GtkWidget *gtk_layout_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment);
void gtk_layout_put(GtkLayout *layout, GtkWidget *child_widget, gint x, gint y);
void gtk_layout_move(GtkLayout *layout, GtkWidget *child_widget, gint x, gint y);
void gtk_layout_set_size(GtkLayout *layout, guint width, guint height);
void gtk_layout_get_size(GtkLayout *layout, guint *width, guint *height);
GtkAdjustment *gtk_layout_get_hadjustment(GtkLayout *layout);
GtkAdjustment *gtk_layout_get_vadjustment(GtkLayout *layout);

/* file chooser */
GtkWidget *gtk_file_chooser_dialog_new(const gchar *title, GtkWindow *parent,
                                       GtkFileChooserAction action,
                                       const gchar *first_button_text, ...);
void gtk_file_chooser_set_current_folder(GtkFileChooser *chooser, const gchar *filename);
gchar *gtk_file_chooser_get_current_folder(GtkFileChooser *chooser);
void gtk_file_chooser_set_filename(GtkFileChooser *chooser, const gchar *filename);
gchar *gtk_file_chooser_get_filename(GtkFileChooser *chooser);
void gtk_file_chooser_set_current_name(GtkFileChooser *chooser, const gchar *name);
gchar *gtk_file_chooser_get_current_name(GtkFileChooser *chooser);
void gtk_file_chooser_set_select_multiple(GtkFileChooser *chooser, gboolean select_multiple);
gboolean gtk_file_chooser_get_select_multiple(GtkFileChooser *chooser);
GSList *gtk_file_chooser_get_filenames(GtkFileChooser *chooser);
void gtk_file_chooser_set_local_only(GtkFileChooser *chooser, gboolean local_only);
gboolean gtk_file_chooser_get_local_only(GtkFileChooser *chooser);
void gtk_file_chooser_add_filter(GtkFileChooser *chooser, GtkFileFilter *filter);
void gtk_file_chooser_set_filter(GtkFileChooser *chooser, GtkFileFilter *filter);
GtkFileFilter *gtk_file_chooser_get_filter(GtkFileChooser *chooser);
GtkFileFilter *gtk_file_filter_new(void);
void gtk_file_filter_set_name(GtkFileFilter *filter, const gchar *name);
const gchar *gtk_file_filter_get_name(GtkFileFilter *filter);
void gtk_file_filter_add_pattern(GtkFileFilter *filter, const gchar *pattern);
GtkWidget *gtk_file_chooser_button_new(const gchar *title, GtkFileChooserAction action);
GtkWidget *gtk_file_chooser_button_new_with_dialog(GtkWidget *dialog);
void gtk_file_chooser_button_set_title(GtkFileChooserButton *button, const gchar *title);
const gchar *gtk_file_chooser_button_get_title(GtkFileChooserButton *button);
gint gtk_file_chooser_button_get_width_chars(GtkFileChooserButton *button);
void gtk_file_chooser_button_set_width_chars(GtkFileChooserButton *button, gint n_chars);

/* entry completion and icons */
void gtk_entry_set_completion(GtkEntry *entry, GtkEntryCompletion *completion);
GtkEntryCompletion *gtk_entry_get_completion(GtkEntry *entry);
void gtk_entry_set_icon_from_icon_name(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *icon_name);
void gtk_entry_set_icon_from_pixbuf(GtkEntry *entry, GtkEntryIconPosition icon_pos, gpointer pixbuf);
void gtk_entry_set_icon_tooltip_text(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *tooltip);
gchar *gtk_entry_get_icon_name(GtkEntry *entry, GtkEntryIconPosition icon_pos);
GtkImageType gtk_entry_get_icon_storage_type(GtkEntry *entry, GtkEntryIconPosition icon_pos);
gboolean gtk_entry_get_icon_activatable(GtkEntry *entry, GtkEntryIconPosition icon_pos);
void gtk_entry_set_icon_activatable(GtkEntry *entry, GtkEntryIconPosition icon_pos, gboolean activatable);

/* extra window helpers */
void gtk_window_set_transient_for(GtkWindow *window, GtkWindow *parent);
GtkWindow *gtk_window_get_transient_for(GtkWindow *window);
gboolean gtk_window_get_modal(GtkWindow *window);
gboolean gtk_window_get_decorated(GtkWindow *window);
void gtk_window_get_default_size(GtkWindow *window, gint *width, gint *height);
void gtk_window_set_role(GtkWindow *window, const gchar *role);
const gchar *gtk_window_get_role(GtkWindow *window);
void gtk_window_set_skip_pager_hint(GtkWindow *window, gboolean setting);
void gtk_window_set_accept_focus(GtkWindow *window, gboolean setting);
void gtk_window_set_focus_on_map(GtkWindow *window, gboolean setting);
void gtk_window_set_urgency_hint(GtkWindow *window, gboolean setting);
void gtk_window_set_gravity(GtkWindow *window, gint gravity);
void gtk_window_set_icon_from_file(GtkWindow *window, const gchar *filename, GError **err);
void gtk_window_set_default_icon_name(const gchar *name);
void gtk_window_set_auto_startup_notification(gboolean setting);

/* drawing area and widget allocation helpers */
GtkWidget *gtk_drawing_area_new(void);
int gtk_widget_get_allocated_width(GtkWidget *widget);
int gtk_widget_get_allocated_height(GtkWidget *widget);
GdkWindow *gtk_widget_get_window(GtkWidget *widget);

/* menus, menu bar, menu items */
typedef enum {
    GTK_TOOLBAR_ICONS,
    GTK_TOOLBAR_TEXT,
    GTK_TOOLBAR_BOTH,
    GTK_TOOLBAR_BOTH_HORIZ
} GtkToolbarStyle;

GtkWidget *gtk_menu_bar_new(void);
GtkWidget *gtk_menu_bar_new_from_model(gpointer model);
void gtk_menu_bar_set_pack_direction(GtkMenuBar *menubar, gint direction);
void gtk_menu_bar_set_child_pack_direction(GtkMenuBar *menubar, gint direction);
GtkWidget *gtk_menu_new(void);
GtkWidget *gtk_menu_new_from_model(gpointer model);
GtkWidget *gtk_menu_shell_get_parent_shell(GtkMenuShell *menu_shell);
void gtk_menu_shell_append(GtkMenuShell *menu_shell, GtkWidget *child);
void gtk_menu_shell_prepend(GtkMenuShell *menu_shell, GtkWidget *child);
void gtk_menu_shell_insert(GtkMenuShell *menu_shell, GtkWidget *child, gint position);
void gtk_menu_shell_remove(GtkMenuShell *menu_shell, GtkWidget *child);
void gtk_menu_shell_set_take_focus(GtkMenuShell *menu_shell, gboolean take_focus);
void gtk_menu_shell_select_first(GtkMenuShell *menu_shell, gboolean search_sensitive);
void gtk_menu_shell_select_item(GtkMenuShell *menu_shell, GtkWidget *menu_item);
GtkWidget *gtk_menu_shell_get_selected_item(GtkMenuShell *menu_shell);
void gtk_menu_shell_cancel(GtkMenuShell *menu_shell);
void gtk_menu_shell_deactivate(GtkMenuShell *menu_shell);
void gtk_menu_shell_activate_item(GtkMenuShell *menu_shell, GtkWidget *menu_item, gboolean force_deactivate);
void gtk_menu_set_active(GtkMenu *menu, guint index);
void gtk_menu_set_accel_group(GtkMenu *menu, GtkAccelGroup *accel_group);
void gtk_menu_reorder_child(GtkMenu *menu, GtkWidget *child, gint position);
void gtk_menu_popup(GtkMenu *menu, GtkWidget *parent_menu_shell, GtkWidget *parent_menu_item,
                    GdkEventButton *trigger_event, GtkWidget *attach_widget, gpointer position_func, gpointer data);
void gtk_menu_popup_at_widget(GtkMenu *menu, GtkWidget *widget, gint gdk_gravity, gint gdk_anchor_hints, gpointer trigger_event);
void gtk_menu_popup_at_pointer(GtkMenu *menu, gpointer trigger_event);
void gtk_menu_popdown(GtkMenu *menu);
GtkWidget *gtk_menu_get_attach_widget(GtkMenu *menu);
GtkWidget *gtk_menu_item_new(void);
GtkWidget *gtk_menu_item_new_with_label(const gchar *label);
GtkWidget *gtk_menu_item_new_with_mnemonic(const gchar *label);
void gtk_menu_item_set_label(GtkMenuItem *menu_item, const gchar *label);
const gchar *gtk_menu_item_get_label(GtkMenuItem *menu_item);
void gtk_menu_item_set_use_underline(GtkMenuItem *menu_item, gboolean setting);
void gtk_menu_item_set_submenu(GtkMenuItem *menu_item, GtkWidget *submenu);
GtkWidget *gtk_menu_item_get_submenu(GtkMenuItem *menu_item);
void gtk_menu_item_set_right_justified(GtkMenuItem *menu_item, gboolean right_justified);
void gtk_menu_item_set_accel_label(GtkMenuItem *menu_item, GtkWidget *accel_label);
void gtk_menu_item_set_reserve_indicator(GtkMenuItem *menu_item, gboolean reserve);
void gtk_menu_item_activate(GtkMenuItem *menu_item);
void gtk_menu_item_select(GtkMenuItem *menu_item);
void gtk_menu_item_deselect(GtkMenuItem *menu_item);
GtkWidget *gtk_check_menu_item_new(void);
GtkWidget *gtk_check_menu_item_new_with_label(const gchar *label);
GtkWidget *gtk_check_menu_item_new_with_mnemonic(const gchar *label);
void gtk_check_menu_item_set_active(GtkCheckMenuItem *check_menu_item, gboolean is_active);
gboolean gtk_check_menu_item_get_active(GtkCheckMenuItem *check_menu_item);
void gtk_check_menu_item_toggled(GtkCheckMenuItem *check_menu_item);
void gtk_check_menu_item_set_draw_as_radio(GtkCheckMenuItem *check_menu_item, gboolean draw_as_radio);
gboolean gtk_check_menu_item_get_draw_as_radio(GtkCheckMenuItem *check_menu_item);
void gtk_check_menu_item_set_show_toggle(GtkCheckMenuItem *menu_item, gboolean always);
void gtk_check_menu_item_set_inconsistent(GtkCheckMenuItem *check_menu_item, gboolean setting);
GtkWidget *gtk_radio_menu_item_new(GSList *group);
GtkWidget *gtk_radio_menu_item_new_with_label(GSList *group, const gchar *label);
GtkWidget *gtk_radio_menu_item_new_with_mnemonic(GSList *group, const gchar *label);
GtkWidget *gtk_radio_menu_item_new_from_widget(GtkRadioMenuItem *group);
GtkWidget *gtk_radio_menu_item_new_with_label_from_widget(GtkRadioMenuItem *group, const gchar *label);
GtkWidget *gtk_radio_menu_item_new_with_mnemonic_from_widget(GtkRadioMenuItem *group, const gchar *label);
GSList *gtk_radio_menu_item_get_group(GtkRadioMenuItem *radio_menu_item);
void gtk_radio_menu_item_set_group(GtkRadioMenuItem *radio_menu_item, GSList *group);
void gtk_radio_menu_item_set_active(GtkRadioMenuItem *radio_menu_item, gboolean is_active);
gboolean gtk_radio_menu_item_get_active(GtkRadioMenuItem *radio_menu_item);
GtkWidget *gtk_separator_menu_item_new(void);
GtkWidget *gtk_image_menu_item_new(void);
GtkWidget *gtk_image_menu_item_new_with_label(const gchar *label);
GtkWidget *gtk_image_menu_item_new_with_mnemonic(const gchar *label);
GtkWidget *gtk_image_menu_item_new_from_stock(const gchar *stock_id, GtkAccelGroup *accel_group);
void gtk_image_menu_item_set_always_show_image(GtkImageMenuItem *image_menu_item, gboolean always_show);

/* menu button */
GtkWidget *gtk_menu_button_new(void);
void gtk_menu_button_set_popup(GtkMenuButton *menu_button, GtkWidget *menu);
GtkWidget *gtk_menu_button_get_popup(GtkMenuButton *menu_button);
void gtk_menu_button_set_menu_model(GtkMenuButton *menu_button, gpointer menu_model);
void gtk_menu_button_set_label(GtkMenuButton *menu_button, const gchar *label);
const gchar *gtk_menu_button_get_label(GtkMenuButton *menu_button);
void gtk_menu_button_set_use_popover(GtkMenuButton *menu_button, gboolean use_popover);
void gtk_menu_button_set_direction(GtkMenuButton *menu_button, gint direction);
void gtk_menu_button_set_arrow_type(GtkMenuButton *menu_button, gint arrow_type);
void gtk_menu_button_popup(GtkMenuButton *menu_button);
void gtk_menu_button_popdown(GtkMenuButton *menu_button);

/* toolbar and tool items */
GtkWidget *gtk_toolbar_new(void);
void gtk_toolbar_insert(GtkToolbar *toolbar, GtkToolItem *item, gint pos);
GtkToolItem *gtk_toolbar_get_nth_item(GtkToolbar *toolbar, gint n);
gint gtk_toolbar_get_n_items(GtkToolbar *toolbar);
void gtk_toolbar_set_style(GtkToolbar *toolbar, GtkToolbarStyle style);
GtkToolbarStyle gtk_toolbar_get_style(GtkToolbar *toolbar);
void gtk_toolbar_set_show_arrow(GtkToolbar *toolbar, gboolean show_arrow);
gboolean gtk_toolbar_get_show_arrow(GtkToolbar *toolbar);
void gtk_toolbar_set_icon_size(GtkToolbar *toolbar, gint icon_size);
void gtk_toolbar_set_orientation(GtkToolbar *toolbar, GtkOrientation orientation);
void gtk_toolbar_unset_style(GtkToolbar *toolbar);
GtkWidget *gtk_tool_item_new(void);
void gtk_tool_item_set_expand(GtkToolItem *tool_item, gboolean expand);
gboolean gtk_tool_item_get_expand(GtkToolItem *tool_item);
void gtk_tool_item_set_homogeneous(GtkToolItem *tool_item, gboolean homogeneous);
gboolean gtk_tool_item_get_homogeneous(GtkToolItem *tool_item);
void gtk_tool_item_set_is_important(GtkToolItem *tool_item, gboolean is_important);
gboolean gtk_tool_item_get_is_important(GtkToolItem *tool_item);
void gtk_tool_item_set_tooltip_text(GtkToolItem *tool_item, const gchar *text);
void gtk_tool_item_set_tooltip_markup(GtkToolItem *tool_item, const gchar *markup);
void gtk_tool_item_set_visible_horizontal(GtkToolItem *tool_item, gboolean visible_horizontal);
void gtk_tool_item_set_visible_vertical(GtkToolItem *tool_item, gboolean visible_vertical);
GtkWidget *gtk_tool_button_new(GtkWidget *icon_widget, const gchar *label);
GtkWidget *gtk_tool_button_new_from_stock(const gchar *stock_id);
void gtk_tool_button_set_label(GtkToolButton *button, const gchar *label);
const gchar *gtk_tool_button_get_label(GtkToolButton *button);
void gtk_tool_button_set_icon_name(GtkToolButton *button, const gchar *icon_name);
const gchar *gtk_tool_button_get_icon_name(GtkToolButton *button);
void gtk_tool_button_set_icon_widget(GtkToolButton *button, GtkWidget *icon_widget);
void gtk_tool_button_set_use_underline(GtkToolButton *button, gboolean use_underline);
void gtk_tool_button_set_stock_id(GtkToolButton *button, const gchar *stock_id);
const gchar *gtk_tool_button_get_stock_id(GtkToolButton *button);
GtkWidget *gtk_toggle_tool_button_new(void);
GtkWidget *gtk_toggle_tool_button_new_from_stock(const gchar *stock_id);
void gtk_toggle_tool_button_set_active(GtkToggleToolButton *button, gboolean is_active);
gboolean gtk_toggle_tool_button_get_active(GtkToggleToolButton *button);
GtkWidget *gtk_menu_tool_button_new(GtkWidget *icon_widget, const gchar *label);
GtkWidget *gtk_menu_tool_button_new_from_stock(const gchar *stock_id);
void gtk_menu_tool_button_set_menu(GtkMenuToolButton *button, GtkWidget *menu);
GtkWidget *gtk_menu_tool_button_get_menu(GtkMenuToolButton *button);
void gtk_menu_tool_button_set_arrow_tooltip_text(GtkMenuToolButton *button, const gchar *text);
GtkWidget *gtk_separator_tool_item_new(void);
void gtk_separator_tool_item_set_draw(GtkSeparatorToolItem *item, gboolean draw);
gboolean gtk_separator_tool_item_get_draw(GtkSeparatorToolItem *item);

/* accelerator / misc no-op compatibility hooks */
GtkAccelGroup *gtk_accel_group_new(void);
void gtk_widget_add_accelerator(GtkWidget *widget, const gchar *accel_signal,
                                GtkAccelGroup *accel_group, guint accel_key,
                                guint accel_mods, guint accel_flags);
void gtk_widget_set_no_show_all(GtkWidget *widget, gboolean no_show_all);
void gtk_widget_set_has_window(GtkWidget *widget, gboolean has_window);
void gtk_widget_set_realized(GtkWidget *widget, gboolean realized);
void gtk_widget_set_parent_window(GtkWidget *widget, gpointer parent_window);
void gtk_widget_set_double_buffered(GtkWidget *widget, gboolean double_buffered);
void gtk_window_set_type_hint(GtkWindow *window, gint hint);
void gtk_window_set_skip_taskbar_hint(GtkWindow *window, gboolean setting);
void gtk_window_set_visual(GtkWindow *window, gpointer visual);
void gtk_window_set_screen(GtkWindow *window, gpointer screen);
void gtk_widget_override_background_color(GtkWidget *widget, guint state, const GdkRGBA *color);
void gtk_widget_override_color(GtkWidget *widget, guint state, const GdkRGBA *color);
void gtk_widget_override_font(GtkWidget *widget, const PangoFontDescription *font_desc);

void gtk_widget_hide_on_delete(GtkWidget *widget);
void gtk_widget_set_direction(GtkWidget *widget, gint dir);
gint gtk_widget_get_allocated_width(GtkWidget *widget);
gint gtk_widget_get_allocated_height(GtkWidget *widget);
void gtk_widget_get_preferred_width(GtkWidget *widget, gint *minimal_width, gint *natural_width);
void gtk_widget_get_preferred_height(GtkWidget *widget, gint *minimal_height, gint *natural_height);
void gtk_widget_size_allocate(GtkWidget *widget, void *allocation);


/* ---- GtkBuilder ---- */
typedef struct _GtkBuilder GtkBuilder;
typedef struct _GtkBuilderClass GtkBuilderClass;
typedef guint GConnectFlags;
typedef void (*GtkBuilderConnectFunc) (GtkBuilder *builder, GObject *object, const gchar *signal_name,
                                       const gchar *handler_name, GObject *connect_object,
                                       GConnectFlags flags, gpointer user_data);
#define GTK_TYPE_BUILDER 2001
#define GTK_BUILDER_ERROR 1
GQuark gtk_builder_error_quark(void);
GType gtk_builder_get_type(void);
GtkBuilder *gtk_builder_new(void);
guint gtk_builder_add_from_file(GtkBuilder *builder, const gchar *filename, GError **error);
guint gtk_builder_add_from_resource(GtkBuilder *builder, const gchar *resource_path, GError **error);
guint gtk_builder_add_from_string(GtkBuilder *builder, const gchar *buffer, gssize length, GError **error);
guint gtk_builder_add_objects_from_file(GtkBuilder *builder, const gchar *filename, const gchar **object_ids, GError **error);
guint gtk_builder_add_objects_from_resource(GtkBuilder *builder, const gchar *resource_path, const gchar **object_ids, GError **error);
guint gtk_builder_add_objects_from_string(GtkBuilder *builder, const gchar *buffer, gssize length, const gchar **object_ids, GError **error);
GObject *gtk_builder_get_object(GtkBuilder *builder, const gchar *name);
GSList *gtk_builder_get_objects(GtkBuilder *builder);
void gtk_builder_expose_object(GtkBuilder *builder, const gchar *name, GObject *object);
void gtk_builder_connect_signals(GtkBuilder *builder, gpointer user_data);
void gtk_builder_connect_signals_full(GtkBuilder *builder, GtkBuilderConnectFunc func, gpointer user_data);
void gtk_builder_set_translation_domain(GtkBuilder *builder, const gchar *domain);
const gchar *gtk_builder_get_translation_domain(GtkBuilder *builder);
GType gtk_builder_get_type_from_name(GtkBuilder *builder, const char *type_name);
gboolean gtk_builder_value_from_string(GtkBuilder *builder, GParamSpec *pspec, const gchar *string, GValue *value, GError **error);
gboolean gtk_builder_value_from_string_type(GtkBuilder *builder, GType type, const gchar *string, GValue *value, GError **error);
GtkBuilder *gtk_builder_new_from_file(const gchar *filename);
GtkBuilder *gtk_builder_new_from_resource(const gchar *resource_path);
GtkBuilder *gtk_builder_new_from_string(const gchar *string, gssize length);
void gtk_builder_add_callback_symbol(GtkBuilder *builder, const gchar *callback_name, GCallback callback_symbol);
void gtk_builder_add_callback_symbols(GtkBuilder *builder, const gchar *first_callback_name, GCallback first_callback_symbol, ...);
GCallback gtk_builder_lookup_callback_symbol(GtkBuilder *builder, const gchar *callback_name);
void gtk_builder_set_application(GtkBuilder *builder, GtkApplication *application);
GtkApplication *gtk_builder_get_application(GtkBuilder *builder);
guint gtk_builder_extend_with_template(GtkBuilder *builder, GtkWidget *widget, GType template_type, const gchar *buffer, gssize length, GError **error);


/* ---- Clipboard / selection / atoms / pixbuf ---- */
typedef gpointer GdkAtom;
#define GDK_NONE ((GdkAtom)0)
#define GDK_ATOM_TO_POINTER(atom) (atom)
typedef struct _GtkClipboard GtkClipboard;
typedef struct _GtkTargetList GtkTargetList;
typedef struct _GtkSelectionData GtkSelectionData;
typedef struct _GtkTargetEntry {
    gchar *target;
    guint flags;
    guint info;
} GtkTargetEntry;
typedef enum {
    GTK_TARGET_SAME_APP = 1 << 0,
    GTK_TARGET_SAME_WIDGET = 1 << 1,
    GTK_TARGET_OTHER_APP = 1 << 2,
    GTK_TARGET_OTHER_WIDGET = 1 << 3
} GtkTargetFlags;
typedef void (*GtkClipboardGetFunc)(GtkClipboard *clipboard, GtkSelectionData *selection_data, guint info, gpointer user_data_or_owner);
typedef void (*GtkClipboardClearFunc)(GtkClipboard *clipboard, gpointer user_data_or_owner);
typedef void (*GtkClipboardReceivedFunc)(GtkClipboard *clipboard, GtkSelectionData *selection_data, gpointer data);
typedef void (*GtkClipboardTextReceivedFunc)(GtkClipboard *clipboard, const gchar *text, gpointer data);
typedef void (*GtkClipboardRichTextReceivedFunc)(GtkClipboard *clipboard, GdkAtom format, const guint8 *text, gsize length, gpointer data);
typedef void (*GtkClipboardImageReceivedFunc)(GtkClipboard *clipboard, GdkPixbuf *pixbuf, gpointer data);
typedef void (*GtkClipboardURIReceivedFunc)(GtkClipboard *clipboard, gchar **uris, gpointer data);
typedef void (*GtkClipboardTargetsReceivedFunc)(GtkClipboard *clipboard, GdkAtom *atoms, gint n_atoms, gpointer data);
#define G_TYPE_GTK_CLIPBOARD 2101
#define G_TYPE_GTK_TARGET_LIST 2102
#define G_TYPE_GTK_SELECTION_DATA 2103
#define G_TYPE_GTK_TARGET_ENTRY 2104
GType gtk_clipboard_get_type(void);
GType gtk_target_list_get_type(void);
GType gtk_selection_data_get_type(void);
GType gtk_target_entry_get_type(void);
GdkAtom gdk_atom_intern(const gchar *atom_string, gboolean only_if_exists);
GdkAtom gdk_atom_intern_static_string(const gchar *atom_string);
gchar *gdk_atom_name(GdkAtom atom);
#define GDK_SELECTION_PRIMARY (gdk_atom_intern_static_string("PRIMARY"))
#define GDK_SELECTION_CLIPBOARD (gdk_atom_intern_static_string("CLIPBOARD"))
#define GDK_TARGET_STRING (gdk_atom_intern_static_string("STRING"))
#define GDK_TARGET_TEXT (gdk_atom_intern_static_string("TEXT"))
#define GDK_TARGET_UTF8_STRING (gdk_atom_intern_static_string("UTF8_STRING"))
#define GDK_TARGET_TEXT_PLAIN (gdk_atom_intern_static_string("text/plain;charset=utf-8"))
#define GDK_TARGET_TEXT_URI_LIST (gdk_atom_intern_static_string("text/uri-list"))
#define GDK_TARGET_IMAGE_PNG (gdk_atom_intern_static_string("image/png"))
/* GdkPixbuf minimal in-memory support */
GdkPixbuf *gdk_pixbuf_new(GdkColorspace colorspace, gboolean has_alpha, int bits_per_sample, int width, int height);
GdkPixbuf *gdk_pixbuf_new_from_data(const guchar *data, GdkColorspace colorspace, gboolean has_alpha, int bits_per_sample, int width, int height, int rowstride, GDestroyNotify destroy_fn, gpointer destroy_data);
GdkPixbuf *gdk_pixbuf_new_from_file(const gchar *filename, GError **error);
GdkPixbuf *gdk_pixbuf_copy(const GdkPixbuf *pixbuf);
GdkPixbuf *gdk_pixbuf_ref(GdkPixbuf *pixbuf);
void gdk_pixbuf_unref(GdkPixbuf *pixbuf);
int gdk_pixbuf_get_width(const GdkPixbuf *pixbuf);
int gdk_pixbuf_get_height(const GdkPixbuf *pixbuf);
int gdk_pixbuf_get_n_channels(const GdkPixbuf *pixbuf);
int gdk_pixbuf_get_rowstride(const GdkPixbuf *pixbuf);
int gdk_pixbuf_get_bits_per_sample(const GdkPixbuf *pixbuf);
gboolean gdk_pixbuf_get_has_alpha(const GdkPixbuf *pixbuf);
guchar *gdk_pixbuf_get_pixels(const GdkPixbuf *pixbuf);
gsize gdk_pixbuf_get_byte_length(const GdkPixbuf *pixbuf);
/* clipboard */
GtkClipboard *gtk_clipboard_get(GdkAtom selection);
GtkClipboard *gtk_clipboard_get_for_display(GdkDisplay *display, GdkAtom selection);
GtkClipboard *gtk_clipboard_get_default(GdkDisplay *display);
GdkDisplay *gtk_clipboard_get_display(GtkClipboard *clipboard);
GdkAtom gtk_clipboard_get_selection(GtkClipboard *clipboard);
gboolean gtk_clipboard_set_with_data(GtkClipboard *clipboard, const GtkTargetEntry *targets, guint n_targets, GtkClipboardGetFunc get_func, GtkClipboardClearFunc clear_func, gpointer user_data);
gboolean gtk_clipboard_set_with_owner(GtkClipboard *clipboard, const GtkTargetEntry *targets, guint n_targets, GtkClipboardGetFunc get_func, GtkClipboardClearFunc clear_func, GObject *owner);
GObject *gtk_clipboard_get_owner(GtkClipboard *clipboard);
void gtk_clipboard_clear(GtkClipboard *clipboard);
void gtk_clipboard_set_text(GtkClipboard *clipboard, const gchar *text, gint len);
void gtk_clipboard_set_image(GtkClipboard *clipboard, GdkPixbuf *pixbuf);
void gtk_clipboard_request_contents(GtkClipboard *clipboard, GdkAtom target, GtkClipboardReceivedFunc callback, gpointer user_data);
void gtk_clipboard_request_text(GtkClipboard *clipboard, GtkClipboardTextReceivedFunc callback, gpointer user_data);
void gtk_clipboard_request_rich_text(GtkClipboard *clipboard, GtkTextBuffer *buffer, GtkClipboardRichTextReceivedFunc callback, gpointer user_data);
void gtk_clipboard_request_image(GtkClipboard *clipboard, GtkClipboardImageReceivedFunc callback, gpointer user_data);
void gtk_clipboard_request_uris(GtkClipboard *clipboard, GtkClipboardURIReceivedFunc callback, gpointer user_data);
void gtk_clipboard_request_targets(GtkClipboard *clipboard, GtkClipboardTargetsReceivedFunc callback, gpointer user_data);
GtkSelectionData *gtk_clipboard_wait_for_contents(GtkClipboard *clipboard, GdkAtom target);
gchar *gtk_clipboard_wait_for_text(GtkClipboard *clipboard);
guint8 *gtk_clipboard_wait_for_rich_text(GtkClipboard *clipboard, GtkTextBuffer *buffer, GdkAtom *format, gsize *length);
GdkPixbuf *gtk_clipboard_wait_for_image(GtkClipboard *clipboard);
gchar **gtk_clipboard_wait_for_uris(GtkClipboard *clipboard);
gboolean gtk_clipboard_wait_for_targets(GtkClipboard *clipboard, GdkAtom **targets, gint *n_targets);
gboolean gtk_clipboard_wait_is_text_available(GtkClipboard *clipboard);
gboolean gtk_clipboard_wait_is_rich_text_available(GtkClipboard *clipboard, GtkTextBuffer *buffer);
gboolean gtk_clipboard_wait_is_image_available(GtkClipboard *clipboard);
gboolean gtk_clipboard_wait_is_uris_available(GtkClipboard *clipboard);
gboolean gtk_clipboard_wait_is_target_available(GtkClipboard *clipboard, GdkAtom target);
void gtk_clipboard_set_can_store(GtkClipboard *clipboard, const GtkTargetEntry *targets, gint n_targets);
void gtk_clipboard_store(GtkClipboard *clipboard);
/* target list / tables */
GtkTargetList *gtk_target_list_new(const GtkTargetEntry *targets, guint ntargets);
GtkTargetList *gtk_target_list_ref(GtkTargetList *list);
void gtk_target_list_unref(GtkTargetList *list);
void gtk_target_list_add(GtkTargetList *list, GdkAtom target, guint flags, guint info);
void gtk_target_list_add_text_targets(GtkTargetList *list, guint info);
void gtk_target_list_add_rich_text_targets(GtkTargetList *list, guint info, gboolean deserializable, GtkTextBuffer *buffer);
void gtk_target_list_add_image_targets(GtkTargetList *list, guint info, gboolean writable);
void gtk_target_list_add_uri_targets(GtkTargetList *list, guint info);
void gtk_target_list_add_table(GtkTargetList *list, const GtkTargetEntry *targets, guint ntargets);
void gtk_target_list_remove(GtkTargetList *list, GdkAtom target);
gboolean gtk_target_list_find(GtkTargetList *list, GdkAtom target, guint *info);
GtkTargetEntry *gtk_target_table_new_from_list(GtkTargetList *list, gint *n_targets);
void gtk_target_table_free(GtkTargetEntry *targets, gint n_targets);
GtkTargetEntry *gtk_target_entry_new(const gchar *target, guint flags, guint info);
GtkTargetEntry *gtk_target_entry_copy(GtkTargetEntry *data);
void gtk_target_entry_free(GtkTargetEntry *data);
gboolean gtk_targets_include_text(GdkAtom *targets, gint n_targets);
gboolean gtk_targets_include_rich_text(GdkAtom *targets, gint n_targets, GtkTextBuffer *buffer);
gboolean gtk_targets_include_image(GdkAtom *targets, gint n_targets, gboolean writable);
gboolean gtk_targets_include_uri(GdkAtom *targets, gint n_targets);
/* selection */
gboolean gtk_selection_owner_set(GtkWidget *widget, GdkAtom selection, guint32 time_);
gboolean gtk_selection_owner_set_for_display(GdkDisplay *display, GtkWidget *widget, GdkAtom selection, guint32 time_);
void gtk_selection_add_target(GtkWidget *widget, GdkAtom selection, GdkAtom target, guint info);
void gtk_selection_add_targets(GtkWidget *widget, GdkAtom selection, const GtkTargetEntry *targets, guint ntargets);
void gtk_selection_clear_targets(GtkWidget *widget, GdkAtom selection);
gboolean gtk_selection_convert(GtkWidget *widget, GdkAtom selection, GdkAtom target, guint32 time_);
void gtk_selection_remove_all(GtkWidget *widget);
GdkAtom gtk_selection_data_get_selection(const GtkSelectionData *selection_data);
GdkAtom gtk_selection_data_get_target(const GtkSelectionData *selection_data);
GdkAtom gtk_selection_data_get_data_type(const GtkSelectionData *selection_data);
gint gtk_selection_data_get_format(const GtkSelectionData *selection_data);
const guchar *gtk_selection_data_get_data(const GtkSelectionData *selection_data);
gint gtk_selection_data_get_length(const GtkSelectionData *selection_data);
const guchar *gtk_selection_data_get_data_with_length(const GtkSelectionData *selection_data, gint *length);
GdkDisplay *gtk_selection_data_get_display(const GtkSelectionData *selection_data);
void gtk_selection_data_set(GtkSelectionData *selection_data, GdkAtom type, gint format, const guchar *data, gint length);
gboolean gtk_selection_data_set_text(GtkSelectionData *selection_data, const gchar *str, gint len);
guchar *gtk_selection_data_get_text(const GtkSelectionData *selection_data);
gboolean gtk_selection_data_set_pixbuf(GtkSelectionData *selection_data, GdkPixbuf *pixbuf);
GdkPixbuf *gtk_selection_data_get_pixbuf(const GtkSelectionData *selection_data);
gboolean gtk_selection_data_set_uris(GtkSelectionData *selection_data, gchar **uris);
gchar **gtk_selection_data_get_uris(const GtkSelectionData *selection_data);
gboolean gtk_selection_data_get_targets(const GtkSelectionData *selection_data, GdkAtom **targets, gint *n_atoms);
gboolean gtk_selection_data_targets_include_text(const GtkSelectionData *selection_data);
gboolean gtk_selection_data_targets_include_rich_text(const GtkSelectionData *selection_data, GtkTextBuffer *buffer);
gboolean gtk_selection_data_targets_include_image(const GtkSelectionData *selection_data, gboolean writable);
gboolean gtk_selection_data_targets_include_uri(const GtkSelectionData *selection_data);
GtkSelectionData *gtk_selection_data_copy(const GtkSelectionData *data);
void gtk_selection_data_free(GtkSelectionData *data);


/* ---- Round 9: GtkWidget state & utility APIs ---- */
#define GTK_TYPE_WIDGET 1000
typedef struct _GtkRequisition { gint width; gint height; } GtkRequisition;
typedef enum {
    GTK_STATE_NORMAL, GTK_STATE_ACTIVE, GTK_STATE_PRELIGHT, GTK_STATE_SELECTED,
    GTK_STATE_INSENSITIVE, GTK_STATE_INCONSISTENT, GTK_STATE_FOCUSED
} GtkStateType;
typedef enum {
    GTK_STATE_FLAG_NORMAL = 0,
    GTK_STATE_FLAG_ACTIVE = 1 << 0,
    GTK_STATE_FLAG_PRELIGHT = 1 << 1,
    GTK_STATE_FLAG_SELECTED = 1 << 2,
    GTK_STATE_FLAG_INSENSITIVE = 1 << 3,
    GTK_STATE_FLAG_INCONSISTENT = 1 << 4,
    GTK_STATE_FLAG_FOCUSED = 1 << 5,
    GTK_STATE_FLAG_BACKDROP = 1 << 6,
    GTK_STATE_FLAG_DIR_LTR = 1 << 7,
    GTK_STATE_FLAG_DIR_RTL = 1 << 8,
    GTK_STATE_FLAG_LINK = 1 << 9,
    GTK_STATE_FLAG_VISITED = 1 << 10,
    GTK_STATE_FLAG_CHECKED = 1 << 11,
    GTK_STATE_FLAG_DROP_ACTIVE = 1 << 12
} GtkStateFlags;
typedef enum { GTK_TEXT_DIR_NONE, GTK_TEXT_DIR_LTR, GTK_TEXT_DIR_RTL } GtkTextDirection;
typedef enum {
    GTK_SIZE_REQUEST_HEIGHT_FOR_WIDTH = 0,
    GTK_SIZE_REQUEST_WIDTH_FOR_HEIGHT = 1,
    GTK_SIZE_REQUEST_CONSTANT_SIZE = 2
} GtkSizeRequestMode;
typedef enum {
    GTK_DIR_TAB_FORWARD, GTK_DIR_TAB_BACKWARD, GTK_DIR_UP, GTK_DIR_DOWN, GTK_DIR_LEFT, GTK_DIR_RIGHT
} GtkDirectionType;
typedef guint GdkEventMask;
#define GDK_EXPOSURE_MASK (1 << 1)
typedef guint GdkModifierType;
typedef enum {
    GDK_MODIFIER_INTENT_DEFAULT = 0, GDK_MODIFIER_INTENT_PRIMARY_ACCELERATOR,
    GDK_MODIFIER_INTENT_SECONDARY_ACCELERATOR, GDK_MODIFIER_INTENT_ALT, GDK_MODIFIER_INTENT_SUPER,
    GDK_MODIFIER_INTENT_HYPER, GDK_MODIFIER_INTENT_META, GDK_MODIFIER_INTENT_SHIFT_GROUP,
    GDK_MODIFIER_INTENT_CONTEXT_MENU, GDK_MODIFIER_INTENT_RESIZE
} GdkModifierTypeIntent;
#define GDK_POINTER_MOTION_HINT_MASK (1 << 3)
#define GDK_BUTTON_MOTION_MASK (1 << 4)
#define GDK_BUTTON1_MOTION_MASK (1 << 5)
#define GDK_BUTTON2_MOTION_MASK (1 << 6)
#define GDK_BUTTON3_MOTION_MASK (1 << 7)
#define GDK_ENTER_NOTIFY_MASK (1 << 12)
#define GDK_LEAVE_NOTIFY_MASK (1 << 13)
#define GDK_FOCUS_CHANGE_MASK (1 << 14)
#define GDK_PROPERTY_CHANGE_MASK (1 << 16)
#define GDK_VISIBILITY_NOTIFY_MASK (1 << 17)
#define GDK_SCROLL_MASK (1 << 20)
#define GDK_ALL_EVENTS_MASK 0x1fffff
typedef struct _GdkSettings GdkSettings;
typedef struct _GdkVisual GdkVisual;
typedef struct _GdkFrameClock GdkFrameClock;
typedef struct _GtkSettings GtkSettings;
typedef struct _GtkWidgetPath GtkWidgetPath;
typedef struct _PangoContext PangoContext;
typedef struct _PangoLayout PangoLayout;
typedef struct _PangoFontMap PangoFontMap;
typedef struct _cairo_region cairo_region_t;
GType gtk_widget_get_type(void);
GtkWidget *gtk_widget_new(GType type, const gchar *first_property_name, ...);
GType gtk_requisition_get_type(void);
GtkRequisition *gtk_requisition_new(void);
GtkRequisition *gtk_requisition_copy(const GtkRequisition *requisition);
void gtk_requisition_free(GtkRequisition *requisition);
GtkAlign gtk_widget_get_halign(GtkWidget *widget);
GtkAlign gtk_widget_get_valign(GtkWidget *widget);
gboolean gtk_widget_get_hexpand(GtkWidget *widget);
gboolean gtk_widget_get_vexpand(GtkWidget *widget);
gboolean gtk_widget_get_hexpand_set(GtkWidget *widget);
gboolean gtk_widget_get_vexpand_set(GtkWidget *widget);
void gtk_widget_set_hexpand_set(GtkWidget *widget, gboolean set);
void gtk_widget_set_vexpand_set(GtkWidget *widget, gboolean set);
gint gtk_widget_get_margin_start(GtkWidget *widget);
gint gtk_widget_get_margin_end(GtkWidget *widget);
gint gtk_widget_get_margin_top(GtkWidget *widget);
gint gtk_widget_get_margin_bottom(GtkWidget *widget);
gint gtk_widget_get_margin_left(GtkWidget *widget);
gint gtk_widget_get_margin_right(GtkWidget *widget);
gdouble gtk_widget_get_opacity(GtkWidget *widget);
const gchar *gtk_widget_get_name(GtkWidget *widget);
void gtk_widget_set_tooltip_markup(GtkWidget *widget, const gchar *markup);
const gchar *gtk_widget_get_tooltip_text(GtkWidget *widget);
const gchar *gtk_widget_get_tooltip_markup(GtkWidget *widget);
gboolean gtk_widget_get_has_tooltip(GtkWidget *widget);
void gtk_widget_set_has_tooltip(GtkWidget *widget, gboolean has_tooltip);
GtkWindow *gtk_widget_get_tooltip_window(GtkWidget *widget);
void gtk_widget_set_tooltip_window(GtkWidget *widget, GtkWindow *custom_window);
void gtk_widget_trigger_tooltip_query(GtkWidget *widget);
gboolean gtk_widget_get_child_visible(GtkWidget *widget);
void gtk_widget_set_child_visible(GtkWidget *widget, gboolean is_visible);
gboolean gtk_widget_get_no_show_all(GtkWidget *widget);
gboolean gtk_widget_get_can_default(GtkWidget *widget);
gboolean gtk_widget_get_receives_default(GtkWidget *widget);
void gtk_widget_set_receives_default(GtkWidget *widget, gboolean receives_default);
gboolean gtk_widget_has_default(GtkWidget *widget);
gboolean gtk_widget_get_app_paintable(GtkWidget *widget);
gboolean gtk_widget_get_focus_on_click(GtkWidget *widget);
GtkTextDirection gtk_widget_get_default_direction(void);
void gtk_widget_set_default_direction(GtkTextDirection dir);
GtkTextDirection gtk_widget_get_direction(GtkWidget *widget);
GtkStateFlags gtk_widget_get_state_flags(GtkWidget *widget);
void gtk_widget_set_state_flags(GtkWidget *widget, GtkStateFlags flags, gboolean clear);
void gtk_widget_unset_state_flags(GtkWidget *widget, GtkStateFlags flags);
GtkStateType gtk_widget_get_state(GtkWidget *widget);
void gtk_widget_set_state(GtkWidget *widget, GtkStateType state);
gint gtk_widget_get_events(GtkWidget *widget);
GdkEventMask gtk_widget_get_device_events(GtkWidget *widget, GdkDevice *device);
void gtk_widget_set_device_events(GtkWidget *widget, GdkDevice *device, GdkEventMask events);
void gtk_widget_add_device_events(GtkWidget *widget, GdkDevice *device, GdkEventMask events);
gboolean gtk_widget_get_device_enabled(GtkWidget *widget, GdkDevice *device);
void gtk_widget_set_device_enabled(GtkWidget *widget, GdkDevice *device, gboolean enabled);
gboolean gtk_widget_get_realized(GtkWidget *widget);
gboolean gtk_widget_get_mapped(GtkWidget *widget);
void gtk_widget_set_mapped(GtkWidget *widget, gboolean mapped);
gboolean gtk_widget_is_drawable(GtkWidget *widget);
gboolean gtk_widget_is_toplevel(GtkWidget *widget);
gboolean gtk_widget_is_composited(GtkWidget *widget);
gboolean gtk_widget_in_destruction(GtkWidget *widget);
gboolean gtk_widget_get_support_multidevice(GtkWidget *widget);
void gtk_widget_set_support_multidevice(GtkWidget *widget, gboolean support_multidevice);
gboolean gtk_widget_get_double_buffered(GtkWidget *widget);
gboolean gtk_widget_get_has_window(GtkWidget *widget);
gboolean gtk_widget_get_redraw_on_allocate(GtkWidget *widget);
void gtk_widget_set_redraw_on_allocate(GtkWidget *widget, gboolean redraw);
void gtk_widget_map(GtkWidget *widget);
void gtk_widget_unmap(GtkWidget *widget);
void gtk_widget_unrealize(GtkWidget *widget);
gint gtk_widget_get_scale_factor(GtkWidget *widget);
GdkDisplay *gtk_widget_get_display(GtkWidget *widget);
GdkScreen *gtk_widget_get_screen(GtkWidget *widget);
GtkSettings *gtk_widget_get_settings(GtkWidget *widget);
GdkVisual *gtk_widget_get_visual(GtkWidget *widget);
void gtk_widget_set_visual(GtkWidget *widget, GdkVisual *visual);
gboolean gtk_widget_has_screen(GtkWidget *widget);
GdkWindow *gtk_widget_get_parent_window(GtkWidget *widget);
GdkWindow *gtk_widget_get_root_window(GtkWidget *widget);
void gtk_widget_set_window(GtkWidget *widget, GdkWindow *window);
GtkClipboard *gtk_widget_get_clipboard(GtkWidget *widget, GdkAtom selection);
GdkFrameClock *gtk_widget_get_frame_clock(GtkWidget *widget);
GdkModifierType gtk_widget_get_modifier_mask(GtkWidget *widget, GdkModifierTypeIntent intent);
void gtk_widget_get_pointer(GtkWidget *widget, gint *x, gint *y);
gboolean gtk_widget_get_preferred_size(GtkWidget *widget, GtkRequisition *minimum_size, GtkRequisition *natural_size);
void gtk_widget_get_preferred_width_for_height(GtkWidget *widget, gint height, gint *minimum_width, gint *natural_width);
void gtk_widget_get_preferred_height_for_width(GtkWidget *widget, gint width, gint *minimum_height, gint *natural_height);
void gtk_widget_get_preferred_height_and_baseline_for_width(GtkWidget *widget, gint width, gint *minimum_height, gint *natural_height, gint *minimum_baseline, gint *natural_baseline);
GtkSizeRequestMode gtk_widget_get_request_mode(GtkWidget *widget);
void gtk_widget_get_child_requisition(GtkWidget *widget, GtkRequisition *requisition);
void gtk_widget_size_request(GtkWidget *widget, GtkRequisition *requisition);
gint gtk_widget_get_allocated_baseline(GtkWidget *widget);
void gtk_widget_get_allocated_size(GtkWidget *widget, GtkAllocation *allocation, gint *baseline);
void gtk_widget_set_allocation(GtkWidget *widget, const GtkAllocation *allocation);
void gtk_widget_get_clip(GtkWidget *widget, GdkRectangle *clip);
void gtk_widget_set_clip(GtkWidget *widget, const GdkRectangle *clip);
gboolean gtk_widget_intersect(GtkWidget *widget, const GdkRectangle *area, GdkRectangle *intersection);
gboolean gtk_widget_translate_coordinates(GtkWidget *src_widget, GtkWidget *dest_widget, gdouble src_x, gdouble src_y, gdouble *dest_x, gdouble *dest_y);
gboolean gtk_widget_is_ancestor(GtkWidget *widget, GtkWidget *ancestor);
void gtk_widget_queue_draw_area(GtkWidget *widget, gint x, gint y, gint width, gint height);
void gtk_widget_queue_draw_region(GtkWidget *widget, const cairo_region_t *region);
void gtk_widget_queue_allocate(GtkWidget *widget);
void gtk_widget_queue_resize_no_redraw(GtkWidget *widget);
void gtk_widget_queue_compute_expand(GtkWidget *widget);
void gtk_widget_freeze_child_notify(GtkWidget *widget);
void gtk_widget_thaw_child_notify(GtkWidget *widget);
void gtk_widget_child_notify(GtkWidget *widget, const gchar *child_property);
gboolean gtk_widget_activate(GtkWidget *widget);
gboolean gtk_widget_can_activate_accel(GtkWidget *widget, guint signal_id);
gboolean gtk_widget_child_focus(GtkWidget *widget, GtkDirectionType direction);
gboolean gtk_widget_keynav_failed(GtkWidget *widget, GtkDirectionType direction);
gboolean gtk_widget_mnemonic_activate(GtkWidget *widget, gboolean group_cycling);
void gtk_widget_error_bell(GtkWidget *widget);
gboolean gtk_widget_has_focus(GtkWidget *widget);
gboolean gtk_widget_is_focus(GtkWidget *widget);
gboolean gtk_widget_has_grab(GtkWidget *widget);
gboolean gtk_widget_has_visible_focus(GtkWidget *widget);
gboolean gtk_widget_event(GtkWidget *widget, GdkEvent *event);
gboolean gtk_widget_send_expose(GtkWidget *widget, GdkEvent *event);
gboolean gtk_widget_send_focus_change(GtkWidget *widget, GdkEvent *event);
void gtk_widget_destroyed(GtkWidget *widget, GtkWidget **widget_pointer);
PangoContext *gtk_widget_create_pango_context(GtkWidget *widget);
PangoLayout *gtk_widget_create_pango_layout(GtkWidget *widget, const gchar *text);
PangoContext *gtk_widget_get_pango_context(GtkWidget *widget);
PangoFontMap *gtk_widget_get_font_map(GtkWidget *widget);
void gtk_widget_set_font_map(GtkWidget *widget, PangoFontMap *font_map);
GtkWidgetPath *gtk_widget_get_path(GtkWidget *widget);
void gtk_widget_reset_style(GtkWidget *widget);
void gtk_widget_style_get_property(GtkWidget *widget, const gchar *property, GValue *value);
void gtk_widget_style_get_valist(GtkWidget *widget, const gchar *first_property_name, va_list var_args);
void gtk_widget_style_get(GtkWidget *widget, const gchar *first_property_name, ...);
void gtk_widget_override_cursor(GtkWidget *widget, GdkCursor *cursor, GdkCursor *secondary_cursor);
void gtk_widget_override_symbolic_color(GtkWidget *widget, const gchar *name, const GdkRGBA *color);
void gtk_widget_set_accel_path(GtkWidget *widget, const gchar *accel_path, GtkAccelGroup *accel_group);
void gtk_widget_register_window(GtkWidget *widget, GdkWindow *window);
void gtk_widget_unregister_window(GtkWidget *widget, GdkWindow *window);
void gtk_widget_input_shape_combine_region(GtkWidget *widget, const cairo_region_t *region);
void gtk_widget_shape_combine_region(GtkWidget *widget, const cairo_region_t *region);
GtkWidget *gtk_widget_render_icon_pixbuf(GtkWidget *widget, const gchar *stock_id, GtkIconSize size);
void gtk_widget_push_composite_child(void);
void gtk_widget_pop_composite_child(void);
gchar *gtk_widget_get_composite_name(GtkWidget *widget);
void gtk_widget_set_composite_name(GtkWidget *widget, const gchar *name);


/* ---- Round 10: GtkStyleContext / GtkWidgetPath / GtkBorder / GtkCssProvider ---- */
typedef struct _GtkStyleProvider GtkStyleProvider;
typedef struct _GtkCssProvider GtkCssProvider;
typedef struct _GtkCssSection GtkCssSection;
typedef struct _GtkIconSet GtkIconSet;
typedef struct _GtkIconInfo GtkIconInfo;
typedef struct _GtkIconTheme GtkIconTheme;
typedef struct _GtkIconSource GtkIconSource;
typedef struct _GtkIconFactory GtkIconFactory;
typedef struct _GdkPoint { gint x, y; } GdkPoint;
typedef struct _GtkStyle GtkStyle;
typedef struct _GFile GFile;
typedef struct _GtkBorder { gint left; gint top; gint right; gint bottom; } GtkBorder;
typedef enum {
    GTK_REGION_EVEN = 1 << 0, GTK_REGION_ODD = 1 << 1, GTK_REGION_FIRST = 1 << 2,
    GTK_REGION_LAST = 1 << 3, GTK_REGION_SORTED = 1 << 4
} GtkRegionFlags;
typedef enum {
    GTK_JUNCTION_NONE = 0,
    GTK_JUNCTION_CORNER_TOPLEFT = 1 << 0, GTK_JUNCTION_CORNER_TOPRIGHT = 1 << 1,
    GTK_JUNCTION_CORNER_BOTTOMLEFT = 1 << 2, GTK_JUNCTION_CORNER_BOTTOMRIGHT = 1 << 3,
    GTK_JUNCTION_TOP = (1 << 0) | (1 << 1), GTK_JUNCTION_BOTTOM = (1 << 2) | (1 << 3),
    GTK_JUNCTION_LEFT = (1 << 0) | (1 << 2), GTK_JUNCTION_RIGHT = (1 << 1) | (1 << 3)
} GtkJunctionSides;
typedef enum {
    GTK_STYLE_CONTEXT_PRINT_NONE = 0, GTK_STYLE_CONTEXT_PRINT_RECURSE = 1 << 0,
    GTK_STYLE_CONTEXT_PRINT_SHOW_STYLE = 1 << 1, GTK_STYLE_CONTEXT_PRINT_SHOW_CHANGE = 1 << 2
} GtkStyleContextPrintFlags;
#define G_TYPE_GTK_STYLE_CONTEXT 2301
#define G_TYPE_GTK_WIDGET_PATH 2302
#define G_TYPE_GTK_BORDER 2303
#define G_TYPE_GTK_CSS_PROVIDER 2304
#define G_TYPE_GTK_CSS_SECTION 2305
/* GtkBorder */
GType gtk_border_get_type(void);
GtkBorder *gtk_border_new(void);
GtkBorder *gtk_border_copy(const GtkBorder *border_);
void gtk_border_free(GtkBorder *border_);
/* GtkWidgetPath */
GType gtk_widget_path_get_type(void);
GtkWidgetPath *gtk_widget_path_new(void);
GtkWidgetPath *gtk_widget_path_ref(GtkWidgetPath *path);
void gtk_widget_path_unref(GtkWidgetPath *path);
GtkWidgetPath *gtk_widget_path_copy(const GtkWidgetPath *path);
gint gtk_widget_path_length(const GtkWidgetPath *path);
void gtk_widget_path_prepend_type(GtkWidgetPath *path, GType type);
gint gtk_widget_path_append_type(GtkWidgetPath *path, GType type);
gint gtk_widget_path_append_for_widget(GtkWidgetPath *path, GtkWidget *widget);
gint gtk_widget_path_append_with_siblings(GtkWidgetPath *path, GtkWidgetPath *siblings, guint sibling_index);
gboolean gtk_widget_path_has_parent(const GtkWidgetPath *path, GType type);
gboolean gtk_widget_path_is_type(const GtkWidgetPath *path, GType type);
GType gtk_widget_path_get_object_type(const GtkWidgetPath *path);
gchar *gtk_widget_path_to_string(const GtkWidgetPath *path);
gboolean gtk_widget_path_iter_has_name(const GtkWidgetPath *path, gint pos, const gchar *name);
gboolean gtk_widget_path_iter_has_qname(const GtkWidgetPath *path, gint pos, GQuark qname);
gboolean gtk_widget_path_iter_has_class(const GtkWidgetPath *path, gint pos, const gchar *name);
gboolean gtk_widget_path_iter_has_qclass(const GtkWidgetPath *path, gint pos, GQuark qname);
gboolean gtk_widget_path_iter_has_region(const GtkWidgetPath *path, gint pos, const gchar *name, GtkRegionFlags *flags);
gboolean gtk_widget_path_iter_has_qregion(const GtkWidgetPath *path, gint pos, GQuark qname, GtkRegionFlags *flags);
GType gtk_widget_path_iter_get_object_type(const GtkWidgetPath *path, gint pos);
void gtk_widget_path_iter_set_object_type(GtkWidgetPath *path, gint pos, GType type);
const gchar *gtk_widget_path_iter_get_object_name(const GtkWidgetPath *path, gint pos);
void gtk_widget_path_iter_set_object_name(GtkWidgetPath *path, gint pos, const gchar *name);
const gchar *gtk_widget_path_iter_get_name(const GtkWidgetPath *path, gint pos);
void gtk_widget_path_iter_set_name(GtkWidgetPath *path, gint pos, const gchar *name);
GtkStateFlags gtk_widget_path_iter_get_state(const GtkWidgetPath *path, gint pos);
void gtk_widget_path_iter_set_state(GtkWidgetPath *path, gint pos, GtkStateFlags state);
guint gtk_widget_path_iter_get_sibling_index(const GtkWidgetPath *path, gint pos);
const GtkWidgetPath *gtk_widget_path_iter_get_siblings(const GtkWidgetPath *path, gint pos);
void gtk_widget_path_iter_add_class(GtkWidgetPath *path, gint pos, const gchar *name);
void gtk_widget_path_iter_remove_class(GtkWidgetPath *path, gint pos, const gchar *name);
void gtk_widget_path_iter_clear_classes(GtkWidgetPath *path, gint pos);
GList *gtk_widget_path_iter_list_classes(const GtkWidgetPath *path, gint pos);
void gtk_widget_path_iter_add_region(GtkWidgetPath *path, gint pos, const gchar *name, GtkRegionFlags flags);
void gtk_widget_path_iter_remove_region(GtkWidgetPath *path, gint pos, const gchar *name);
void gtk_widget_path_iter_clear_regions(GtkWidgetPath *path, gint pos);
GList *gtk_widget_path_iter_list_regions(const GtkWidgetPath *path, gint pos);
/* GtkStyleContext */
GType gtk_style_context_get_type(void);
GtkStyleContext *gtk_style_context_new(void);
void gtk_style_context_add_provider_for_screen(GdkScreen *screen, GtkStyleProvider *provider, guint priority);
void gtk_style_context_remove_provider_for_screen(GdkScreen *screen, GtkStyleProvider *provider);
void gtk_style_context_add_provider(GtkStyleContext *context, GtkStyleProvider *provider, guint priority);
void gtk_style_context_remove_provider(GtkStyleContext *context, GtkStyleProvider *provider);
void gtk_style_context_save(GtkStyleContext *context);
void gtk_style_context_restore(GtkStyleContext *context);
GtkCssSection *gtk_style_context_get_section(GtkStyleContext *context, const gchar *property);
void gtk_style_context_get_property(GtkStyleContext *context, const gchar *property, GtkStateFlags state, GValue *value);
void gtk_style_context_get_valist(GtkStyleContext *context, GtkStateFlags state, va_list args);
void gtk_style_context_get(GtkStyleContext *context, GtkStateFlags state, ...);
GtkStateFlags gtk_style_context_get_state(GtkStyleContext *context);
void gtk_style_context_set_scale(GtkStyleContext *context, gint scale);
gint gtk_style_context_get_scale(GtkStyleContext *context);
gboolean gtk_style_context_state_is_running(GtkStyleContext *context, GtkStateType state, gdouble *progress);
void gtk_style_context_set_path(GtkStyleContext *context, GtkWidgetPath *path);
const GtkWidgetPath *gtk_style_context_get_path(GtkStyleContext *context);
void gtk_style_context_set_parent(GtkStyleContext *context, GtkStyleContext *parent);
GtkStyleContext *gtk_style_context_get_parent(GtkStyleContext *context);
GList *gtk_style_context_list_classes(GtkStyleContext *context);
gboolean gtk_style_context_has_class(GtkStyleContext *context, const gchar *class_name);
GList *gtk_style_context_list_regions(GtkStyleContext *context);
void gtk_style_context_add_region(GtkStyleContext *context, const gchar *region_name, GtkRegionFlags flags);
void gtk_style_context_remove_region(GtkStyleContext *context, const gchar *region_name);
gboolean gtk_style_context_has_region(GtkStyleContext *context, const gchar *region_name, GtkRegionFlags *flags_return);
void gtk_style_context_get_style_property(GtkStyleContext *context, const gchar *property_name, GValue *value);
void gtk_style_context_get_style_valist(GtkStyleContext *context, va_list args);
void gtk_style_context_get_style(GtkStyleContext *context, ...);
GtkIconSet *gtk_style_context_lookup_icon_set(GtkStyleContext *context, const gchar *stock_id);
void gtk_style_context_set_screen(GtkStyleContext *context, GdkScreen *screen);
GdkScreen *gtk_style_context_get_screen(GtkStyleContext *context);
void gtk_style_context_set_frame_clock(GtkStyleContext *context, GdkFrameClock *frame_clock);
GdkFrameClock *gtk_style_context_get_frame_clock(GtkStyleContext *context);
void gtk_style_context_set_direction(GtkStyleContext *context, GtkTextDirection direction);
GtkTextDirection gtk_style_context_get_direction(GtkStyleContext *context);
void gtk_style_context_set_junction_sides(GtkStyleContext *context, GtkJunctionSides sides);
GtkJunctionSides gtk_style_context_get_junction_sides(GtkStyleContext *context);
gboolean gtk_style_context_lookup_color(GtkStyleContext *context, const gchar *color_name, GdkRGBA *color);
void gtk_style_context_notify_state_change(GtkStyleContext *context, GdkWindow *window, gpointer region_id, GtkStateType state, gboolean state_value);
void gtk_style_context_cancel_animations(GtkStyleContext *context, gpointer region_id);
void gtk_style_context_scroll_animations(GtkStyleContext *context, GdkWindow *window, gint dx, gint dy);
void gtk_style_context_push_animatable_region(GtkStyleContext *context, gpointer region_id);
void gtk_style_context_pop_animatable_region(GtkStyleContext *context);
void gtk_style_context_get_color(GtkStyleContext *context, GtkStateFlags state, GdkRGBA *color);
void gtk_style_context_get_background_color(GtkStyleContext *context, GtkStateFlags state, GdkRGBA *color);
void gtk_style_context_get_border_color(GtkStyleContext *context, GtkStateFlags state, GdkRGBA *color);
PangoFontDescription *gtk_style_context_get_font(GtkStyleContext *context, GtkStateFlags state);
void gtk_style_context_get_border(GtkStyleContext *context, GtkStateFlags state, GtkBorder *border_);
void gtk_style_context_get_padding(GtkStyleContext *context, GtkStateFlags state, GtkBorder *padding);
void gtk_style_context_get_margin(GtkStyleContext *context, GtkStateFlags state, GtkBorder *margin);
void gtk_style_context_invalidate(GtkStyleContext *context);
void gtk_style_context_reset_widgets(GdkScreen *screen);
void gtk_style_context_set_background(GtkStyleContext *context, GdkWindow *window);
char *gtk_style_context_to_string(GtkStyleContext *context, GtkStyleContextPrintFlags flags);
/* GtkCssProvider */
GQuark gtk_css_provider_error_quark(void);
GType gtk_css_provider_get_type(void);
GtkCssProvider *gtk_css_provider_new(void);
char *gtk_css_provider_to_string(GtkCssProvider *provider);
gboolean gtk_css_provider_load_from_data(GtkCssProvider *css_provider, const gchar *data, gssize length, GError **error);
gboolean gtk_css_provider_load_from_file(GtkCssProvider *css_provider, GFile *file, GError **error);
gboolean gtk_css_provider_load_from_path(GtkCssProvider *css_provider, const gchar *path, GError **error);
void gtk_css_provider_load_from_resource(GtkCssProvider *css_provider, const gchar *resource_path);
GtkCssProvider *gtk_css_provider_get_default(void);
GtkCssProvider *gtk_css_provider_get_named(const gchar *name, const gchar *variant);


/* ---- Round 11: GtkLabel / GtkEntry / GtkComboBox / GtkWindow extra APIs ---- */
typedef struct _GtkEntryBuffer GtkEntryBuffer;
typedef struct _GtkWindowGroup GtkWindowGroup;
/* GtkLabel */
GType gtk_label_get_type(void);
GtkWidget *gtk_label_new_with_mnemonic(const gchar *str);
const gchar *gtk_label_get_label(GtkLabel *label);
void gtk_label_set_label(GtkLabel *label, const gchar *str);
void gtk_label_set_markup_with_mnemonic(GtkLabel *label, const gchar *str);
void gtk_label_set_text_with_mnemonic(GtkLabel *label, const gchar *str);
void gtk_label_set_pattern(GtkLabel *label, const gchar *pattern);
gfloat gtk_label_get_angle(GtkLabel *label);
void gtk_label_set_angle(GtkLabel *label, gfloat angle);
gboolean gtk_label_get_use_markup(GtkLabel *label);
void gtk_label_set_use_markup(GtkLabel *label, gboolean setting);
gboolean gtk_label_get_use_underline(GtkLabel *label);
void gtk_label_set_use_underline(GtkLabel *label, gboolean setting);
gint gtk_label_get_ellipsize(GtkLabel *label);
gint gtk_label_get_justify(GtkLabel *label);
gboolean gtk_label_get_line_wrap(GtkLabel *label);
GtkWrapMode gtk_label_get_line_wrap_mode(GtkLabel *label);
void gtk_label_set_line_wrap_mode(GtkLabel *label, GtkWrapMode wrap_mode);
gint gtk_label_get_lines(GtkLabel *label);
void gtk_label_set_lines(GtkLabel *label, gint lines);
gint gtk_label_get_max_width_chars(GtkLabel *label);
gint gtk_label_get_width_chars(GtkLabel *label);
gfloat gtk_label_get_xalign(GtkLabel *label);
gfloat gtk_label_get_yalign(GtkLabel *label);
guint gtk_label_get_mnemonic_keyval(GtkLabel *label);
GtkWidget *gtk_label_get_mnemonic_widget(GtkLabel *label);
gboolean gtk_label_get_selectable(GtkLabel *label);
void gtk_label_select_region(GtkLabel *label, gint start_offset, gint end_offset);
gboolean gtk_label_get_selection_bounds(GtkLabel *label, gint *start, gint *end);
gboolean gtk_label_get_single_line_mode(GtkLabel *label);
void gtk_label_set_single_line_mode(GtkLabel *label, gboolean single_line_mode);
gboolean gtk_label_get_track_visited_links(GtkLabel *label);
void gtk_label_set_track_visited_links(GtkLabel *label, gboolean track_links);
gpointer gtk_label_get_attributes(GtkLabel *label);
void gtk_label_set_attributes(GtkLabel *label, gpointer attrs);
gpointer gtk_label_get_layout(GtkLabel *label);
void gtk_label_get_layout_offsets(GtkLabel *label, gint *x, gint *y);
const gchar *gtk_label_get_current_uri(GtkLabel *label);
/* GtkEntry */
GType gtk_entry_get_type(void);
GtkWidget *gtk_entry_new_with_buffer(GtkEntryBuffer *buffer);
GtkEntryBuffer *gtk_entry_get_buffer(GtkEntry *entry);
void gtk_entry_set_buffer(GtkEntry *entry, GtkEntryBuffer *buffer);
gint gtk_entry_get_text_length(GtkEntry *entry);
gfloat gtk_entry_get_alignment(GtkEntry *entry);
void gtk_entry_set_alignment(GtkEntry *entry, gfloat xalign);
gboolean gtk_entry_get_activates_default(GtkEntry *entry);
void gtk_entry_set_has_frame(GtkEntry *entry, gboolean setting);
gboolean gtk_entry_get_has_frame(GtkEntry *entry);
gint gtk_entry_get_max_width_chars(GtkEntry *entry);
gboolean gtk_entry_get_visibility(GtkEntry *entry);
gunichar gtk_entry_get_invisible_char(GtkEntry *entry);
void gtk_entry_unset_invisible_char(GtkEntry *entry);
void gtk_entry_set_overwrite_mode(GtkEntry *entry, gboolean overwrite);
gboolean gtk_entry_get_overwrite_mode(GtkEntry *entry);
void gtk_entry_set_progress_fraction(GtkEntry *entry, gdouble fraction);
gdouble gtk_entry_get_progress_fraction(GtkEntry *entry);
void gtk_entry_set_progress_pulse_step(GtkEntry *entry, gdouble fraction);
gdouble gtk_entry_get_progress_pulse_step(GtkEntry *entry);
void gtk_entry_progress_pulse(GtkEntry *entry);
const gchar *gtk_entry_get_placeholder_text(GtkEntry *entry);
const gchar *gtk_entry_get_icon_stock(GtkEntry *entry, GtkEntryIconPosition icon_pos);
gpointer gtk_entry_get_icon_gicon(GtkEntry *entry, GtkEntryIconPosition icon_pos);
gpointer gtk_entry_get_icon_pixbuf(GtkEntry *entry, GtkEntryIconPosition icon_pos);
const gchar *gtk_entry_get_icon_tooltip_text(GtkEntry *entry, GtkEntryIconPosition icon_pos);
const gchar *gtk_entry_get_icon_tooltip_markup(GtkEntry *entry, GtkEntryIconPosition icon_pos);
gboolean gtk_entry_get_icon_sensitive(GtkEntry *entry, GtkEntryIconPosition icon_pos);
void gtk_entry_set_icon_sensitive(GtkEntry *entry, GtkEntryIconPosition icon_pos, gboolean sensitive);
void gtk_entry_set_icon_from_gicon(GtkEntry *entry, GtkEntryIconPosition icon_pos, gpointer icon);
void gtk_entry_set_icon_from_stock(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *stock_id);
void gtk_entry_set_icon_drag_source(GtkEntry *entry, GtkEntryIconPosition icon_pos, gpointer target_list, gint actions);
gint gtk_entry_get_current_icon_drag_source(GtkEntry *entry);
gint gtk_entry_get_icon_at_pos(GtkEntry *entry, gint x, gint y);
void gtk_entry_get_icon_area(GtkEntry *entry, GtkEntryIconPosition icon_pos, GdkRectangle *icon_area);
void gtk_entry_get_text_area(GtkEntry *entry, GdkRectangle *text_area);
void gtk_entry_set_inner_border(GtkEntry *entry, gpointer border_);
gpointer gtk_entry_get_inner_border(GtkEntry *entry);
void gtk_entry_set_tabs(GtkEntry *entry, gpointer tabs);
gpointer gtk_entry_get_tabs(GtkEntry *entry);
gpointer gtk_entry_get_layout(GtkEntry *entry);
void gtk_entry_get_layout_offsets(GtkEntry *entry, gint *x, gint *y);
gint gtk_entry_layout_index_to_text_index(GtkEntry *entry, gint layout_index);
gint gtk_entry_text_index_to_layout_index(GtkEntry *entry, gint text_index);
gint gtk_entry_get_width_chars(GtkEntry *entry);
void gtk_entry_set_cursor_hadjustment(GtkEntry *entry, gpointer adjustment);
gpointer gtk_entry_get_cursor_hadjustment(GtkEntry *entry);
void gtk_entry_set_input_hints(GtkEntry *entry, gint hints);
gint gtk_entry_get_input_hints(GtkEntry *entry);
void gtk_entry_set_input_purpose(GtkEntry *entry, gint purpose);
gint gtk_entry_get_input_purpose(GtkEntry *entry);
void gtk_entry_set_attributes(GtkEntry *entry, gpointer attrs);
gpointer gtk_entry_get_attributes(GtkEntry *entry);
gboolean gtk_entry_grab_focus_without_selecting(GtkEntry *entry);
gboolean gtk_entry_im_context_filter_keypress(GtkEntry *entry, gpointer event);
void gtk_entry_reset_im_context(GtkEntry *entry);
/* GtkComboBox */
GType gtk_combo_box_get_type(void);
GtkWidget *gtk_combo_box_new(void);
GtkWidget *gtk_combo_box_new_with_entry(void);
GtkWidget *gtk_combo_box_new_with_area(gpointer area);
GtkWidget *gtk_combo_box_new_with_area_and_entry(gpointer area);
GtkWidget *gtk_combo_box_new_with_model(GtkTreeModel *model);
GtkWidget *gtk_combo_box_new_with_model_and_entry(GtkTreeModel *model);
gboolean gtk_combo_box_get_has_entry(GtkComboBox *combo_box);
gboolean gtk_combo_box_get_active_iter(GtkComboBox *combo_box, GtkTreeIter *iter);
void gtk_combo_box_set_active_iter(GtkComboBox *combo_box, GtkTreeIter *iter);
GtkTreeModel *gtk_combo_box_get_model(GtkComboBox *combo_box);
void gtk_combo_box_set_model(GtkComboBox *combo_box, GtkTreeModel *model);
gint gtk_combo_box_get_wrap_width(GtkComboBox *combo_box);
void gtk_combo_box_set_wrap_width(GtkComboBox *combo_box, gint width);
gint gtk_combo_box_get_row_span_column(GtkComboBox *combo_box);
void gtk_combo_box_set_row_span_column(GtkComboBox *combo_box, gint row_span);
gint gtk_combo_box_get_column_span_column(GtkComboBox *combo_box);
void gtk_combo_box_set_column_span_column(GtkComboBox *combo_box, gint column_span);
gboolean gtk_combo_box_get_add_tearoffs(GtkComboBox *combo_box);
void gtk_combo_box_set_add_tearoffs(GtkComboBox *combo_box, gboolean add_tearoffs);
gboolean gtk_combo_box_get_focus_on_click(GtkComboBox *combo_box);
void gtk_combo_box_set_focus_on_click(GtkComboBox *combo_box, gboolean focus_on_click);
gint gtk_combo_box_get_button_sensitivity(GtkComboBox *combo_box);
void gtk_combo_box_set_button_sensitivity(GtkComboBox *combo_box, gint sensitivity);
gboolean gtk_combo_box_get_popup_fixed_width(GtkComboBox *combo_box);
void gtk_combo_box_set_popup_fixed_width(GtkComboBox *combo_box, gboolean fixed_width);
gint gtk_combo_box_get_id_column(GtkComboBox *combo_box);
void gtk_combo_box_set_id_column(GtkComboBox *combo_box, gint id_column);
gint gtk_combo_box_get_entry_text_column(GtkComboBox *combo_box);
const gchar *gtk_combo_box_get_title(GtkComboBox *combo_box);
void gtk_combo_box_set_title(GtkComboBox *combo_box, const gchar *title);
gpointer gtk_combo_box_get_row_separator_func(GtkComboBox *combo_box);
void gtk_combo_box_set_row_separator_func(GtkComboBox *combo_box, gpointer func, gpointer data, gpointer destroy);
gpointer gtk_combo_box_get_popup_accessible(GtkComboBox *combo_box);
void gtk_combo_box_popup(GtkComboBox *combo_box);
void gtk_combo_box_popup_for_device(GtkComboBox *combo_box, gpointer device);
void gtk_combo_box_popdown(GtkComboBox *combo_box);
/* GtkWindow */
GType gtk_window_get_type(void);
gboolean gtk_window_activate_default(GtkWindow *window);
gboolean gtk_window_activate_focus(GtkWindow *window);
gboolean gtk_window_activate_key(GtkWindow *window, gpointer event);
void gtk_window_add_mnemonic(GtkWindow *window, guint keyval, GtkWidget *target);
void gtk_window_remove_mnemonic(GtkWindow *window, guint keyval, GtkWidget *target);
gboolean gtk_window_mnemonic_activate(GtkWindow *window, guint keyval, gpointer modifier);
void gtk_window_begin_move_drag(GtkWindow *window, gint button, gint root_x, gint root_y, guint32 timestamp);
void gtk_window_begin_resize_drag(GtkWindow *window, gint edge, gint button, gint root_x, gint root_y, guint32 timestamp);
void gtk_window_deiconify(GtkWindow *window);
void gtk_window_iconify(GtkWindow *window);
void gtk_window_fullscreen(GtkWindow *window);
void gtk_window_fullscreen_on_monitor(GtkWindow *window, gpointer screen, gint monitor);
void gtk_window_unfullscreen(GtkWindow *window);
void gtk_window_maximize(GtkWindow *window);
void gtk_window_unmaximize(GtkWindow *window);
void gtk_window_stick(GtkWindow *window);
void gtk_window_unstick(GtkWindow *window);
gboolean gtk_window_is_active(GtkWindow *window);
gboolean gtk_window_is_maximized(GtkWindow *window);
gboolean gtk_window_has_toplevel_focus(GtkWindow *window);
gboolean gtk_window_get_accept_focus(GtkWindow *window);
gboolean gtk_window_get_deletable(GtkWindow *window);
void gtk_window_set_deletable(GtkWindow *window, gboolean setting);
gboolean gtk_window_get_destroy_with_parent(GtkWindow *window);
void gtk_window_set_destroy_with_parent(GtkWindow *window, gboolean setting);
gboolean gtk_window_get_focus_on_map(GtkWindow *window);
gboolean gtk_window_get_focus_visible(GtkWindow *window);
void gtk_window_set_focus_visible(GtkWindow *window, gboolean setting);
GtkWidget *gtk_window_get_default_widget(GtkWindow *window);
void gtk_window_set_default(GtkWindow *window, GtkWidget *default_widget);
gboolean gtk_window_set_focus(GtkWindow *window, GtkWidget *focus);
GtkWidget *gtk_window_get_focus(GtkWindow *window);
gint gtk_window_get_gravity(GtkWindow *window);
gint gtk_window_get_type_hint(GtkWindow *window);
void gtk_window_set_type_hint(GtkWindow *window, gint hint);
gboolean gtk_window_get_skip_pager_hint(GtkWindow *window);
gboolean gtk_window_get_skip_taskbar_hint(GtkWindow *window);
void gtk_window_set_skip_taskbar_hint(GtkWindow *window, gboolean setting);
gboolean gtk_window_get_urgency_hint(GtkWindow *window);
gboolean gtk_window_get_mnemonics_visible(GtkWindow *window);
void gtk_window_set_mnemonics_visible(GtkWindow *window, gboolean setting);
gint gtk_window_get_mnemonic_modifier(GtkWindow *window);
void gtk_window_set_mnemonic_modifier(GtkWindow *window, gint modifier);
gboolean gtk_window_get_has_resize_grip(GtkWindow *window);
void gtk_window_set_has_resize_grip(GtkWindow *window, gboolean setting);
gboolean gtk_window_get_hide_titlebar_when_maximized(GtkWindow *window);
void gtk_window_set_hide_titlebar_when_maximized(GtkWindow *window, gboolean setting);
gboolean gtk_window_resize_grip_is_visible(GtkWindow *window);
void gtk_window_get_resize_grip_area(GtkWindow *window, GdkRectangle *rect);
void gtk_window_set_keep_below(GtkWindow *window, gboolean setting);
void gtk_window_set_keep_above(GtkWindow *window, gboolean setting);
void gtk_window_set_opacity(GtkWindow *window, gdouble opacity);
gdouble gtk_window_get_opacity(GtkWindow *window);
void gtk_window_get_position(GtkWindow *window, gint *root_x, gint *root_y);
void gtk_window_get_size(GtkWindow *window, gint *width, gint *height);
void gtk_window_set_default_geometry(GtkWindow *window, gint width, gint height);
void gtk_window_resize_to_geometry(GtkWindow *window, gint width, gint height);
gboolean gtk_window_parse_geometry(GtkWindow *window, const gchar *geometry);
void gtk_window_set_geometry_hints(GtkWindow *window, GtkWidget *geometry_widget, gpointer geometry, gint geom_mask);
void gtk_window_set_wmclass(GtkWindow *window, const gchar *wmclass_name, const gchar *wmclass_class);
void gtk_window_set_startup_id(GtkWindow *window, const gchar *startup_id);
void gtk_window_present_with_time(GtkWindow *window, guint32 timestamp);
void gtk_window_set_attached_to(GtkWindow *window, GtkWidget *attach_widget);
GtkWidget *gtk_window_get_attached_to(GtkWindow *window);
GtkApplication *gtk_window_get_application(GtkWindow *window);
GtkWidget *gtk_window_get_default_icon_list(void);
void gtk_window_set_default_icon_list(GList *list);
void gtk_window_set_default_icon(gpointer icon);
gboolean gtk_window_set_default_icon_from_file(const gchar *filename, GError **err);
const gchar *gtk_window_get_default_icon_name(void);
gpointer gtk_window_get_icon(GtkWindow *window);
void gtk_window_set_icon(GtkWindow *window, gpointer icon);
GList *gtk_window_get_icon_list(GtkWindow *window);
void gtk_window_set_icon_list(GtkWindow *window, GList *list);
const gchar *gtk_window_get_icon_name(GtkWindow *window);
void gtk_window_set_has_user_ref_count(GtkWindow *window, gboolean setting);
void gtk_window_reshow_with_initial_size(GtkWindow *window);
void gtk_window_remove_accel_group(GtkWindow *window, GtkAccelGroup *accel_group);
gboolean gtk_window_propagate_key_event(GtkWindow *window, gpointer event);
GtkWidget *gtk_window_get_group(GtkWindow *window);
gboolean gtk_window_has_group(GtkWindow *window);
GList *gtk_window_list_toplevels(void);
GType gtk_window_get_type(void);
void gtk_window_set_interactive_debugging(gboolean enable);


/* ---- Round 12: GtkTextIter / GtkTextBuffer extras ---- */
typedef struct _GtkTextTag GtkTextTag;
typedef struct _GtkTextChildAnchor GtkTextChildAnchor;
typedef struct _GtkTextAttributes GtkTextAttributes;
typedef struct _PangoLanguage PangoLanguage;
typedef gboolean (*GtkTextCharPredicate)(gunichar ch, gpointer user_data);
typedef enum {
    GTK_TEXT_SEARCH_VISIBLE_ONLY = 1 << 0,
    GTK_TEXT_SEARCH_TEXT_ONLY = 1 << 1,
    GTK_TEXT_SEARCH_CASE_INSENSITIVE = 1 << 2
} GtkTextSearchFlags;
GType gtk_text_iter_get_type(void);
GtkTextIter *gtk_text_iter_copy(const GtkTextIter *iter);
void gtk_text_iter_free(GtkTextIter *iter);
void gtk_text_iter_assign(GtkTextIter *iter, const GtkTextIter *other);
GtkTextBuffer *gtk_text_iter_get_buffer(const GtkTextIter *iter);
gboolean gtk_text_iter_is_start(const GtkTextIter *iter);
gboolean gtk_text_iter_is_end(const GtkTextIter *iter);
gboolean gtk_text_iter_in_range(const GtkTextIter *iter, const GtkTextIter *start, const GtkTextIter *end);
void gtk_text_iter_order(GtkTextIter *first, GtkTextIter *second);
gboolean gtk_text_iter_forward_chars(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_chars(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_forward_lines(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_lines(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_forward_visible_lines(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_visible_lines(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_forward_visible_line(GtkTextIter *iter);
gboolean gtk_text_iter_backward_visible_line(GtkTextIter *iter);
gboolean gtk_text_iter_forward_to_line_end(GtkTextIter *iter);
gboolean gtk_text_iter_starts_line(const GtkTextIter *iter);
gboolean gtk_text_iter_ends_line(const GtkTextIter *iter);
void gtk_text_iter_set_line_index(GtkTextIter *iter, gint byte_on_line);
gint gtk_text_iter_get_bytes_in_line(const GtkTextIter *iter);
gint gtk_text_iter_get_chars_in_line(const GtkTextIter *iter);
gint gtk_text_iter_get_visible_line_index(const GtkTextIter *iter);
gint gtk_text_iter_get_visible_line_offset(const GtkTextIter *iter);
void gtk_text_iter_set_visible_line_index(GtkTextIter *iter, gint byte_on_line);
void gtk_text_iter_set_visible_line_offset(GtkTextIter *iter, gint char_on_line);
gboolean gtk_text_iter_is_cursor_position(const GtkTextIter *iter);
gboolean gtk_text_iter_forward_cursor_position(GtkTextIter *iter);
gboolean gtk_text_iter_backward_cursor_position(GtkTextIter *iter);
gboolean gtk_text_iter_forward_cursor_positions(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_cursor_positions(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_forward_visible_cursor_position(GtkTextIter *iter);
gboolean gtk_text_iter_backward_visible_cursor_position(GtkTextIter *iter);
gboolean gtk_text_iter_forward_visible_cursor_positions(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_visible_cursor_positions(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_starts_word(const GtkTextIter *iter);
gboolean gtk_text_iter_ends_word(const GtkTextIter *iter);
gboolean gtk_text_iter_inside_word(const GtkTextIter *iter);
gboolean gtk_text_iter_forward_word_end(GtkTextIter *iter);
gboolean gtk_text_iter_backward_word_start(GtkTextIter *iter);
gboolean gtk_text_iter_forward_word_ends(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_word_starts(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_forward_visible_word_end(GtkTextIter *iter);
gboolean gtk_text_iter_backward_visible_word_start(GtkTextIter *iter);
gboolean gtk_text_iter_forward_visible_word_ends(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_visible_word_starts(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_starts_sentence(const GtkTextIter *iter);
gboolean gtk_text_iter_ends_sentence(const GtkTextIter *iter);
gboolean gtk_text_iter_inside_sentence(const GtkTextIter *iter);
gboolean gtk_text_iter_forward_sentence_end(GtkTextIter *iter);
gboolean gtk_text_iter_backward_sentence_start(GtkTextIter *iter);
gboolean gtk_text_iter_forward_sentence_ends(GtkTextIter *iter, gint count);
gboolean gtk_text_iter_backward_sentence_starts(GtkTextIter *iter, gint count);
gchar *gtk_text_iter_get_text(const GtkTextIter *start, const GtkTextIter *end);
gchar *gtk_text_iter_get_slice(const GtkTextIter *start, const GtkTextIter *end);
gchar *gtk_text_iter_get_visible_text(const GtkTextIter *start, const GtkTextIter *end);
gchar *gtk_text_iter_get_visible_slice(const GtkTextIter *start, const GtkTextIter *end);
gboolean gtk_text_iter_forward_search(const GtkTextIter *iter, const gchar *str, GtkTextSearchFlags flags, GtkTextIter *match_start, GtkTextIter *match_end, const GtkTextIter *limit);
gboolean gtk_text_iter_backward_search(const GtkTextIter *iter, const gchar *str, GtkTextSearchFlags flags, GtkTextIter *match_start, GtkTextIter *match_end, const GtkTextIter *limit);
gboolean gtk_text_iter_forward_find_char(GtkTextIter *iter, GtkTextCharPredicate pred, gpointer user_data, const GtkTextIter *limit);
gboolean gtk_text_iter_backward_find_char(GtkTextIter *iter, GtkTextCharPredicate pred, gpointer user_data, const GtkTextIter *limit);
gboolean gtk_text_iter_editable(const GtkTextIter *iter, gboolean default_setting);
gboolean gtk_text_iter_can_insert(const GtkTextIter *iter, gboolean default_editability);
GList *gtk_text_iter_get_marks(const GtkTextIter *iter);
GList *gtk_text_iter_get_tags(const GtkTextIter *iter);
GList *gtk_text_iter_get_toggled_tags(const GtkTextIter *iter, gboolean toggled_on);
gboolean gtk_text_iter_has_tag(const GtkTextIter *iter, gpointer tag);
gboolean gtk_text_iter_toggles_tag(const GtkTextIter *iter, gpointer tag);
gboolean gtk_text_iter_begins_tag(const GtkTextIter *iter, gpointer tag);
gboolean gtk_text_iter_ends_tag(const GtkTextIter *iter, gpointer tag);
gboolean gtk_text_iter_forward_to_tag_toggle(GtkTextIter *iter, gpointer tag);
gboolean gtk_text_iter_backward_to_tag_toggle(GtkTextIter *iter, gpointer tag);
GtkTextAttributes *gtk_text_iter_get_attributes(const GtkTextIter *iter);
PangoLanguage *gtk_text_iter_get_language(const GtkTextIter *iter);
GdkPixbuf *gtk_text_iter_get_pixbuf(const GtkTextIter *iter);
GtkTextChildAnchor *gtk_text_iter_get_child_anchor(const GtkTextIter *iter);
/* GtkTextBuffer */
GType gtk_text_buffer_get_type(void);
gboolean gtk_text_buffer_get_modified(GtkTextBuffer *buffer);
void gtk_text_buffer_set_modified(GtkTextBuffer *buffer, gboolean setting);
gboolean gtk_text_buffer_get_has_selection(GtkTextBuffer *buffer);
void gtk_text_buffer_select_range(GtkTextBuffer *buffer, const GtkTextIter *ins, const GtkTextIter *bound);
GtkTextMark *gtk_text_buffer_add_mark(GtkTextBuffer *buffer, const gchar *mark_name, const GtkTextIter *where);
void gtk_text_buffer_delete_mark(GtkTextBuffer *buffer, GtkTextMark *mark);
void gtk_text_buffer_delete_mark_by_name(GtkTextBuffer *buffer, const gchar *name);
void gtk_text_buffer_move_mark_by_name(GtkTextBuffer *buffer, const gchar *name, const GtkTextIter *where);
GtkTextTag *gtk_text_buffer_create_tag(GtkTextBuffer *buffer, const gchar *tag_name, const gchar *first_property_name, ...);
GtkTextTagTable *gtk_text_buffer_get_tag_table(GtkTextBuffer *buffer);
gchar *gtk_text_buffer_get_slice(GtkTextBuffer *buffer, const GtkTextIter *start, const GtkTextIter *end, gboolean include_hidden_chars);
void gtk_text_buffer_add_selection_clipboard(GtkTextBuffer *buffer, GtkClipboard *clipboard);
void gtk_text_buffer_remove_selection_clipboard(GtkTextBuffer *buffer, GtkClipboard *clipboard);
void gtk_text_buffer_copy_clipboard(GtkTextBuffer *buffer, GtkClipboard *clipboard);
void gtk_text_buffer_cut_clipboard(GtkTextBuffer *buffer, GtkClipboard *clipboard, gboolean default_editable);
void gtk_text_buffer_paste_clipboard(GtkTextBuffer *buffer, GtkClipboard *clipboard, GtkTextIter *override_location, gboolean default_editable);
void gtk_text_buffer_begin_user_action(GtkTextBuffer *buffer);
void gtk_text_buffer_end_user_action(GtkTextBuffer *buffer);
GtkTargetList *gtk_text_buffer_get_copy_target_list(GtkTextBuffer *buffer);
GtkTargetList *gtk_text_buffer_get_paste_target_list(GtkTextBuffer *buffer);
void gtk_text_buffer_insert_with_tags(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *text, gint len, gpointer first_tag, ...);
void gtk_text_buffer_insert_with_tags_by_name(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *text, gint len, const gchar *first_tag_name, ...);
void gtk_text_buffer_insert_range(GtkTextBuffer *buffer, GtkTextIter *iter, const GtkTextIter *start, const GtkTextIter *end);
gboolean gtk_text_buffer_insert_range_interactive(GtkTextBuffer *buffer, GtkTextIter *iter, const GtkTextIter *start, const GtkTextIter *end, gboolean default_editable);
void gtk_text_buffer_insert_pixbuf(GtkTextBuffer *buffer, GtkTextIter *iter, gpointer pixbuf);
void gtk_text_buffer_insert_child_anchor(GtkTextBuffer *buffer, GtkTextIter *iter, GtkTextChildAnchor *anchor);
void gtk_text_buffer_insert_interactive(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *text, gint len, gboolean default_editable);
void gtk_text_buffer_insert_interactive_at_cursor(GtkTextBuffer *buffer, const gchar *text, gint len, gboolean default_editable);
gboolean gtk_text_buffer_delete_interactive(GtkTextBuffer *buffer, GtkTextIter *start_iter, GtkTextIter *end_iter, gboolean default_editable);
GtkTextChildAnchor *gtk_text_buffer_create_child_anchor(GtkTextBuffer *buffer, GtkTextIter *iter);
void gtk_text_buffer_get_iter_at_child_anchor(GtkTextBuffer *buffer, GtkTextIter *iter, GtkTextChildAnchor *anchor);
void gtk_text_buffer_apply_tag(GtkTextBuffer *buffer, gpointer tag, const GtkTextIter *start, const GtkTextIter *end);
void gtk_text_buffer_remove_tag(GtkTextBuffer *buffer, gpointer tag, const GtkTextIter *start, const GtkTextIter *end);
void gtk_text_buffer_apply_tag_by_name(GtkTextBuffer *buffer, const gchar *name, const GtkTextIter *start, const GtkTextIter *end);
void gtk_text_buffer_remove_tag_by_name(GtkTextBuffer *buffer, const gchar *name, const GtkTextIter *start, const GtkTextIter *end);
void gtk_text_buffer_remove_all_tags(GtkTextBuffer *buffer, const GtkTextIter *start, const GtkTextIter *end);


/* ---- Round 13: GtkTextView extras ---- */
typedef enum {
    GTK_TEXT_WINDOW_WIDGET, GTK_TEXT_WINDOW_TEXT, GTK_TEXT_WINDOW_LEFT,
    GTK_TEXT_WINDOW_RIGHT, GTK_TEXT_WINDOW_TOP, GTK_TEXT_WINDOW_BOTTOM
} GtkTextWindowType;
GType gtk_text_view_get_type(void);
gpointer gtk_text_view_get_hadjustment(GtkTextView *text_view);
gpointer gtk_text_view_get_vadjustment(GtkTextView *text_view);
void gtk_text_view_set_border_window_size(GtkTextView *text_view, GtkTextWindowType type, gint size);
gint gtk_text_view_get_border_window_size(GtkTextView *text_view, GtkTextWindowType type);
void gtk_text_view_set_justification(GtkTextView *text_view, GtkJustification justification);
GtkJustification gtk_text_view_get_justification(GtkTextView *text_view);
void gtk_text_view_set_overwrite(GtkTextView *text_view, gboolean overwrite);
gboolean gtk_text_view_get_overwrite(GtkTextView *text_view);
gint gtk_text_view_get_pixels_above_lines(GtkTextView *text_view);
gint gtk_text_view_get_pixels_below_lines(GtkTextView *text_view);
gint gtk_text_view_get_pixels_inside_wrap(GtkTextView *text_view);
void gtk_text_view_set_pixels_inside_wrap(GtkTextView *text_view, gint pixels_inside_wrap);
gpointer gtk_text_view_get_tabs(GtkTextView *text_view);
void gtk_text_view_set_tabs(GtkTextView *text_view, gpointer tabs);
void gtk_text_view_set_input_hints(GtkTextView *text_view, gint hints);
gint gtk_text_view_get_input_hints(GtkTextView *text_view);
void gtk_text_view_set_input_purpose(GtkTextView *text_view, gint purpose);
gint gtk_text_view_get_input_purpose(GtkTextView *text_view);
void gtk_text_view_get_cursor_locations(GtkTextView *text_view, const GtkTextIter *iter, GdkRectangle *strong, GdkRectangle *weak);
void gtk_text_view_get_visible_rect(GtkTextView *text_view, GdkRectangle *visible_rect);
void gtk_text_view_get_iter_at_location(GtkTextView *text_view, GtkTextIter *iter, gint x, gint y);
void gtk_text_view_get_iter_at_position(GtkTextView *text_view, GtkTextIter *iter, gint *trailing, gint x, gint y);
void gtk_text_view_buffer_to_window_coords(GtkTextView *text_view, GtkTextWindowType win, gint buffer_x, gint buffer_y, gint *window_x, gint *window_y);
void gtk_text_view_window_to_buffer_coords(GtkTextView *text_view, GtkTextWindowType win, gint window_x, gint window_y, gint *buffer_x, gint *buffer_y);
gpointer gtk_text_view_get_window(GtkTextView *text_view, GtkTextWindowType win);
GtkTextWindowType gtk_text_view_get_window_type(GtkTextView *text_view, gpointer window);
void gtk_text_view_add_child_at_anchor(GtkTextView *text_view, GtkWidget *child, GtkTextChildAnchor *anchor);
void gtk_text_view_add_child_in_window(GtkTextView *text_view, GtkWidget *child, GtkTextWindowType which_window, gint xpos, gint ypos);
void gtk_text_view_move_child(GtkTextView *text_view, GtkWidget *child, gint xpos, gint ypos);
gboolean gtk_text_view_forward_display_line(GtkTextView *text_view, GtkTextIter *iter);
gboolean gtk_text_view_backward_display_line(GtkTextView *text_view, GtkTextIter *iter);
gboolean gtk_text_view_forward_display_line_end(GtkTextView *text_view, GtkTextIter *iter);
gboolean gtk_text_view_backward_display_line_start(GtkTextView *text_view, GtkTextIter *iter);
gboolean gtk_text_view_starts_display_line(GtkTextView *text_view, const GtkTextIter *iter);
gboolean gtk_text_view_move_visually(GtkTextView *text_view, GtkTextIter *iter, gint count);
gboolean gtk_text_view_move_mark_onscreen(GtkTextView *text_view, GtkTextMark *mark);
gboolean gtk_text_view_place_cursor_onscreen(GtkTextView *text_view);
void gtk_text_view_reset_cursor_blink(GtkTextView *text_view);
gboolean gtk_text_view_im_context_filter_keypress(GtkTextView *text_view, gpointer event);
void gtk_text_view_reset_im_context(GtkTextView *text_view);
gpointer gtk_text_view_get_default_attributes(GtkTextView *text_view);

#ifdef __cplusplus
}
#endif
#endif

/* Round 14: icon theme API */
GType gtk_icon_source_get_type(void);
GtkIconSource *gtk_icon_source_new(void);
GtkIconSource *gtk_icon_source_copy(const GtkIconSource *source);
void gtk_icon_source_free(GtkIconSource *source);
void gtk_icon_source_set_filename(GtkIconSource *source, const gchar *filename);
const gchar *gtk_icon_source_get_filename(const GtkIconSource *source);
void gtk_icon_source_set_icon_name(GtkIconSource *source, const gchar *icon_name);
const gchar *gtk_icon_source_get_icon_name(const GtkIconSource *source);
void gtk_icon_source_set_pixbuf(GtkIconSource *source, GdkPixbuf *pixbuf);
GdkPixbuf *gtk_icon_source_get_pixbuf(const GtkIconSource *source);
void gtk_icon_source_set_size(GtkIconSource *source, GtkIconSize size);
GtkIconSize gtk_icon_source_get_size(const GtkIconSource *source);
void gtk_icon_source_set_size_wildcarded(GtkIconSource *source, gboolean setting);
gboolean gtk_icon_source_get_size_wildcarded(const GtkIconSource *source);
void gtk_icon_source_set_state(GtkIconSource *source, GtkStateType state);
GtkStateType gtk_icon_source_get_state(const GtkIconSource *source);
void gtk_icon_source_set_state_wildcarded(GtkIconSource *source, gboolean setting);
gboolean gtk_icon_source_get_state_wildcarded(const GtkIconSource *source);
void gtk_icon_source_set_direction(GtkIconSource *source, GtkTextDirection direction);
GtkTextDirection gtk_icon_source_get_direction(const GtkIconSource *source);
void gtk_icon_source_set_direction_wildcarded(GtkIconSource *source, gboolean setting);
gboolean gtk_icon_source_get_direction_wildcarded(const GtkIconSource *source);
GType gtk_icon_info_get_type(void);
GtkIconInfo *gtk_icon_info_new_for_pixbuf(GtkIconTheme *icon_theme, GdkPixbuf *pixbuf);
GtkIconInfo *gtk_icon_info_copy(GtkIconInfo *icon_info);
void gtk_icon_info_free(GtkIconInfo *icon_info);
gchar *gtk_icon_info_get_filename(GtkIconInfo *icon_info);
gchar *gtk_icon_info_get_display_name(GtkIconInfo *icon_info);
GdkPixbuf *gtk_icon_info_get_builtin_pixbuf(GtkIconInfo *icon_info);
gboolean gtk_icon_info_get_embedded_rect(GtkIconInfo *icon_info, GdkRectangle *rectangle);
gboolean gtk_icon_info_get_attach_points(GtkIconInfo *icon_info, GdkPoint **points, gint *n_points);
gint gtk_icon_info_get_base_size(GtkIconInfo *icon_info);
gint gtk_icon_info_get_base_scale(GtkIconInfo *icon_info);
gboolean gtk_icon_info_is_symbolic(GtkIconInfo *icon_info);
void gtk_icon_info_set_raw_coordinates(GtkIconInfo *icon_info, gboolean raw_coordinates);
GdkPixbuf *gtk_icon_info_load_icon(GtkIconInfo *icon_info, GError **error);
GdkPixbuf *gtk_icon_info_load_symbolic(GtkIconInfo *icon_info, const GdkRGBA *fg, const GdkRGBA *success_color, const GdkRGBA *warning_color, const GdkRGBA *error_color, gboolean *was_symbolic, GError **error);
GdkPixbuf *gtk_icon_info_load_symbolic_for_context(GtkIconInfo *icon_info, GtkStyleContext *context, gboolean *was_symbolic, GError **error);
GdkPixbuf *gtk_icon_info_load_symbolic_for_style(GtkIconInfo *icon_info, GtkStyle *style, GtkStateType state, gboolean *was_symbolic, GError **error);
gpointer gtk_icon_info_load_surface(GtkIconInfo *icon_info, gpointer display, GError **error);
void gtk_icon_info_load_icon_async(GtkIconInfo *icon_info, gpointer cancellable, gpointer callback, gpointer user_data);
GdkPixbuf *gtk_icon_info_load_icon_finish(GtkIconInfo *icon_info, gpointer res, GError **error);
void gtk_icon_info_load_symbolic_async(GtkIconInfo *icon_info, const GdkRGBA *fg, const GdkRGBA *success_color, const GdkRGBA *warning_color, const GdkRGBA *error_color, gpointer cancellable, gpointer callback, gpointer user_data);
GdkPixbuf *gtk_icon_info_load_symbolic_finish(GtkIconInfo *icon_info, gpointer res, gboolean *was_symbolic, GError **error);
void gtk_icon_info_load_symbolic_for_context_async(GtkIconInfo *icon_info, GtkStyleContext *context, gpointer cancellable, gpointer callback, gpointer user_data);
GdkPixbuf *gtk_icon_info_load_symbolic_for_context_finish(GtkIconInfo *icon_info, gpointer res, gboolean *was_symbolic, GError **error);
GtkIconSize gtk_icon_size_register(const gchar *name, gint width, gint height);
void gtk_icon_size_register_alias(const gchar *alias, GtkIconSize target);
GtkIconSize gtk_icon_size_from_name(const gchar *name);
const gchar *gtk_icon_size_get_name(GtkIconSize size);
gboolean gtk_icon_size_lookup(GtkIconSize size, gint *width, gint *height);
gboolean gtk_icon_size_lookup_for_settings(gpointer settings, GtkIconSize size, gint *width, gint *height);
GType gtk_icon_set_get_type(void);
GtkIconSet *gtk_icon_set_new(void);
GtkIconSet *gtk_icon_set_new_from_pixbuf(GdkPixbuf *pixbuf);
GtkIconSet *gtk_icon_set_ref(GtkIconSet *icon_set);
void gtk_icon_set_unref(GtkIconSet *icon_set);
GtkIconSet *gtk_icon_set_copy(GtkIconSet *icon_set);
void gtk_icon_set_add_source(GtkIconSet *icon_set, const GtkIconSource *source);
void gtk_icon_set_get_sizes(GtkIconSet *icon_set, GtkIconSize **sizes, gint *n_sizes);
GdkPixbuf *gtk_icon_set_render_icon_pixbuf(GtkIconSet *icon_set, GtkStyleContext *context, GtkIconSize size);
GdkPixbuf *gtk_icon_set_render_icon(GtkIconSet *icon_set, GtkStyle *style, GtkTextDirection direction, GtkStateType state, GtkIconSize size, GtkWidget *widget, const gchar *detail);
gpointer gtk_icon_set_render_icon_surface(GtkIconSet *icon_set, GtkStyleContext *context, GtkIconSize size, gdouble scale, gpointer reference_window, const gchar *detail, gpointer display);
GType gtk_icon_factory_get_type(void);
GtkIconFactory *gtk_icon_factory_new(void);
void gtk_icon_factory_add(GtkIconFactory *factory, const gchar *stock_id, GtkIconSet *icon_set);
GtkIconSet *gtk_icon_factory_lookup(GtkIconFactory *factory, const gchar *stock_id);
void gtk_icon_factory_add_default(GtkIconFactory *factory);
void gtk_icon_factory_remove_default(GtkIconFactory *factory);
GtkIconSet *gtk_icon_factory_lookup_default(const gchar *stock_id);
GType gtk_icon_theme_get_type(void);
GtkIconTheme *gtk_icon_theme_new(void);
GtkIconTheme *gtk_icon_theme_get_default(void);
GtkIconTheme *gtk_icon_theme_get_for_screen(GdkScreen *screen);
void gtk_icon_theme_set_screen(GtkIconTheme *icon_theme, GdkScreen *screen);
void gtk_icon_theme_set_search_path(GtkIconTheme *icon_theme, const gchar *const *path, gint n_elements);
void gtk_icon_theme_get_search_path(GtkIconTheme *icon_theme, gchar ***path, gint *n_elements);
void gtk_icon_theme_append_search_path(GtkIconTheme *icon_theme, const gchar *path);
void gtk_icon_theme_prepend_search_path(GtkIconTheme *icon_theme, const gchar *path);
void gtk_icon_theme_add_resource_path(GtkIconTheme *icon_theme, const gchar *path);
void gtk_icon_theme_set_custom_theme(GtkIconTheme *icon_theme, const gchar *theme_name);
void gtk_icon_theme_add_builtin_icon(const gchar *icon_name, gint size, GdkPixbuf *pixbuf);
gboolean gtk_icon_theme_has_icon(GtkIconTheme *icon_theme, const gchar *icon_name);
gchar **gtk_icon_theme_list_icons(GtkIconTheme *icon_theme, const gchar *context);
gchar **gtk_icon_theme_list_contexts(GtkIconTheme *icon_theme);
gchar *gtk_icon_theme_get_example_icon_name(GtkIconTheme *icon_theme);
gint *gtk_icon_theme_get_icon_sizes(GtkIconTheme *icon_theme, const gchar *icon_name);
gboolean gtk_icon_theme_rescan_if_needed(GtkIconTheme *icon_theme);
GtkIconInfo *gtk_icon_theme_lookup_icon(GtkIconTheme *icon_theme, const gchar *icon_name, gint size, gint flags);
GtkIconInfo *gtk_icon_theme_lookup_icon_for_scale(GtkIconTheme *icon_theme, const gchar *icon_name, gint size, gint scale, gint flags);
GtkIconInfo *gtk_icon_theme_lookup_by_gicon(GtkIconTheme *icon_theme, gpointer icon, gint size, gint flags);
GtkIconInfo *gtk_icon_theme_lookup_by_gicon_for_scale(GtkIconTheme *icon_theme, gpointer icon, gint size, gint scale, gint flags);
GdkPixbuf *gtk_icon_theme_load_icon(GtkIconTheme *icon_theme, const gchar *icon_name, gint size, gint flags, GError **error);
GdkPixbuf *gtk_icon_theme_load_icon_for_scale(GtkIconTheme *icon_theme, const gchar *icon_name, gint size, gint scale, gint flags, GError **error);
gpointer gtk_icon_theme_load_surface(GtkIconTheme *icon_theme, const gchar *icon_name, gint size, gint scale, gpointer reference_window, gint flags, GError **error);
GdkPixbuf *gtk_icon_theme_choose_icon(GtkIconTheme *icon_theme, const gchar **icon_names, gint size, gint flags);
GdkPixbuf *gtk_icon_theme_choose_icon_for_scale(GtkIconTheme *icon_theme, const gchar **icon_names, gint size, gint scale, gint flags);
guint gtk_icon_theme_error_quark(void);

/* Round 15: printing API */
typedef struct _GtkPrintSettings GtkPrintSettings;
typedef struct _GtkPrintContext GtkPrintContext;
typedef struct _GtkPrintOperation GtkPrintOperation;
typedef struct _GtkPrintOperationPreview GtkPrintOperationPreview;
typedef struct _GtkPageSetup GtkPageSetup;
typedef struct _GtkPaperSize GtkPaperSize;
typedef struct _GtkPageRange { gint start; gint end; } GtkPageRange;
typedef enum { GTK_UNIT_PIXEL, GTK_UNIT_POINTS, GTK_UNIT_INCH, GTK_UNIT_MM } GtkUnit;
typedef enum { GTK_PAGE_ORIENTATION_PORTRAIT, GTK_PAGE_ORIENTATION_LANDSCAPE, GTK_PAGE_ORIENTATION_REVERSE_PORTRAIT, GTK_PAGE_ORIENTATION_REVERSE_LANDSCAPE } GtkPageOrientation;
typedef enum { GTK_PRINT_PAGES_ALL, GTK_PRINT_PAGES_CURRENT, GTK_PRINT_PAGES_RANGES, GTK_PRINT_PAGES_SELECTION } GtkPrintPages;
typedef enum { GTK_PAGE_SET_ALL, GTK_PAGE_SET_EVEN, GTK_PAGE_SET_ODD } GtkPageSet;
typedef enum { GTK_NUMBER_UP_LAYOUT_LEFT_TO_RIGHT_TOP_TO_BOTTOM, GTK_NUMBER_UP_LAYOUT_LEFT_TO_RIGHT_BOTTOM_TO_TOP, GTK_NUMBER_UP_LAYOUT_RIGHT_TO_LEFT_TOP_TO_BOTTOM, GTK_NUMBER_UP_LAYOUT_RIGHT_TO_LEFT_BOTTOM_TO_TOP, GTK_NUMBER_UP_LAYOUT_TOP_TO_BOTTOM_LEFT_TO_RIGHT, GTK_NUMBER_UP_LAYOUT_TOP_TO_BOTTOM_RIGHT_TO_LEFT, GTK_NUMBER_UP_LAYOUT_BOTTOM_TO_TOP_LEFT_TO_RIGHT, GTK_NUMBER_UP_LAYOUT_BOTTOM_TO_TOP_RIGHT_TO_LEFT } GtkNumberUpLayout;
typedef enum { GTK_PRINT_DUPLEX_SIMPLEX, GTK_PRINT_DUPLEX_HORIZONTAL, GTK_PRINT_DUPLEX_VERTICAL } GtkPrintDuplex;
typedef enum { GTK_PRINT_QUALITY_LOW, GTK_PRINT_QUALITY_NORMAL, GTK_PRINT_QUALITY_HIGH } GtkPrintQuality;
typedef enum { GTK_PRINT_STATUS_INITIAL, GTK_PRINT_STATUS_PREPARING, GTK_PRINT_STATUS_GENERATING_DATA, GTK_PRINT_STATUS_SENDING_DATA, GTK_PRINT_STATUS_PENDING, GTK_PRINT_STATUS_PENDING_ISSUE, GTK_PRINT_STATUS_PRINTING, GTK_PRINT_STATUS_FINISHED, GTK_PRINT_STATUS_FINISHED_ABORTED } GtkPrintStatus;
typedef enum { GTK_PRINT_OPERATION_RESULT_ERROR, GTK_PRINT_OPERATION_RESULT_APPLY, GTK_PRINT_OPERATION_RESULT_CANCEL, GTK_PRINT_OPERATION_RESULT_IN_PROGRESS } GtkPrintOperationResult;
typedef enum { GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_PRINT_OPERATION_ACTION_PRINT, GTK_PRINT_OPERATION_ACTION_PREVIEW, GTK_PRINT_OPERATION_ACTION_EXPORT } GtkPrintOperationAction;
GType gtk_print_settings_get_type(void);
GtkPrintSettings *gtk_print_settings_new(void);
GtkPrintSettings *gtk_print_settings_copy(GtkPrintSettings *other);
GtkPrintSettings *gtk_print_settings_new_from_file(const gchar *file_name, GError **error);
gboolean gtk_print_settings_load_file(GtkPrintSettings *settings, const gchar *file_name, GError **error);
gboolean gtk_print_settings_to_file(GtkPrintSettings *settings, const gchar *file_name, GError **error);
GtkPrintSettings *gtk_print_settings_new_from_key_file(gpointer key_file, const gchar *group_name, GError **error);
gboolean gtk_print_settings_load_key_file(GtkPrintSettings *settings, gpointer key_file, const gchar *group_name, GError **error);
void gtk_print_settings_to_key_file(GtkPrintSettings *settings, gpointer key_file, const gchar *group_name);
gboolean gtk_print_settings_has_key(GtkPrintSettings *settings, const gchar *key);
const gchar *gtk_print_settings_get(GtkPrintSettings *settings, const gchar *key);
void gtk_print_settings_set(GtkPrintSettings *settings, const gchar *key, const gchar *value);
void gtk_print_settings_unset(GtkPrintSettings *settings, const gchar *key);
void gtk_print_settings_foreach(GtkPrintSettings *settings, gpointer func, gpointer user_data);
gboolean gtk_print_settings_get_bool(GtkPrintSettings *settings, const gchar *key);
void gtk_print_settings_set_bool(GtkPrintSettings *settings, const gchar *key, gboolean value);
gdouble gtk_print_settings_get_double(GtkPrintSettings *settings, const gchar *key);
gdouble gtk_print_settings_get_double_with_default(GtkPrintSettings *settings, const gchar *key, gdouble def);
void gtk_print_settings_set_double(GtkPrintSettings *settings, const gchar *key, gdouble value);
gdouble gtk_print_settings_get_length(GtkPrintSettings *settings, const gchar *key, GtkUnit unit);
void gtk_print_settings_set_length(GtkPrintSettings *settings, const gchar *key, gdouble value, GtkUnit unit);
gint gtk_print_settings_get_int(GtkPrintSettings *settings, const gchar *key);
gint gtk_print_settings_get_int_with_default(GtkPrintSettings *settings, const gchar *key, gint def);
void gtk_print_settings_set_int(GtkPrintSettings *settings, const gchar *key, gint value);
const gchar *gtk_print_settings_get_printer(GtkPrintSettings *settings);
void gtk_print_settings_set_printer(GtkPrintSettings *settings, const gchar *printer);
GtkPageOrientation gtk_print_settings_get_orientation(GtkPrintSettings *settings);
void gtk_print_settings_set_orientation(GtkPrintSettings *settings, GtkPageOrientation orientation);
GtkPaperSize *gtk_print_settings_get_paper_size(GtkPrintSettings *settings);
void gtk_print_settings_set_paper_size(GtkPrintSettings *settings, GtkPaperSize *paper_size);
gdouble gtk_print_settings_get_paper_width(GtkPrintSettings *settings, GtkUnit unit);
void gtk_print_settings_set_paper_width(GtkPrintSettings *settings, gdouble width, GtkUnit unit);
gdouble gtk_print_settings_get_paper_height(GtkPrintSettings *settings, GtkUnit unit);
void gtk_print_settings_set_paper_height(GtkPrintSettings *settings, gdouble height, GtkUnit unit);
gboolean gtk_print_settings_get_use_color(GtkPrintSettings *settings);
void gtk_print_settings_set_use_color(GtkPrintSettings *settings, gboolean use_color);
gboolean gtk_print_settings_get_collate(GtkPrintSettings *settings);
void gtk_print_settings_set_collate(GtkPrintSettings *settings, gboolean collate);
gboolean gtk_print_settings_get_reverse(GtkPrintSettings *settings);
void gtk_print_settings_set_reverse(GtkPrintSettings *settings, gboolean reverse);
GtkPrintDuplex gtk_print_settings_get_duplex(GtkPrintSettings *settings);
void gtk_print_settings_set_duplex(GtkPrintSettings *settings, GtkPrintDuplex duplex);
GtkPrintQuality gtk_print_settings_get_quality(GtkPrintSettings *settings);
void gtk_print_settings_set_quality(GtkPrintSettings *settings, GtkPrintQuality quality);
gint gtk_print_settings_get_n_copies(GtkPrintSettings *settings);
void gtk_print_settings_set_n_copies(GtkPrintSettings *settings, gint num_copies);
gint gtk_print_settings_get_number_up(GtkPrintSettings *settings);
void gtk_print_settings_set_number_up(GtkPrintSettings *settings, gint number_up);
GtkNumberUpLayout gtk_print_settings_get_number_up_layout(GtkPrintSettings *settings);
void gtk_print_settings_set_number_up_layout(GtkPrintSettings *settings, GtkNumberUpLayout number_up_layout);
gint gtk_print_settings_get_resolution(GtkPrintSettings *settings);
void gtk_print_settings_set_resolution(GtkPrintSettings *settings, gint resolution);
gint gtk_print_settings_get_resolution_x(GtkPrintSettings *settings);
gint gtk_print_settings_get_resolution_y(GtkPrintSettings *settings);
void gtk_print_settings_set_resolution_xy(GtkPrintSettings *settings, gint resolution_x, gint resolution_y);
gdouble gtk_print_settings_get_printer_lpi(GtkPrintSettings *settings);
void gtk_print_settings_set_printer_lpi(GtkPrintSettings *settings, gdouble lpi);
gdouble gtk_print_settings_get_scale(GtkPrintSettings *settings);
void gtk_print_settings_set_scale(GtkPrintSettings *settings, gdouble scale);
GtkPrintPages gtk_print_settings_get_print_pages(GtkPrintSettings *settings);
void gtk_print_settings_set_print_pages(GtkPrintSettings *settings, GtkPrintPages pages);
GtkPageRange *gtk_print_settings_get_page_ranges(GtkPrintSettings *settings, gint *num_ranges);
void gtk_print_settings_set_page_ranges(GtkPrintSettings *settings, GtkPageRange *page_ranges, gint num_ranges);
GtkPageSet gtk_print_settings_get_page_set(GtkPrintSettings *settings);
void gtk_print_settings_set_page_set(GtkPrintSettings *settings, GtkPageSet page_set);
const gchar *gtk_print_settings_get_default_source(GtkPrintSettings *settings);
void gtk_print_settings_set_default_source(GtkPrintSettings *settings, const gchar *default_source);
const gchar *gtk_print_settings_get_media_type(GtkPrintSettings *settings);
void gtk_print_settings_set_media_type(GtkPrintSettings *settings, const gchar *media_type);
const gchar *gtk_print_settings_get_dither(GtkPrintSettings *settings);
void gtk_print_settings_set_dither(GtkPrintSettings *settings, const gchar *dither);
const gchar *gtk_print_settings_get_finishings(GtkPrintSettings *settings);
void gtk_print_settings_set_finishings(GtkPrintSettings *settings, const gchar *finishings);
const gchar *gtk_print_settings_get_output_bin(GtkPrintSettings *settings);
void gtk_print_settings_set_output_bin(GtkPrintSettings *settings, const gchar *output_bin);
gpointer gtk_print_settings_to_gvariant(GtkPrintSettings *settings);
GtkPrintSettings *gtk_print_settings_new_from_gvariant(gpointer variant);
GType gtk_print_context_get_type(void);
cairo_t *gtk_print_context_get_cairo_context(GtkPrintContext *context);
gdouble gtk_print_context_get_dpi_x(GtkPrintContext *context);
gdouble gtk_print_context_get_dpi_y(GtkPrintContext *context);
gdouble gtk_print_context_get_width(GtkPrintContext *context);
gdouble gtk_print_context_get_height(GtkPrintContext *context);
GtkPageSetup *gtk_print_context_get_page_setup(GtkPrintContext *context);
gpointer gtk_print_context_get_pango_fontmap(GtkPrintContext *context);
gpointer gtk_print_context_create_pango_context(GtkPrintContext *context);
gpointer gtk_print_context_create_pango_layout(GtkPrintContext *context);
gboolean gtk_print_context_get_hard_margins(GtkPrintContext *context, gdouble *top, gdouble *bottom, gdouble *left, gdouble *right);
void gtk_print_context_set_cairo_context(GtkPrintContext *context, cairo_t *cr, gdouble dpi_x, gdouble dpi_y);
GType gtk_print_operation_get_type(void);
GType gtk_print_operation_preview_get_type(void);
GType gtk_page_setup_get_type(void);
guint gtk_print_error_quark(void);
GtkPrintOperation *gtk_print_operation_new(void);
void gtk_print_operation_set_default_page_setup(GtkPrintOperation *op, GtkPageSetup *default_page_setup);
GtkPageSetup *gtk_print_operation_get_default_page_setup(GtkPrintOperation *op);
void gtk_print_operation_set_print_settings(GtkPrintOperation *op, GtkPrintSettings *print_settings);
GtkPrintSettings *gtk_print_operation_get_print_settings(GtkPrintOperation *op);
void gtk_print_operation_set_job_name(GtkPrintOperation *op, const gchar *job_name);
void gtk_print_operation_set_n_pages(GtkPrintOperation *op, gint n_pages);
void gtk_print_operation_set_current_page(GtkPrintOperation *op, gint current_page);
void gtk_print_operation_set_use_full_page(GtkPrintOperation *op, gboolean full_page);
void gtk_print_operation_set_unit(GtkPrintOperation *op, GtkUnit unit);
void gtk_print_operation_set_export_filename(GtkPrintOperation *op, const gchar *filename);
void gtk_print_operation_set_track_print_status(GtkPrintOperation *op, gboolean track_status);
void gtk_print_operation_set_show_progress(GtkPrintOperation *op, gboolean show_progress);
void gtk_print_operation_set_allow_async(GtkPrintOperation *op, gboolean allow_async);
void gtk_print_operation_set_custom_tab_label(GtkPrintOperation *op, const gchar *label);
GtkPrintOperationResult gtk_print_operation_run(GtkPrintOperation *op, GtkPrintOperationAction action, GtkWindow *parent, GError **error);
void gtk_print_operation_get_error(GtkPrintOperation *op, GError **error);
GtkPrintStatus gtk_print_operation_get_status(GtkPrintOperation *op);
const gchar *gtk_print_operation_get_status_string(GtkPrintOperation *op);
gboolean gtk_print_operation_is_finished(GtkPrintOperation *op);
void gtk_print_operation_cancel(GtkPrintOperation *op);
void gtk_print_operation_draw_page_finish(GtkPrintOperation *op);
void gtk_print_operation_set_defer_drawing(GtkPrintOperation *op);
void gtk_print_operation_set_support_selection(GtkPrintOperation *op, gboolean support_selection);
gboolean gtk_print_operation_get_support_selection(GtkPrintOperation *op);
void gtk_print_operation_set_has_selection(GtkPrintOperation *op, gboolean has_selection);
gboolean gtk_print_operation_get_has_selection(GtkPrintOperation *op);
void gtk_print_operation_set_embed_page_setup(GtkPrintOperation *op, gboolean embed);
gboolean gtk_print_operation_get_embed_page_setup(GtkPrintOperation *op);
gint gtk_print_operation_get_n_pages_to_print(GtkPrintOperation *op);
void gtk_print_operation_preview_render_page(GtkPrintOperationPreview *preview, gint page_nr);
gboolean gtk_print_operation_preview_is_selected(GtkPrintOperationPreview *preview, gint page_nr);
void gtk_print_operation_preview_end_preview(GtkPrintOperationPreview *preview);
void gtk_print_job_set_page_set(gpointer job, GtkPageSet page_set);
void gtk_print_job_set_pages(gpointer job, gint start_page, gint end_page);
GtkPageSetup *gtk_run_page_setup_dialog(GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings);
void gtk_run_page_setup_dialog_async(GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings, gpointer done_cb, gpointer data);

/* Round 16: recent manager API */
typedef struct _GtkRecentManager GtkRecentManager;
typedef struct _GtkRecentInfo GtkRecentInfo;
typedef struct _GtkRecentFilter GtkRecentFilter;
typedef struct _GtkRecentData GtkRecentData;
typedef struct _GtkRecentFilterInfo {
    guint contains; const gchar *uri; const gchar *display_name; const gchar *mime_type;
    const gchar **applications; const gchar **groups; gint age; gboolean is_local;
} GtkRecentFilterInfo;
typedef guint GtkRecentFilterFlags;
guint gtk_recent_manager_error_quark(void);
GType gtk_recent_manager_get_type(void);
GType gtk_recent_info_get_type(void);
GType gtk_recent_filter_get_type(void);
guint gtk_recent_chooser_error_quark(void);
GtkRecentManager *gtk_recent_manager_new(void);
GtkRecentManager *gtk_recent_manager_get_default(void);
gboolean gtk_recent_manager_add_item(GtkRecentManager *manager, const gchar *uri);
gboolean gtk_recent_manager_add_full(GtkRecentManager *manager, const gchar *uri, const GtkRecentData *recent_data);
gboolean gtk_recent_manager_remove_item(GtkRecentManager *manager, const gchar *uri, GError **error);
GtkRecentInfo *gtk_recent_manager_lookup_item(GtkRecentManager *manager, const gchar *uri, GError **error);
gboolean gtk_recent_manager_has_item(GtkRecentManager *manager, const gchar *uri);
gboolean gtk_recent_manager_move_item(GtkRecentManager *manager, const gchar *uri, const gchar *new_uri, GError **error);
GList *gtk_recent_manager_get_items(GtkRecentManager *manager);
gint gtk_recent_manager_purge_items(GtkRecentManager *manager, GError **error);
GtkRecentInfo *gtk_recent_info_ref(GtkRecentInfo *info);
void gtk_recent_info_unref(GtkRecentInfo *info);
const gchar *gtk_recent_info_get_uri(GtkRecentInfo *info);
const gchar *gtk_recent_info_get_display_name(GtkRecentInfo *info);
const gchar *gtk_recent_info_get_description(GtkRecentInfo *info);
const gchar *gtk_recent_info_get_mime_type(GtkRecentInfo *info);
time_t gtk_recent_info_get_added(GtkRecentInfo *info);
time_t gtk_recent_info_get_modified(GtkRecentInfo *info);
time_t gtk_recent_info_get_visited(GtkRecentInfo *info);
gboolean gtk_recent_info_get_private_hint(GtkRecentInfo *info);
gboolean gtk_recent_info_get_application_info(GtkRecentInfo *info, const gchar *app_name, const gchar **app_exec, guint *count, time_t *stamp);
gpointer gtk_recent_info_create_app_info(GtkRecentInfo *info, const gchar *app_name, GError **error);
gchar **gtk_recent_info_get_applications(GtkRecentInfo *info, gsize *length);
gchar *gtk_recent_info_last_application(GtkRecentInfo *info);
gboolean gtk_recent_info_has_application(GtkRecentInfo *info, const gchar *app_name);
gchar **gtk_recent_info_get_groups(GtkRecentInfo *info, gsize *length);
gboolean gtk_recent_info_has_group(GtkRecentInfo *info, const gchar *group_name);
GdkPixbuf *gtk_recent_info_get_icon(GtkRecentInfo *info, gint size);
gpointer gtk_recent_info_get_gicon(GtkRecentInfo *info);
gchar *gtk_recent_info_get_short_name(GtkRecentInfo *info);
gchar *gtk_recent_info_get_uri_display(GtkRecentInfo *info);
gint gtk_recent_info_get_age(GtkRecentInfo *info);
gboolean gtk_recent_info_is_local(GtkRecentInfo *info);
gboolean gtk_recent_info_exists(GtkRecentInfo *info);
gboolean gtk_recent_info_match(GtkRecentInfo *info_a, GtkRecentInfo *info_b);
GtkRecentFilter *gtk_recent_filter_new(void);
void gtk_recent_filter_set_name(GtkRecentFilter *filter, const gchar *name);
const gchar *gtk_recent_filter_get_name(GtkRecentFilter *filter);
void gtk_recent_filter_add_mime_type(GtkRecentFilter *filter, const gchar *mime_type);
void gtk_recent_filter_add_pattern(GtkRecentFilter *filter, const gchar *pattern);
void gtk_recent_filter_add_pixbuf_formats(GtkRecentFilter *filter);
void gtk_recent_filter_add_application(GtkRecentFilter *filter, const gchar *application);
void gtk_recent_filter_add_group(GtkRecentFilter *filter, const gchar *group);
void gtk_recent_filter_add_age(GtkRecentFilter *filter, gint days);
void gtk_recent_filter_add_custom(GtkRecentFilter *filter, GtkRecentFilterFlags needed, gpointer func, gpointer data, gpointer data_destroy);
GtkRecentFilterFlags gtk_recent_filter_get_needed(GtkRecentFilter *filter);
gboolean gtk_recent_filter_filter(GtkRecentFilter *filter, const GtkRecentFilterInfo *filter_info);
GtkRecentFilter *gtk_recent_filter_ref(GtkRecentFilter *filter);
void gtk_recent_filter_unref(GtkRecentFilter *filter);

/* Round 17: gesture API */
typedef struct _GtkGesture GtkGesture;
typedef struct _GtkGestureGroup GtkGestureGroup;
typedef struct _GdkEventSequence GdkEventSequence;
typedef enum { GTK_EVENT_SEQUENCE_NONE, GTK_EVENT_SEQUENCE_CLAIMED, GTK_EVENT_SEQUENCE_DENIED } GtkEventSequenceState;
typedef GtkOrientation GdkOrientation;
#define GDK_ORIENTATION_HORIZONTAL GTK_ORIENTATION_HORIZONTAL
#define GDK_ORIENTATION_VERTICAL GTK_ORIENTATION_VERTICAL
GType gtk_gesture_get_type(void);
GType gtk_gesture_single_get_type(void);
GType gtk_gesture_multi_press_get_type(void);
GType gtk_gesture_drag_get_type(void);
GType gtk_gesture_long_press_get_type(void);
GType gtk_gesture_pan_get_type(void);
GType gtk_gesture_rotate_get_type(void);
GType gtk_gesture_swipe_get_type(void);
GType gtk_gesture_zoom_get_type(void);
GType gtk_gesture_stylus_get_type(void);
GtkGesture *gtk_gesture_drag_new(GtkWidget *widget);
GtkGesture *gtk_gesture_long_press_new(GtkWidget *widget);
GtkGesture *gtk_gesture_multi_press_new(GtkWidget *widget);
GtkGesture *gtk_gesture_pan_new(GtkWidget *widget, GdkOrientation orientation);
GtkGesture *gtk_gesture_rotate_new(GtkWidget *widget);
GtkGesture *gtk_gesture_swipe_new(GtkWidget *widget);
GtkGesture *gtk_gesture_zoom_new(GtkWidget *widget);
GtkGesture *gtk_gesture_stylus_new(GtkWidget *widget);
GtkWidget *gtk_gesture_get_widget(GtkGesture *gesture);
gboolean gtk_gesture_handles_sequence(GtkGesture *gesture, GdkEventSequence *sequence);
gboolean gtk_gesture_is_active(GtkGesture *gesture);
gboolean gtk_gesture_is_grouped_with(GtkGesture *gesture, GtkGesture *other);
GtkGestureGroup *gtk_gesture_get_group(GtkGesture *gesture);
void gtk_gesture_set_group(GtkGesture *gesture, GtkGestureGroup *group);
void gtk_gesture_group(GtkGesture *lead, GtkGesture *other);
void gtk_gesture_ungroup(GtkGesture *gesture);
GdkWindow *gtk_gesture_get_window(GtkGesture *gesture);
void gtk_gesture_set_window(GtkGesture *gesture, GdkWindow *window);
gboolean gtk_gesture_set_state(GtkGesture *gesture, GtkEventSequenceState state);
GtkEventSequenceState gtk_gesture_get_sequence_state(GtkGesture *gesture, GdkEventSequence *sequence);
gboolean gtk_gesture_set_sequence_state(GtkGesture *gesture, GdkEventSequence *sequence, GtkEventSequenceState state);
GList *gtk_gesture_get_sequences(GtkGesture *gesture);
GdkEventSequence *gtk_gesture_get_last_updated_sequence(GtkGesture *gesture);
GdkEvent *gtk_gesture_get_last_event(GtkGesture *gesture, GdkEventSequence *sequence);
gboolean gtk_gesture_get_point(GtkGesture *gesture, GdkEventSequence *sequence, gdouble *x, gdouble *y);
GdkDevice *gtk_gesture_get_device(GtkGesture *gesture);
gboolean gtk_gesture_get_bounding_box(GtkGesture *gesture, GdkRectangle *rect);
gboolean gtk_gesture_get_bounding_box_center(GtkGesture *gesture, gdouble *x, gdouble *y);
gboolean gtk_gesture_is_recognized(GtkGesture *gesture);
gint gtk_gesture_single_get_button(GtkGesture *gesture);
void gtk_gesture_single_set_button(GtkGesture *gesture, guint button);
guint gtk_gesture_single_get_current_button(GtkGesture *gesture);
GdkEventSequence *gtk_gesture_single_get_current_sequence(GtkGesture *gesture);
gboolean gtk_gesture_single_get_exclusive(GtkGesture *gesture);
void gtk_gesture_single_set_exclusive(GtkGesture *gesture, gboolean exclusive);
gboolean gtk_gesture_single_get_touch_only(GtkGesture *gesture);
void gtk_gesture_single_set_touch_only(GtkGesture *gesture, gboolean touch_only);
void gtk_gesture_multi_press_get_area(GtkGesture *gesture, GdkRectangle *rect);
void gtk_gesture_multi_press_set_area(GtkGesture *gesture, GdkRectangle *rect);
gboolean gtk_gesture_drag_get_start_point(GtkGesture *gesture, gdouble *x, gdouble *y);
gboolean gtk_gesture_drag_get_offset(GtkGesture *gesture, gdouble *x, gdouble *y);
GdkOrientation gtk_gesture_pan_get_orientation(GtkGesture *gesture);
void gtk_gesture_pan_set_orientation(GtkGesture *gesture, GdkOrientation orientation);
gdouble gtk_gesture_rotate_get_angle_delta(GtkGesture *gesture);
gboolean gtk_gesture_swipe_get_velocity(GtkGesture *gesture, gdouble *velocity_x, gdouble *velocity_y);
gdouble gtk_gesture_zoom_get_scale_delta(GtkGesture *gesture);
gboolean gtk_gesture_stylus_get_axes(GtkGesture *gesture, GdkEventSequence *sequence, gdouble **axes);
gboolean gtk_gesture_stylus_get_axis(GtkGesture *gesture, GdkEventSequence *sequence, gint axis, gdouble *value);
gboolean gtk_gesture_stylus_get_device_tool(GtkGesture *gesture, gpointer *tool);

/* Round 18: cell renderer / cell area API */
typedef struct _GtkCellArea GtkCellArea;
typedef struct _GtkCellAreaBox GtkCellAreaBox;
typedef struct _GtkCellAreaContext GtkCellAreaContext;
typedef struct _GtkCellEditable GtkCellEditable;
typedef guint GtkCellRendererState;
GType gtk_cell_renderer_get_type(void);
GType gtk_cell_renderer_accel_get_type(void);
GType gtk_cell_renderer_combo_get_type(void);
GType gtk_cell_renderer_pixbuf_get_type(void);
GType gtk_cell_renderer_progress_get_type(void);
GType gtk_cell_renderer_spin_get_type(void);
GType gtk_cell_renderer_spinner_get_type(void);
GType gtk_cell_renderer_text_get_type(void);
GType gtk_cell_renderer_toggle_get_type(void);
GtkCellRenderer *gtk_cell_renderer_accel_new(void);
GtkCellRenderer *gtk_cell_renderer_combo_new(void);
GtkCellRenderer *gtk_cell_renderer_pixbuf_new(void);
GtkCellRenderer *gtk_cell_renderer_progress_new(void);
GtkCellRenderer *gtk_cell_renderer_spin_new(void);
GtkCellRenderer *gtk_cell_renderer_spinner_new(void);
GtkCellRenderer *gtk_cell_renderer_toggle_new(void);
void gtk_cell_renderer_get_alignment(GtkCellRenderer *cell, gfloat *xalign, gfloat *yalign);
void gtk_cell_renderer_get_padding(GtkCellRenderer *cell, gint *xpad, gint *ypad);
gboolean gtk_cell_renderer_get_visible(GtkCellRenderer *cell);
void gtk_cell_renderer_set_fixed_size(GtkCellRenderer *cell, gint width, gint height);
void gtk_cell_renderer_get_fixed_size(GtkCellRenderer *cell, gint *width, gint *height);
GtkSizeRequestMode gtk_cell_renderer_get_request_mode(GtkCellRenderer *cell);
void gtk_cell_renderer_get_preferred_width(GtkCellRenderer *cell, GtkWidget *widget, gint *minimum_size, gint *natural_size);
void gtk_cell_renderer_get_preferred_height(GtkCellRenderer *cell, GtkWidget *widget, gint *minimum_size, gint *natural_size);
void gtk_cell_renderer_get_preferred_width_for_height(GtkCellRenderer *cell, GtkWidget *widget, gint height, gint *minimum_width, gint *natural_width);
void gtk_cell_renderer_get_preferred_height_for_width(GtkCellRenderer *cell, GtkWidget *widget, gint width, gint *minimum_height, gint *natural_height);
void gtk_cell_renderer_get_preferred_size(GtkCellRenderer *cell, GtkWidget *widget, GtkRequisition *minimum_size, GtkRequisition *natural_size);
void gtk_cell_renderer_get_size(GtkCellRenderer *cell, GtkWidget *widget, const GdkRectangle *cell_area, gint *x_offset, gint *y_offset, gint *width, gint *height);
void gtk_cell_renderer_render(GtkCellRenderer *cell, cairo_t *cr, GtkWidget *widget, const GdkRectangle *background_area, const GdkRectangle *cell_area, guint flags);
gboolean gtk_cell_renderer_activate(GtkCellRenderer *cell, GdkEvent *event, GtkWidget *widget, const gchar *path, const GdkRectangle *background_area, const GdkRectangle *cell_area, guint flags);
GtkCellEditable *gtk_cell_renderer_start_editing(GtkCellRenderer *cell, GdkEvent *event, GtkWidget *widget, const gchar *path, const GdkRectangle *background_area, const GdkRectangle *cell_area, guint flags);
void gtk_cell_renderer_stop_editing(GtkCellRenderer *cell, gboolean cancelled);
void gtk_cell_renderer_set_sensitive(GtkCellRenderer *cell, gboolean sensitive);
gboolean gtk_cell_renderer_get_sensitive(GtkCellRenderer *cell);
GtkStateFlags gtk_cell_renderer_get_state(GtkCellRenderer *cell, GtkWidget *widget, GtkCellRendererState state);
gboolean gtk_cell_renderer_is_activatable(GtkCellRenderer *cell);
void gtk_cell_renderer_get_aligned_area(GtkCellRenderer *cell, GtkWidget *widget, GtkCellRendererState flags, const GdkRectangle *cell_area, GdkRectangle *aligned_area);
void gtk_cell_renderer_class_set_accessible_type(gpointer klass, GType type);
gboolean gtk_cell_renderer_toggle_get_active(GtkCellRenderer *toggle);
void gtk_cell_renderer_toggle_set_active(GtkCellRenderer *toggle, gboolean setting);
gboolean gtk_cell_renderer_toggle_get_radio(GtkCellRenderer *toggle);
void gtk_cell_renderer_toggle_set_radio(GtkCellRenderer *toggle, gboolean radio);
gboolean gtk_cell_renderer_toggle_get_activatable(GtkCellRenderer *toggle);
void gtk_cell_renderer_toggle_set_activatable(GtkCellRenderer *toggle, gboolean activatable);
void gtk_cell_renderer_text_set_fixed_height_from_font(gpointer renderer, gint number_of_rows);
GType gtk_cell_area_get_type(void);
GType gtk_cell_area_box_get_type(void);
GType gtk_cell_area_context_get_type(void);
GtkCellArea *gtk_cell_area_box_new(void);
gint gtk_cell_area_box_get_spacing(GtkCellArea *box);
void gtk_cell_area_box_set_spacing(GtkCellArea *box, gint spacing);
void gtk_cell_area_box_pack_start(GtkCellArea *box, GtkCellRenderer *renderer, gboolean expand, gboolean align, gboolean fixed);
void gtk_cell_area_box_pack_end(GtkCellArea *box, GtkCellRenderer *renderer, gboolean expand, gboolean align, gboolean fixed);
void gtk_cell_area_add(GtkCellArea *area, GtkCellRenderer *renderer);
void gtk_cell_area_add_with_properties(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *first_property_name, ...);
void gtk_cell_area_remove(GtkCellArea *area, GtkCellRenderer *renderer);
void gtk_cell_area_foreach(GtkCellArea *area, gpointer callback, gpointer callback_data);
void gtk_cell_area_foreach_alloc(GtkCellArea *area, GtkWidget *context, const GdkRectangle *cell_area, const GdkRectangle *background_area, gpointer callback, gpointer callback_data);
gboolean gtk_cell_area_has_renderer(GtkCellArea *area, GtkCellRenderer *renderer);
void gtk_cell_area_set_focus_cell(GtkCellArea *area, GtkCellRenderer *renderer);
GtkCellRenderer *gtk_cell_area_get_focus_cell(GtkCellArea *area);
void gtk_cell_area_add_focus_sibling(GtkCellArea *area, GtkCellRenderer *renderer, GtkCellRenderer *sibling);
void gtk_cell_area_remove_focus_sibling(GtkCellArea *area, GtkCellRenderer *renderer, GtkCellRenderer *sibling);
gboolean gtk_cell_area_is_focus_sibling(GtkCellArea *area, GtkCellRenderer *renderer, GtkCellRenderer *sibling);
GList *gtk_cell_area_get_focus_siblings(GtkCellArea *area, GtkCellRenderer *renderer);
GtkCellRenderer *gtk_cell_area_get_focus_from_sibling(GtkCellArea *area, GtkCellRenderer *renderer);
GtkCellEditable *gtk_cell_area_get_edit_widget(GtkCellArea *area);
GtkCellRenderer *gtk_cell_area_get_edited_cell(GtkCellArea *area);
const gchar *gtk_cell_area_get_current_path_string(GtkCellArea *area);
void gtk_cell_area_apply_attributes(GtkCellArea *area, GtkTreeModel *tree_model, GtkTreeIter *iter, gboolean is_expander, gboolean is_expanded);
void gtk_cell_area_stop_editing(GtkCellArea *area, gboolean cancelled);
void gtk_cell_area_attribute_connect(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *attribute, gint column);
void gtk_cell_area_attribute_disconnect(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *attribute);
gint gtk_cell_area_attribute_get_column(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *attribute);
gboolean gtk_cell_area_activate(GtkCellArea *area, GtkWidget *context, const GdkRectangle *cell_area, guint flags, gboolean edit_only);
gboolean gtk_cell_area_activate_cell(GtkCellArea *area, GtkWidget *widget, GtkCellRenderer *renderer, GdkEvent *event, const GdkRectangle *cell_area, guint flags);
void gtk_cell_area_cell_get_property(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *property_name, GValue *value);
void gtk_cell_area_cell_get_valist(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *first_property_name, va_list var_args);
void gtk_cell_area_cell_set_property(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *property_name, const GValue *value);
void gtk_cell_area_cell_set_valist(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *first_property_name, va_list var_args);
gpointer gtk_cell_area_class_find_cell_property(gpointer aclass, const gchar *property_name);
void gtk_cell_area_class_install_cell_property(gpointer aclass, guint property_id, gpointer pspec);
gpointer gtk_cell_area_class_list_cell_properties(gpointer aclass, guint *n_properties);
GtkCellArea *gtk_cell_area_context_get_area(GtkCellAreaContext *context);
void gtk_cell_area_get_cell_allocation(GtkCellArea *area, GtkWidget *context, GtkCellRenderer *renderer, const GdkRectangle *cell_area, GdkRectangle *allocation);
GtkCellRenderer *gtk_cell_area_get_cell_at_position(GtkCellArea *area, GtkWidget *context, const GdkRectangle *cell_area, gint x, gint y, GdkRectangle *alloc_area);
GtkSizeRequestMode gtk_cell_area_get_request_mode(GtkCellArea *area);
void gtk_cell_area_get_preferred_width(GtkCellArea *area, GtkWidget *context, gint *minimum_width, gint *natural_width);
void gtk_cell_area_get_preferred_height(GtkCellArea *area, GtkWidget *context, gint *minimum_height, gint *natural_height);
void gtk_cell_area_get_preferred_width_for_height(GtkCellArea *area, GtkWidget *context, gint height, gint *minimum_width, gint *natural_width);
void gtk_cell_area_get_preferred_height_for_width(GtkCellArea *area, GtkWidget *context, gint width, gint *minimum_height, gint *natural_height);
gboolean gtk_cell_area_is_activatable(GtkCellArea *area);
void gtk_cell_area_inner_cell_area(GtkCellArea *area, GtkWidget *widget, const GdkRectangle *cell_area, GdkRectangle *inner_area);
void gtk_cell_area_render(GtkCellArea *area, GtkWidget *context, cairo_t *cr, const GdkRectangle *background_area, const GdkRectangle *cell_area, guint flags, gboolean paint_focus);
void gtk_cell_area_request_renderer(GtkCellArea *area, GtkCellRenderer *renderer, GtkOrientation orientation, GtkWidget *widget, gint for_size, GtkRequisition *minimum_size);
GtkCellAreaContext *gtk_cell_area_create_context(GtkCellArea *area);
GtkCellAreaContext *gtk_cell_area_copy_context(GtkCellArea *area, GtkCellAreaContext *context);
void gtk_cell_area_context_allocate(GtkCellAreaContext *context, gint width, gint height);
void gtk_cell_area_context_get_allocation(GtkCellAreaContext *context, gint *width, gint *height);
void gtk_cell_area_context_get_preferred_width(GtkCellAreaContext *context, gint *minimum_width, gint *natural_width);
void gtk_cell_area_context_get_preferred_height(GtkCellAreaContext *context, gint *minimum_height, gint *natural_height);
void gtk_cell_area_context_get_preferred_height_for_width(GtkCellAreaContext *context, gint width, gint *minimum_height, gint *natural_height);
void gtk_cell_area_context_push_preferred_width(GtkCellAreaContext *context, gint minimum_width, gint natural_width);
void gtk_cell_area_context_push_preferred_height(GtkCellAreaContext *context, gint minimum_height, gint natural_height);
void gtk_cell_area_context_reset(GtkCellAreaContext *context);

/* Round 19: tool item / tooltip extras */
typedef struct _GtkToolItemGroup GtkToolItemGroup;
typedef struct _GtkToolPalette GtkToolPalette;
typedef struct _GtkTooltip GtkTooltip;
GType gtk_tool_item_get_type(void);
GType gtk_tool_button_get_type(void);
GType gtk_toggle_tool_button_get_type(void);
GType gtk_radio_tool_button_get_type(void);
GType gtk_menu_tool_button_get_type(void);
GType gtk_toolbar_get_type(void);
GType gtk_tool_shell_get_type(void);
GType gtk_tool_item_group_get_type(void);
GType gtk_tool_palette_get_type(void);
GType gtk_tooltip_get_type(void);
GtkWidget *gtk_tool_button_get_icon_widget(GtkToolButton *button);
GtkWidget *gtk_tool_button_get_label_widget(GtkToolButton *button);
void gtk_tool_button_set_label_widget(GtkToolButton *button, GtkWidget *label_widget);
gboolean gtk_tool_button_get_use_underline(GtkToolButton *button);
void gtk_radio_tool_button_set_arrow_tooltip_markup(GtkMenuToolButton *button, const gchar *markup);
void gtk_menu_tool_button_set_arrow_tooltip_markup(GtkMenuToolButton *button, const gchar *markup);
GtkToolItem *gtk_radio_tool_button_new_from_stock(gpointer group, const gchar *stock_id);
GtkToolItem *gtk_radio_tool_button_new_with_stock_from_widget(gpointer group, const gchar *stock_id);
gint gtk_tool_item_get_ellipsize_mode(GtkToolItem *tool_item);
gint gtk_tool_item_get_icon_size(GtkToolItem *tool_item);
GtkOrientation gtk_tool_item_get_orientation(GtkToolItem *tool_item);
GtkWidget *gtk_tool_item_get_proxy_menu_item(GtkToolItem *tool_item, const gchar *menu_item_id);
GtkReliefStyle gtk_tool_item_get_relief_style(GtkToolItem *tool_item);
gfloat gtk_tool_item_get_text_alignment(GtkToolItem *tool_item);
GtkOrientation gtk_tool_item_get_text_orientation(GtkToolItem *tool_item);
gpointer gtk_tool_item_get_text_size_group(GtkToolItem *tool_item);
GtkToolbarStyle gtk_tool_item_get_toolbar_style(GtkToolItem *tool_item);
gboolean gtk_tool_item_get_use_drag_window(GtkToolItem *tool_item);
void gtk_tool_item_set_use_drag_window(GtkToolItem *tool_item, gboolean use_drag_window);
gboolean gtk_tool_item_get_visible_horizontal(GtkToolItem *tool_item);
gboolean gtk_tool_item_get_visible_vertical(GtkToolItem *tool_item);
void gtk_tool_item_rebuild_menu(GtkToolItem *tool_item);
GtkWidget *gtk_tool_item_retrieve_proxy_menu_item(GtkToolItem *tool_item);
void gtk_tool_item_set_proxy_menu_item(GtkToolItem *tool_item, const gchar *menu_item_id, GtkWidget *menu_item);
void gtk_tool_item_toolbar_reconfigured(GtkToolItem *tool_item);
gint gtk_toolbar_get_item_index(GtkToolbar *toolbar, GtkToolItem *item);
gint gtk_toolbar_get_drop_index(GtkToolbar *toolbar, gint x, gint y);
GtkReliefStyle gtk_toolbar_get_relief_style(GtkToolbar *toolbar);
void gtk_toolbar_set_drop_highlight_item(GtkToolbar *toolbar, GtkToolItem *tool_item, gint index);
void gtk_toolbar_unset_icon_size(GtkToolbar *toolbar);
GtkIconSize gtk_toolbar_get_icon_size(GtkToolbar *toolbar);
GtkOrientation gtk_tool_shell_get_orientation(gpointer shell);
GtkToolbarStyle gtk_tool_shell_get_style(gpointer shell);
GtkIconSize gtk_tool_shell_get_icon_size(gpointer shell);
GtkReliefStyle gtk_tool_shell_get_relief_style(gpointer shell);
gfloat gtk_tool_shell_get_text_alignment(gpointer shell);
GtkOrientation gtk_tool_shell_get_text_orientation(gpointer shell);
gint gtk_tool_shell_get_ellipsize_mode(gpointer shell);
gpointer gtk_tool_shell_get_text_size_group(gpointer shell);
void gtk_tool_shell_rebuild_menu(gpointer shell);
GtkToolItemGroup *gtk_tool_item_group_new(const gchar *label);
gboolean gtk_tool_item_group_get_collapsed(GtkToolItemGroup *group);
void gtk_tool_item_group_set_collapsed(GtkToolItemGroup *group, gboolean collapsed);
gpointer gtk_tool_item_group_get_drop_item(GtkToolItemGroup *group, gint x, gint y);
gint gtk_tool_item_group_get_ellipsize(GtkToolItemGroup *group);
void gtk_tool_item_group_set_ellipsize(GtkToolItemGroup *group, gint ellipsize);
gint gtk_tool_item_group_get_header_relief(GtkToolItemGroup *group);
void gtk_tool_item_group_set_header_relief(GtkToolItemGroup *group, gint relief);
gint gtk_tool_item_group_get_item_position(GtkToolItemGroup *group, GtkToolItem *item);
void gtk_tool_item_group_set_item_position(GtkToolItemGroup *group, GtkToolItem *item, gint position);
void gtk_tool_item_group_insert(GtkToolItemGroup *group, GtkToolItem *item, gint position);
const gchar *gtk_tool_item_group_get_label(GtkToolItemGroup *group);
void gtk_tool_item_group_set_label(GtkToolItemGroup *group, const gchar *label);
GtkWidget *gtk_tool_item_group_get_label_widget(GtkToolItemGroup *group);
void gtk_tool_item_group_set_label_widget(GtkToolItemGroup *group, GtkWidget *label_widget);
guint gtk_tool_item_group_get_n_items(GtkToolItemGroup *group);
GtkToolItem *gtk_tool_item_group_get_nth_item(GtkToolItemGroup *group, guint index);
GtkWidget *gtk_tool_palette_new(void);
void gtk_tool_palette_add_drag_dest(GtkWidget *palette, GtkWidget *widget, gint flags, gint targets, gint actions);
GtkToolItem *gtk_tool_palette_get_drag_item(GtkWidget *palette, gpointer data);
const GtkTargetEntry *gtk_tool_palette_get_drag_target_group(void);
const GtkTargetEntry *gtk_tool_palette_get_drag_target_item(void);
GtkToolItemGroup *gtk_tool_palette_get_drop_group(GtkWidget *palette, gint x, gint y);
GtkToolItem *gtk_tool_palette_get_drop_item(GtkWidget *palette, gint x, gint y);
gboolean gtk_tool_palette_get_exclusive(GtkWidget *palette);
gboolean gtk_tool_palette_get_expand(GtkWidget *palette);
gint gtk_tool_palette_get_group_position(GtkWidget *palette, gpointer group);
GtkAdjustment *gtk_tool_palette_get_hadjustment(GtkWidget *palette);
GtkIconSize gtk_tool_palette_get_icon_size(GtkWidget *palette);
GtkToolbarStyle gtk_tool_palette_get_style(GtkWidget *palette);
GtkAdjustment *gtk_tool_palette_get_vadjustment(GtkWidget *palette);
void gtk_tool_palette_set_drag_source(GtkWidget *palette, gint flags, gint targets);
void gtk_tool_palette_set_exclusive(GtkWidget *palette, gboolean exclusive);
void gtk_tool_palette_set_expand(GtkWidget *palette, gboolean expand);
void gtk_tool_palette_set_group_position(GtkWidget *palette, gpointer group, gint position);
void gtk_tool_palette_set_icon_size(GtkWidget *palette, GtkIconSize icon_size);
void gtk_tool_palette_set_style(GtkWidget *palette, GtkToolbarStyle style);
void gtk_tool_palette_unset_icon_size(GtkWidget *palette);
void gtk_tool_palette_unset_style(GtkWidget *palette);
void gtk_tooltip_set_markup(GtkTooltip *tooltip, const gchar *markup);
void gtk_tooltip_set_text(GtkTooltip *tooltip, const gchar *text);
void gtk_tooltip_set_icon(GtkTooltip *tooltip, GdkPixbuf *pixbuf);
void gtk_tooltip_set_icon_from_gicon(GtkTooltip *tooltip, gpointer icon);
void gtk_tooltip_set_icon_from_icon_name(GtkTooltip *tooltip, const gchar *icon_name, GtkIconSize size);
void gtk_tooltip_set_icon_from_stock(GtkTooltip *tooltip, const gchar *stock_id, GtkIconSize size);
void gtk_tooltip_set_custom(GtkTooltip *tooltip, GtkWidget *custom_widget);
void gtk_tooltip_set_tip_area(GtkTooltip *tooltip, const GdkRectangle *rect);
void gtk_tooltip_trigger_tooltip_query(gpointer display);

/* Round 20: menu extras */
GType gtk_menu_get_type(void);
GType gtk_menu_bar_get_type(void);
GType gtk_menu_button_get_type(void);
GType gtk_menu_item_get_type(void);
GType gtk_check_menu_item_get_type(void);
GType gtk_radio_menu_item_get_type(void);
GType gtk_menu_shell_get_type(void);
void gtk_menu_attach(GtkMenu *menu, GtkWidget *child, guint left_attach, guint right_attach, guint top_attach, guint bottom_attach);
void gtk_menu_attach_to_widget(GtkMenu *menu, GtkWidget *attach_widget, gpointer detacher);
void gtk_menu_detach(GtkMenu *menu);
GtkAccelGroup *gtk_menu_get_accel_group(GtkMenu *menu);
const gchar *gtk_menu_get_accel_path(GtkMenu *menu);
void gtk_menu_set_accel_path(GtkMenu *menu, const gchar *accel_path);
gboolean gtk_menu_get_active(GtkMenu *menu);
GtkWidget *gtk_menu_get_for_attach_widget(GtkWidget *widget);
gpointer gtk_menu_get_monitor(GtkMenu *menu);
void gtk_menu_set_monitor(GtkMenu *menu, gint monitor_num);
gboolean gtk_menu_get_reserve_toggle_size(GtkMenu *menu);
void gtk_menu_set_reserve_toggle_size(GtkMenu *menu, gboolean reserve_toggle_size);
gboolean gtk_menu_get_tearoff_state(GtkMenu *menu);
void gtk_menu_set_tearoff_state(GtkMenu *menu, gboolean torn_off);
const gchar *gtk_menu_get_title(GtkMenu *menu);
void gtk_menu_set_title(GtkMenu *menu, const gchar *title);
void gtk_menu_place_on_monitor(GtkMenu *menu, gpointer monitor);
void gtk_menu_reposition(GtkMenu *menu);
void gtk_menu_set_screen(GtkMenu *menu, gpointer screen);
void gtk_menu_popup_at_rect(GtkMenu *menu, GdkWindow *window, const GdkRectangle *rect, gint rect_anchor_directions, gint menu_anchor_directions, gpointer trigger_event);
void gtk_menu_popup_for_device(GtkMenu *menu, gpointer device, GtkWidget *parent_menu_shell, GtkWidget *parent_menu_item, gpointer at_func, GtkWidget *data, gpointer destroy, guint button, guint32 activate_time);
gint gtk_menu_bar_get_pack_direction(GtkMenuBar *menubar);
gint gtk_menu_bar_get_child_pack_direction(GtkMenuBar *menubar);
GtkWidget *gtk_menu_button_get_align_widget(GtkMenuButton *menu_button);
void gtk_menu_button_set_align_widget(GtkMenuButton *menu_button, GtkWidget *align_widget);
gint gtk_menu_button_get_direction(GtkMenuButton *menu_button);
gpointer gtk_menu_button_get_menu_model(GtkMenuButton *menu_button);
gboolean gtk_menu_button_get_use_popover(GtkMenuButton *menu_button);
void gtk_menu_button_set_use_popover(GtkMenuButton *menu_button, gboolean use_popover);
const gchar *gtk_menu_item_get_accel_path(GtkMenuItem *menu_item);
void gtk_menu_item_set_accel_path(GtkMenuItem *menu_item, const gchar *accel_path);
gboolean gtk_menu_item_get_reserve_indicator(GtkMenuItem *menu_item);
gboolean gtk_menu_item_get_right_justified(GtkMenuItem *menu_item);
gboolean gtk_menu_item_get_use_underline(GtkMenuItem *menu_item);
void gtk_menu_item_toggle_size_request(GtkMenuItem *menu_item, gint *requisition);
void gtk_menu_item_toggle_size_allocate(GtkMenuItem *menu_item, gint allocation);
gboolean gtk_check_menu_item_get_inconsistent(GtkCheckMenuItem *check_menu_item);
GtkWidget *gtk_radio_menu_item_join_group(GtkRadioMenuItem *item, GtkRadioMenuItem *group);

/* Round 21: GtkWidget auxiliary API */
typedef struct _GtkAccessible GtkAccessible;
typedef struct _GdkFrameClock GdkFrameClock;
typedef gboolean (*GtkTickCallback)(GtkWidget *widget, GdkFrameClock *frame_clock, gpointer user_data);
GType gtk_accessible_get_type(void);
guint gtk_widget_add_tick_callback(GtkWidget *widget, GtkTickCallback callback, gpointer user_data, gpointer notify);
void gtk_widget_remove_tick_callback(GtkWidget *widget, guint id);
void gtk_widget_add_mnemonic_label(GtkWidget *widget, GtkWidget *label);
void gtk_widget_remove_mnemonic_label(GtkWidget *widget, GtkWidget *label);
GList *gtk_widget_list_mnemonic_labels(GtkWidget *widget);
GList *gtk_widget_list_accel_closures(GtkWidget *widget);
gboolean gtk_widget_remove_accelerator(GtkWidget *widget, GtkAccelGroup *accel_group, guint accel_key, gpointer accel_mods);
gboolean gtk_widget_compute_expand(GtkWidget *widget, GtkOrientation orientation);
gboolean gtk_widget_draw(GtkWidget *widget, cairo_t *cr);
GtkAccessible *gtk_widget_get_accessible(GtkWidget *widget);
gpointer gtk_widget_get_action_group(GtkWidget *widget, const gchar *prefix);
gpointer gtk_widget_get_font_options(GtkWidget *widget);
void gtk_widget_set_font_options(GtkWidget *widget, gpointer options);
GtkRequisition *gtk_widget_get_requisition(GtkWidget *widget);
GtkWidget *gtk_widget_get_template_child(GtkWidget *widget, GType widget_type, const gchar *name);
GtkAlign gtk_widget_get_valign_with_baseline(GtkWidget *widget);
void gtk_widget_init_template(GtkWidget *widget);
void gtk_widget_insert_action_group(GtkWidget *widget, const gchar *name, gpointer group);
gboolean gtk_widget_is_sensitive(GtkWidget *widget);
GList *gtk_widget_list_action_prefixes(GtkWidget *widget);
void gtk_widget_path_free(GtkWidgetPath *path);
cairo_region_t *gtk_widget_region_intersect(GtkWidget *widget, const cairo_region_t *region);
void gtk_widget_set_parent(GtkWidget *widget, GtkWidget *parent);
void gtk_widget_size_allocate_with_baseline(GtkWidget *widget, const GtkAllocation *allocation, gint baseline);
void gtk_widget_unparent(GtkWidget *widget);
void gtk_widget_reparent(GtkWidget *widget, GtkWidget *new_parent);
void gtk_widget_class_bind_template_callback_full(gpointer widget_class, const gchar *callback_name, gpointer callback_symbol);
void gtk_widget_class_bind_template_child_full(gpointer widget_class, const gchar *name, gboolean internal_child, gssize struct_offset);
gpointer gtk_widget_class_find_style_property(gpointer widget_class, GType property_type, const gchar *property_name);
const gchar *gtk_widget_class_get_css_name(gpointer widget_class);
void gtk_widget_class_install_style_property(gpointer widget_class, gpointer pspec);
void gtk_widget_class_install_style_property_parser(gpointer widget_class, gpointer pspec, gpointer parser);
gpointer gtk_widget_class_list_style_properties(gpointer widget_class, guint *n_properties);
void gtk_widget_class_set_accessible_role(gpointer widget_class, gint role);
void gtk_widget_class_set_accessible_type(gpointer widget_class, GType type);
void gtk_widget_class_set_connect_func(gpointer widget_class, gpointer connect_func, gpointer bind_scope, gpointer destroy_notify);
void gtk_widget_class_set_css_name(gpointer widget_class, const gchar *name);
void gtk_widget_class_set_template(gpointer widget_class, gpointer template_bytes);
void gtk_widget_class_set_template_from_resource(gpointer widget_class, const gchar *resource_name);
gboolean gtk_widget_device_is_shadowed(GtkWidget *widget, gpointer device);

/* Round 22: tree model / path / row reference / selection / column extras */
typedef guint GtkTreeModelFlags;
typedef gboolean (*GtkTreeSelectionFunc)(GtkTreeSelection *selection, GtkTreeModel *model, GtkTreePath *path, gboolean path_currently_selected, gpointer data);
typedef gboolean (*GtkTreeModelForeachFunc)(GtkTreeModel *model, GtkTreePath *path, GtkTreeIter *iter, gpointer data);
GType gtk_tree_model_get_type(void);
GType gtk_tree_path_get_type(void);
GType gtk_tree_row_reference_get_type(void);
GType gtk_tree_selection_get_type(void);
GType gtk_tree_view_column_get_type(void);
GtkTreeModelFlags gtk_tree_model_get_flags(GtkTreeModel *tree_model);
gboolean gtk_tree_model_get_iter_from_string(GtkTreeModel *tree_model, GtkTreeIter *iter, const gchar *path_string);
void gtk_tree_model_get_valist(GtkTreeModel *tree_model, GtkTreeIter *iter, va_list var_args);
gboolean gtk_tree_model_iter_parent(GtkTreeModel *tree_model, GtkTreeIter *iter, GtkTreeIter *child);
void gtk_tree_model_ref_node(GtkTreeModel *tree_model, GtkTreeIter *iter);
void gtk_tree_model_unref_node(GtkTreeModel *tree_model, GtkTreeIter *iter);
void gtk_tree_model_row_changed(GtkTreeModel *tree_model, GtkTreePath *path, GtkTreeIter *iter);
void gtk_tree_model_row_inserted(GtkTreeModel *tree_model, GtkTreePath *path, GtkTreeIter *iter);
void gtk_tree_model_row_has_child_toggled(GtkTreeModel *tree_model, GtkTreePath *path, GtkTreeIter *iter);
void gtk_tree_model_row_deleted(GtkTreeModel *tree_model, GtkTreePath *path);
void gtk_tree_model_rows_reordered(GtkTreeModel *tree_model, GtkTreePath *path, GtkTreeIter *iter, gint *new_order);
void gtk_tree_model_rows_reordered_with_length(GtkTreeModel *tree_model, GtkTreePath *path, GtkTreeIter *iter, gint *new_order, gint length);
void gtk_tree_model_foreach(GtkTreeModel *model, GtkTreeModelForeachFunc func, gpointer user_data);
GtkTreePath *gtk_tree_path_new_first(void);
GtkTreePath *gtk_tree_path_new_from_indicesv(gint *indices, gsize length);
void gtk_tree_path_append_index(GtkTreePath *path, gint index_);
void gtk_tree_path_prepend_index(GtkTreePath *path, gint index_);
gboolean gtk_tree_path_up(GtkTreePath *path);
void gtk_tree_path_down(GtkTreePath *path);
gboolean gtk_tree_path_is_ancestor(GtkTreePath *path, GtkTreePath *descendant);
gboolean gtk_tree_path_is_descendant(GtkTreePath *path, GtkTreePath *ancestor);
typedef struct _GtkTreeRowReference GtkTreeRowReference;
GtkTreeRowReference *gtk_tree_row_reference_new(GtkTreeModel *model, GtkTreePath *path);
GtkTreeRowReference *gtk_tree_row_reference_new_proxy(GObject *proxy, GtkTreeModel *model, GtkTreePath *path);
GtkTreeRowReference *gtk_tree_row_reference_copy(GtkTreeRowReference *reference);
void gtk_tree_row_reference_free(GtkTreeRowReference *reference);
gboolean gtk_tree_row_reference_valid(GtkTreeRowReference *reference);
GtkTreePath *gtk_tree_row_reference_get_path(GtkTreeRowReference *reference);
GtkTreeModel *gtk_tree_row_reference_get_model(GtkTreeRowReference *reference);
void gtk_tree_row_reference_inserted(GObject *proxy, GtkTreePath *path);
void gtk_tree_row_reference_deleted(GObject *proxy, GtkTreePath *path);
void gtk_tree_row_reference_reordered(GObject *proxy, GtkTreePath *path, GtkTreeIter *iter, gint *new_order);
GtkTreeView *gtk_tree_selection_get_tree_view(GtkTreeSelection *selection);
GtkTreeSelectionFunc gtk_tree_selection_get_select_function(GtkTreeSelection *selection);
void gtk_tree_selection_set_select_function(GtkTreeSelection *selection, gpointer func, gpointer data, gpointer destroy);
gpointer gtk_tree_selection_get_user_data(GtkTreeSelection *selection);
gboolean gtk_tree_selection_iter_is_selected(GtkTreeSelection *selection, GtkTreeIter *iter);
void gtk_tree_selection_select_range(GtkTreeSelection *selection, GtkTreePath *start_path, GtkTreePath *end_path);
void gtk_tree_selection_unselect_range(GtkTreeSelection *selection, GtkTreePath *start_path, GtkTreePath *end_path);
void gtk_tree_selection_selected_foreach(GtkTreeSelection *selection, gpointer func, gpointer data);
GtkTreeViewColumn *gtk_tree_view_column_new_with_area(GtkCellRenderer *area);
void gtk_tree_view_column_clear(GtkTreeViewColumn *column);
void gtk_tree_view_column_clicked(GtkTreeViewColumn *column);
void gtk_tree_view_column_focus_cell(GtkTreeViewColumn *column, GtkCellRenderer *cell);
gfloat gtk_tree_view_column_get_alignment(GtkTreeViewColumn *column);
GtkWidget *gtk_tree_view_column_get_button(GtkTreeViewColumn *column);
gboolean gtk_tree_view_column_get_clickable(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_fixed_width(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_max_width(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_min_width(GtkTreeViewColumn *column);
gboolean gtk_tree_view_column_get_reorderable(GtkTreeViewColumn *column);
gboolean gtk_tree_view_column_get_resizable(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_sizing(GtkTreeViewColumn *column);
gboolean gtk_tree_view_column_get_sort_indicator(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_sort_order(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_spacing(GtkTreeViewColumn *column);
GtkWidget *gtk_tree_view_column_get_tree_view(GtkTreeViewColumn *column);
gboolean gtk_tree_view_column_get_visible(GtkTreeViewColumn *column);
GtkWidget *gtk_tree_view_column_get_widget(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_width(GtkTreeViewColumn *column);
gint gtk_tree_view_column_get_x_offset(GtkTreeViewColumn *column);
void gtk_tree_view_column_queue_resize(GtkTreeViewColumn *column);
void gtk_tree_view_column_set_cell_data_func(GtkTreeViewColumn *column, GtkCellRenderer *cell, gpointer func, gpointer func_data, gpointer destroy);
void gtk_tree_view_column_set_reorderable(GtkTreeViewColumn *column, gboolean reorderable);
void gtk_tree_view_column_set_sort_indicator(GtkTreeViewColumn *column, gboolean setting);
void gtk_tree_view_column_set_sort_order(GtkTreeViewColumn *column, gint order);
void gtk_tree_view_column_set_widget(GtkTreeViewColumn *column, GtkWidget *widget);
void gtk_tree_view_column_cell_set_cell_data(GtkTreeViewColumn *tree_column, GtkTreeModel *model, GtkTreeIter *iter, gboolean is_expander, gboolean is_expanded);
gboolean gtk_tree_view_column_cell_is_visible(GtkTreeViewColumn *column);
void gtk_tree_view_column_cell_get_size(GtkTreeViewColumn *column, const GdkRectangle *cell_area, gint *x_offset, gint *y_offset, gint *width, gint *height);
gboolean gtk_tree_view_column_cell_get_position(GtkTreeViewColumn *column, GtkCellRenderer *cell_renderer, gint *x_offset, gint *width);

/* Round 23: file chooser / file filter extras */
typedef struct _GtkFileChooserNative GtkFileChooserNative;
typedef guint GtkFileFilterFlags;
#define GTK_FILE_FILTER_FILENAME (1 << 0)
#define GTK_FILE_FILTER_URI (1 << 1)
#define GTK_FILE_FILTER_DISPLAY_NAME (1 << 2)
#define GTK_FILE_FILTER_MIME_TYPE (1 << 3)
#define GTK_FILE_FILTER_CONTENTS (1 << 4)
typedef struct _GtkFileFilterInfo {
    GtkFileFilterFlags contains;
    const gchar *filename;
    const gchar *uri;
    const gchar *display_name;
    const gchar *mime_type;
    gpointer contents;
} GtkFileFilterInfo;
GType gtk_file_chooser_get_type(void);
GType gtk_file_chooser_dialog_get_type(void);
GType gtk_file_chooser_button_get_type(void);
GType gtk_file_chooser_widget_get_type(void);
GType gtk_file_chooser_native_get_type(void);
GType gtk_file_filter_get_type(void);
guint gtk_file_chooser_error_quark(void);
void gtk_file_chooser_add_choice(GtkFileChooser *chooser, const gchar *id, const gchar *label, const gchar **options, const gchar **option_labels);
void gtk_file_chooser_remove_choice(GtkFileChooser *chooser, const gchar *id);
gchar *gtk_file_chooser_get_choice(GtkFileChooser *chooser, const gchar *id);
void gtk_file_chooser_set_choice(GtkFileChooser *chooser, const gchar *id, const gchar *option);
gboolean gtk_file_chooser_add_shortcut_folder(GtkFileChooser *chooser, const gchar *folder, GError **error);
gboolean gtk_file_chooser_add_shortcut_folder_uri(GtkFileChooser *chooser, const gchar *uri, GError **error);
GSList *gtk_file_chooser_list_shortcut_folders(GtkFileChooser *chooser);
GSList *gtk_file_chooser_list_shortcut_folder_uris(GtkFileChooser *chooser);
gboolean gtk_file_chooser_remove_shortcut_folder(GtkFileChooser *chooser, const gchar *folder, GError **error);
gboolean gtk_file_chooser_remove_shortcut_folder_uri(GtkFileChooser *chooser, const gchar *uri, GError **error);
gboolean gtk_file_chooser_button_get_focus_on_click(GtkFileChooserButton *button);
void gtk_file_chooser_button_set_focus_on_click(GtkFileChooserButton *button, gboolean focus_on_click);
GtkFileChooserAction gtk_file_chooser_get_action(GtkFileChooser *chooser);
void gtk_file_chooser_set_action(GtkFileChooser *chooser, GtkFileChooserAction action);
gboolean gtk_file_chooser_get_create_folders(GtkFileChooser *chooser);
void gtk_file_chooser_set_create_folders(GtkFileChooser *chooser, gboolean create_folders);
gpointer gtk_file_chooser_get_current_folder_file(GtkFileChooser *chooser);
gboolean gtk_file_chooser_set_current_folder_file(GtkFileChooser *chooser, gpointer file, GError **error);
gchar *gtk_file_chooser_get_current_folder_uri(GtkFileChooser *chooser);
gboolean gtk_file_chooser_set_current_folder_uri(GtkFileChooser *chooser, const gchar *uri);
gboolean gtk_file_chooser_get_do_overwrite_confirmation(GtkFileChooser *chooser);
void gtk_file_chooser_set_do_overwrite_confirmation(GtkFileChooser *chooser, gboolean do_overwrite_confirmation);
GtkWidget *gtk_file_chooser_get_extra_widget(GtkFileChooser *chooser);
void gtk_file_chooser_set_extra_widget(GtkFileChooser *chooser, GtkWidget *extra_widget);
gpointer gtk_file_chooser_get_file(GtkFileChooser *chooser);
gboolean gtk_file_chooser_set_file(GtkFileChooser *chooser, gpointer file, GError **error);
GSList *gtk_file_chooser_get_files(GtkFileChooser *chooser);
gpointer gtk_file_chooser_get_preview_file(GtkFileChooser *chooser);
gchar *gtk_file_chooser_get_preview_filename(GtkFileChooser *chooser);
gchar *gtk_file_chooser_get_preview_uri(GtkFileChooser *chooser);
GtkWidget *gtk_file_chooser_get_preview_widget(GtkFileChooser *chooser);
void gtk_file_chooser_set_preview_widget(GtkFileChooser *chooser, GtkWidget *preview_widget);
gboolean gtk_file_chooser_get_preview_widget_active(GtkFileChooser *chooser);
void gtk_file_chooser_set_preview_widget_active(GtkFileChooser *chooser, gboolean active);
gboolean gtk_file_chooser_get_show_hidden(GtkFileChooser *chooser);
void gtk_file_chooser_set_show_hidden(GtkFileChooser *chooser, gboolean show_hidden);
gboolean gtk_file_chooser_get_use_preview_label(GtkFileChooser *chooser);
void gtk_file_chooser_set_use_preview_label(GtkFileChooser *chooser, gboolean use_label);
gchar *gtk_file_chooser_get_uri(GtkFileChooser *chooser);
GSList *gtk_file_chooser_get_uris(GtkFileChooser *chooser);
void gtk_file_chooser_set_uri(GtkFileChooser *chooser, const gchar *uri);
void gtk_file_chooser_select_all(GtkFileChooser *chooser);
void gtk_file_chooser_unselect_all(GtkFileChooser *chooser);
gboolean gtk_file_chooser_select_file(GtkFileChooser *chooser, gpointer file, GError **error);
void gtk_file_chooser_select_filename(GtkFileChooser *chooser, const gchar *filename);
void gtk_file_chooser_select_uri(GtkFileChooser *chooser, const gchar *uri);
void gtk_file_chooser_unselect_file(GtkFileChooser *chooser, gpointer file);
void gtk_file_chooser_unselect_filename(GtkFileChooser *chooser, const gchar *filename);
void gtk_file_chooser_unselect_uri(GtkFileChooser *chooser, const gchar *uri);
GSList *gtk_file_chooser_list_filters(GtkFileChooser *chooser);
void gtk_file_chooser_remove_filter(GtkFileChooser *chooser, GtkFileFilter *filter);
GtkWidget *gtk_file_chooser_widget_new(GtkFileChooserAction action);
GtkFileChooserNative *gtk_file_chooser_native_new(const gchar *title, GtkWindow *parent, GtkFileChooserAction action, const gchar *accept_label, const gchar *cancel_label);
const gchar *gtk_file_chooser_native_get_accept_label(GtkFileChooserNative *native);
void gtk_file_chooser_native_set_accept_label(GtkFileChooserNative *native, const gchar *accept_label);
const gchar *gtk_file_chooser_native_get_cancel_label(GtkFileChooserNative *native);
void gtk_file_chooser_native_set_cancel_label(GtkFileChooserNative *native, const gchar *cancel_label);
gboolean gtk_file_filter_filter(GtkFileFilter *filter, const GtkFileFilterInfo *filter_info);
GtkFileFilterFlags gtk_file_filter_get_needed(GtkFileFilter *filter);
void gtk_file_filter_add_custom(GtkFileFilter *filter, GtkFileFilterFlags needed, gpointer func, gpointer data, gpointer notify);
void gtk_file_filter_add_mime_type(GtkFileFilter *filter, const gchar *mime_type);
void gtk_file_filter_add_pixbuf_formats(GtkFileFilter *filter);
GtkFileFilter *gtk_file_filter_new_from_gvariant(gpointer variant);
gpointer gtk_file_filter_to_gvariant(GtkFileFilter *filter);

/* Round 24: GtkTreeStore */
GType gtk_tree_store_get_type(void);
GtkTreeStore *gtk_tree_store_new(gint n_columns, ...);
GtkTreeStore *gtk_tree_store_newv(gint n_columns, GType *types);
void gtk_tree_store_set_column_types(GtkTreeStore *tree_store, gint n_columns, GType *types);
void gtk_tree_store_set_value(GtkTreeStore *tree_store, GtkTreeIter *iter, gint column, GValue *value);
void gtk_tree_store_set(GtkTreeStore *tree_store, GtkTreeIter *iter, ...);
GtkTreeIter *gtk_tree_store_append(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent);
GtkTreeIter *gtk_tree_store_prepend(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent);
GtkTreeIter *gtk_tree_store_insert(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent, gint position);
GtkTreeIter *gtk_tree_store_insert_before(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent, GtkTreeIter *sibling);
GtkTreeIter *gtk_tree_store_insert_after(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent, GtkTreeIter *sibling);
GtkTreeIter *gtk_tree_store_insert_with_values(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent, gint position, ...);
GtkTreeIter *gtk_tree_store_insert_with_valuesv(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *parent, gint position, gint *columns, GValue *values, gint n_values);
gboolean gtk_tree_store_remove(GtkTreeStore *tree_store, GtkTreeIter *iter);
void gtk_tree_store_clear(GtkTreeStore *tree_store);
gboolean gtk_tree_store_iter_is_valid(GtkTreeStore *tree_store, GtkTreeIter *iter);
gboolean ok_tree_store_is(GtkTreeModel *model);
gboolean ok_ts_get_first(GtkTreeModel *model, GtkTreeIter *iter);
gboolean ok_ts_iter_next(GtkTreeModel *model, GtkTreeIter *iter);
gboolean ok_ts_iter_nth(GtkTreeModel *model, GtkTreeIter *iter, GtkTreeIter *parent, gint n);
gint ok_ts_n_children(GtkTreeModel *model, GtkTreeIter *iter);
gboolean ok_ts_has_child(GtkTreeModel *model, GtkTreeIter *iter);
gboolean ok_ts_parent(GtkTreeModel *model, GtkTreeIter *iter, GtkTreeIter *child);
void ok_ts_get_value(GtkTreeModel *model, GtkTreeIter *iter, gint column, GValue *value);
gboolean ok_ts_get_iter(GtkTreeModel *model, GtkTreeIter *iter, GtkTreePath *path);
GtkTreePath *ok_ts_get_path(GtkTreeModel *model, GtkTreeIter *iter);
gboolean ok_ts_iter_valid(GtkTreeModel *model, GtkTreeIter *iter);

/* Round 25: accelerators */
typedef struct _GtkAccelLabel GtkAccelLabel;
typedef struct _GClosure GClosure;
typedef struct _GtkAccelKey { guint accel_key; GdkModifierType accel_mods; guint accel_flags; } GtkAccelKey;
typedef gboolean (*GtkAccelGroupActivate)(GtkAccelGroup *accel_group, GObject *acceleratable, guint keyval, GdkModifierType modifier);
typedef gboolean (*GtkAccelGroupFindFunc)(GtkAccelKey *key, GClosure *closure, gpointer data);
typedef struct _GtkAccelGroupEntry { GtkAccelKey key; GClosure *closure; GQuark accel_path_quark; } GtkAccelGroupEntry;
typedef void (*GtkAccelMapForeach)(gpointer data, const gchar *accel_path, guint accel_key, GdkModifierType accel_mods, gboolean changed);
#ifndef GDK_MOD2_MASK
#define GDK_MOD2_MASK (1 << 4)
#endif
GType gtk_accel_group_get_type(void);
GType gtk_accel_label_get_type(void);
GType gtk_accel_map_get_type(void);
gboolean gtk_accel_group_get_is_locked(GtkAccelGroup *accel_group);
GdkModifierType gtk_accel_group_get_modifier_mask(GtkAccelGroup *accel_group);
void gtk_accel_group_lock(GtkAccelGroup *accel_group);
void gtk_accel_group_unlock(GtkAccelGroup *accel_group);
void gtk_accel_group_connect(GtkAccelGroup *accel_group, guint accel_key, GdkModifierType accel_mods, guint accel_flags, GClosure *closure);
void gtk_accel_group_connect_by_path(GtkAccelGroup *accel_group, const gchar *accel_path, GClosure *closure);
gboolean gtk_accel_group_disconnect(GtkAccelGroup *accel_group, GClosure *closure);
gboolean gtk_accel_group_disconnect_key(GtkAccelGroup *accel_group, guint accel_key, GdkModifierType accel_mods);
GtkAccelGroup *gtk_accel_group_from_accel_closure(GClosure *closure);
GtkAccelKey *gtk_accel_group_find(GtkAccelGroup *accel_group, GtkAccelGroupFindFunc find_func, gpointer data);
GtkAccelGroupEntry *gtk_accel_group_query(GtkAccelGroup *accel_group, guint accel_key, GdkModifierType accel_mods, guint *n_entries);
gboolean gtk_accel_groups_activate(GObject *object, guint accel_key, GdkModifierType accel_mods);
GSList *gtk_accel_groups_from_object(GObject *object);
gboolean gtk_accel_group_activate(GtkAccelGroup *accel_group, GQuark quark, GObject *acceleratable, guint keyval, GdkModifierType modifier);
void gtk_accelerator_parse(const gchar *accelerator, guint *accelerator_key, GdkModifierType *accelerator_mods);
void gtk_accelerator_parse_with_keycode(const gchar *accelerator, GdkDisplay *display, guint *accelerator_key, guint **accelerator_codes, GdkModifierType *accelerator_mods);
gchar *gtk_accelerator_name(guint accelerator_key, GdkModifierType accelerator_mods);
gchar *gtk_accelerator_name_with_keycode(GdkDisplay *display, guint accelerator_key, guint keycode, GdkModifierType accelerator_mods);
gchar *gtk_accelerator_get_label(guint accelerator_key, GdkModifierType accelerator_mods);
gchar *gtk_accelerator_get_label_with_keycode(GdkDisplay *display, guint accelerator_key, guint keycode, GdkModifierType accelerator_mods);
gboolean gtk_accelerator_valid(guint keyval, GdkModifierType modifiers);
void gtk_accelerator_set_default_mod_mask(GdkModifierType default_mod_mask);
GdkModifierType gtk_accelerator_get_default_mod_mask(void);
void gtk_accel_map_add_entry(const gchar *accel_path, guint accel_key, GdkModifierType accel_mods);
gboolean gtk_accel_map_change_entry(const gchar *accel_path, guint accel_key, GdkModifierType accel_mods, gboolean replace);
gboolean gtk_accel_map_lookup_entry(const gchar *accel_path, GtkAccelKey *key);
void gtk_accel_map_lock_path(const gchar *accel_path);
void gtk_accel_map_unlock_path(const gchar *accel_path);
void gtk_accel_map_load(const gchar *file_name);
void gtk_accel_map_load_fd(gint fd);
void gtk_accel_map_load_scanner(gpointer scanner);
void gtk_accel_map_save(const gchar *file_name);
void gtk_accel_map_save_fd(gint fd);
void gtk_accel_map_add_filter(const gchar *filter_pattern);
void gtk_accel_map_foreach(gpointer data, GtkAccelMapForeach foreach_func);
void gtk_accel_map_foreach_unfiltered(gpointer data, GtkAccelMapForeach foreach_func);
gpointer gtk_accel_map_get(void);
GtkWidget *gtk_accel_label_new(const gchar *string);
gboolean gtk_accel_label_get_accel_width(GtkAccelLabel *accel_label);
void gtk_accel_label_set_accel(GtkAccelLabel *accel_label, guint accelerator_key, GdkModifierType accelerator_mods);
GtkWidget *gtk_accel_label_get_accel_widget(GtkAccelLabel *accel_label);
void gtk_accel_label_set_accel_widget(GtkAccelLabel *accel_label, GtkWidget *accel_widget);
void gtk_accel_label_set_accel_closure(GtkAccelLabel *accel_label, GClosure *accel_closure);
guint gtk_accel_label_get_accel(GtkAccelLabel *accel_label, GdkModifierType *accelerator_mods);
void gtk_accel_label_refetch(GtkAccelLabel *accel_label);

/* Round 26: container helpers */
typedef struct _GtkContainerClass GtkContainerClass;
typedef enum { GTK_RESIZE_PARENT, GTK_RESIZE_QUEUE, GTK_RESIZE_IMMEDIATE } GtkResizeMode;
typedef struct _GtkWidgetClass GtkWidgetClass;
typedef void (*GtkCallback)(GtkWidget *widget, gpointer data);
GType gtk_container_get_type(void);
void gtk_container_add_with_properties(GtkContainer *container, GtkWidget *widget, const gchar *first_prop_name, ...);
GtkWidget *gtk_container_get_focus_child(GtkContainer *container);
void gtk_container_set_focus_child(GtkContainer *container, GtkWidget *child);
GList *gtk_container_get_focus_chain(GtkContainer *container);
void gtk_container_set_focus_chain(GtkContainer *container, GList *focusable_widgets);
void gtk_container_unset_focus_chain(GtkContainer *container);
GtkAdjustment *gtk_container_get_focus_hadjustment(GtkContainer *container);
void gtk_container_set_focus_hadjustment(GtkContainer *container, GtkAdjustment *adjustment);
GtkAdjustment *gtk_container_get_focus_vadjustment(GtkContainer *container);
void gtk_container_set_focus_vadjustment(GtkContainer *container, GtkAdjustment *adjustment);
GtkResizeMode gtk_container_get_resize_mode(GtkContainer *container);
void gtk_container_set_resize_mode(GtkContainer *container, GtkResizeMode resize_mode);
void gtk_container_set_reallocate_redraws(GtkContainer *container, gboolean needs_redraws);
void gtk_container_resize_children(GtkContainer *container);
GtkWidgetPath *gtk_container_get_path_for_child(GtkContainer *container, GtkWidget *child);
void gtk_container_forall(GtkContainer *container, GtkCallback callback, gpointer callback_data);
gboolean gtk_container_propagate_draw(GtkContainer *container, GtkWidget *child, gpointer cr);
GType gtk_container_child_type(GtkContainer *container);
GList *gtk_container_class_list_child_properties(gpointer klass, guint *n_properties);
gpointer gtk_container_class_find_child_property(gpointer klass, const gchar *property_name);
void gtk_container_class_install_child_property(gpointer klass, guint property_id, gpointer pspec);
void gtk_container_class_install_child_properties(gpointer klass, guint n_pspecs, gpointer pspecs);
void gtk_container_class_handle_border_width(gpointer klass);
void gtk_container_child_set(GtkContainer *container, GtkWidget *child, const gchar *first_property_name, ...);
void gtk_container_child_get(GtkContainer *container, GtkWidget *child, const gchar *first_property_name, ...);
void gtk_container_child_set_property(GtkContainer *container, GtkWidget *child, const gchar *property_name, const GValue *value);
void gtk_container_child_get_property(GtkContainer *container, GtkWidget *child, const gchar *property_name, GValue *value);
void gtk_container_child_set_valist(GtkContainer *container, GtkWidget *child, const gchar *first_property_name, va_list var_args);
void gtk_container_child_get_valist(GtkContainer *container, GtkWidget *child, const gchar *first_property_name, va_list var_args);
void gtk_container_child_notify(GtkContainer *container, GtkWidget *child, const gchar *child_property);
void gtk_container_child_notify_by_pspec(GtkContainer *container, GtkWidget *child, gpointer pspec);

/* Round 27: entry buffer / completion extras */
typedef struct _GtkEntryBuffer GtkEntryBuffer;
GType gtk_entry_buffer_get_type(void);
GtkEntryBuffer *gtk_entry_buffer_new(const gchar *initial_text, gint n_initial_chars);
const gchar *gtk_entry_buffer_get_text(GtkEntryBuffer *buffer);
void gtk_entry_buffer_set_text(GtkEntryBuffer *buffer, const gchar *chars, gint n_chars);
gsize gtk_entry_buffer_get_bytes(GtkEntryBuffer *buffer);
guint gtk_entry_buffer_get_length(GtkEntryBuffer *buffer);
gint gtk_entry_buffer_get_max_length(GtkEntryBuffer *buffer);
void gtk_entry_buffer_set_max_length(GtkEntryBuffer *buffer, gint max_length);
guint gtk_entry_buffer_insert_text(GtkEntryBuffer *buffer, guint position, const gchar *chars, gint n_chars);
guint gtk_entry_buffer_delete_text(GtkEntryBuffer *buffer, guint position, gint n_chars);
void gtk_entry_buffer_emit_inserted_text(GtkEntryBuffer *buffer, guint position, const gchar *chars, guint n_chars);
void gtk_entry_buffer_emit_deleted_text(GtkEntryBuffer *buffer, guint position, guint n_chars);
GType gtk_entry_completion_get_type(void);
GtkEntryCompletion *gtk_entry_completion_new_with_area(GtkCellArea *area);
GtkWidget *gtk_entry_completion_get_entry(GtkEntryCompletion *completion);
void gtk_entry_completion_set_inline_selection(GtkEntryCompletion *completion, gboolean inline_selection);
gboolean gtk_entry_completion_get_inline_selection(GtkEntryCompletion *completion);
void gtk_entry_completion_set_popup_single_match(GtkEntryCompletion *completion, gboolean popup_single_match);
gboolean gtk_entry_completion_get_popup_single_match(GtkEntryCompletion *completion);
void gtk_entry_completion_set_match_func(GtkEntryCompletion *completion, gpointer func, gpointer func_data, gpointer func_notify);
const gchar *gtk_entry_completion_get_completion_prefix(GtkEntryCompletion *completion);
void gtk_entry_completion_complete(GtkEntryCompletion *completion);
gchar *gtk_entry_completion_compute_prefix(GtkEntryCompletion *completion, const gchar *key);
void gtk_entry_completion_insert_action_text(GtkEntryCompletion *completion, gint index_, const gchar *text);
void gtk_entry_completion_insert_action_markup(GtkEntryCompletion *completion, gint index_, const gchar *markup);
void gtk_entry_completion_delete_action(GtkEntryCompletion *completion, gint index_);
void gtk_entry_completion_insert_prefix(GtkEntryCompletion *completion);
void gtk_entry_set_icon_tooltip_markup(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *tooltip);

/* Round 28: GtkNotebook extras */
GType gtk_notebook_get_type(void);
gint gtk_notebook_insert_page(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, gint position);
gint gtk_notebook_append_page_menu(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, GtkWidget *menu_label);
gint gtk_notebook_prepend_page_menu(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, GtkWidget *menu_label);
gint gtk_notebook_insert_page_menu(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, GtkWidget *menu_label, gint position);
void gtk_notebook_detach_tab(GtkNotebook *notebook, GtkWidget *child);
GtkWidget *gtk_notebook_get_tab_label(GtkNotebook *notebook, GtkWidget *child);
void gtk_notebook_set_tab_label(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label);
const gchar *gtk_notebook_get_tab_label_text(GtkNotebook *notebook, GtkWidget *child);
GtkWidget *gtk_notebook_get_menu_label(GtkNotebook *notebook, GtkWidget *child);
void gtk_notebook_set_menu_label(GtkNotebook *notebook, GtkWidget *child, GtkWidget *menu_label);
const gchar *gtk_notebook_get_menu_label_text(GtkNotebook *notebook, GtkWidget *child);
void gtk_notebook_set_menu_label_text(GtkNotebook *notebook, GtkWidget *child, const gchar *menu_text);
gboolean gtk_notebook_get_scrollable(GtkNotebook *notebook);
gboolean gtk_notebook_get_show_border(GtkNotebook *notebook);
gboolean gtk_notebook_get_show_tabs(GtkNotebook *notebook);
GtkPositionType gtk_notebook_get_tab_pos(GtkNotebook *notebook);
gboolean gtk_notebook_get_tab_detachable(GtkNotebook *notebook, GtkWidget *child);
void gtk_notebook_set_tab_detachable(GtkNotebook *notebook, GtkWidget *child, gboolean detachable);
gboolean gtk_notebook_get_tab_reorderable(GtkNotebook *notebook, GtkWidget *child);
void gtk_notebook_set_tab_reorderable(GtkNotebook *notebook, GtkWidget *child, gboolean reorderable);
gint gtk_notebook_get_tab_hborder(GtkNotebook *notebook);
gint gtk_notebook_get_tab_vborder(GtkNotebook *notebook);
void gtk_notebook_set_group_name(GtkNotebook *notebook, const gchar *group_name);
const gchar *gtk_notebook_get_group_name(GtkNotebook *notebook);
GtkWidget *gtk_notebook_get_action_widget(GtkNotebook *notebook, GtkPackType pack_type);
void gtk_notebook_set_action_widget(GtkNotebook *notebook, GtkWidget *widget, GtkPackType pack_type);
gboolean gtk_notebook_reorder_child(GtkNotebook *notebook, GtkWidget *child, gint position);
void gtk_notebook_popup_enable(GtkNotebook *notebook);
void gtk_notebook_popup_disable(GtkNotebook *notebook);

/* Round 29: GtkScrolledWindow extras */
typedef enum { GTK_CORNER_TOP_LEFT, GTK_CORNER_TOP_RIGHT, GTK_CORNER_BOTTOM_LEFT, GTK_CORNER_BOTTOM_RIGHT } GtkCornerType;
GType gtk_scrolled_window_get_type(void);
void gtk_scrolled_window_add_with_viewport(GtkScrolledWindow *scrolled_window, GtkWidget *child);
void gtk_scrolled_window_get_policy(GtkScrolledWindow *scrolled_window, GtkPolicyType *hscrollbar_policy, GtkPolicyType *vscrollbar_policy);
GtkShadowType gtk_scrolled_window_get_shadow_type(GtkScrolledWindow *scrolled_window);
gint gtk_scrolled_window_get_min_content_height(GtkScrolledWindow *scrolled_window);
gint gtk_scrolled_window_get_min_content_width(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_max_content_height(GtkScrolledWindow *scrolled_window, gint height);
gint gtk_scrolled_window_get_max_content_height(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_max_content_width(GtkScrolledWindow *scrolled_window, gint width);
gint gtk_scrolled_window_get_max_content_width(GtkScrolledWindow *scrolled_window);
GtkAdjustment *gtk_scrolled_window_get_hadjustment(GtkScrolledWindow *scrolled_window);
GtkAdjustment *gtk_scrolled_window_get_vadjustment(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_hadjustment(GtkScrolledWindow *scrolled_window, GtkAdjustment *hadjustment);
void gtk_scrolled_window_set_vadjustment(GtkScrolledWindow *scrolled_window, GtkAdjustment *vadjustment);
GtkWidget *gtk_scrolled_window_get_hscrollbar(GtkScrolledWindow *scrolled_window);
GtkWidget *gtk_scrolled_window_get_vscrollbar(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_placement(GtkScrolledWindow *scrolled_window, GtkCornerType window_placement);
void gtk_scrolled_window_unset_placement(GtkScrolledWindow *scrolled_window);
GtkCornerType gtk_scrolled_window_get_placement(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_kinetic_scrolling(GtkScrolledWindow *scrolled_window, gboolean kinetic_scrolling);
gboolean gtk_scrolled_window_get_kinetic_scrolling(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_overlay_scrolling(GtkScrolledWindow *scrolled_window, gboolean overlay_scrolling);
gboolean gtk_scrolled_window_get_overlay_scrolling(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_capture_button_press(GtkScrolledWindow *scrolled_window, gboolean capture_button_press);
gboolean gtk_scrolled_window_get_capture_button_press(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_propagate_natural_height(GtkScrolledWindow *scrolled_window, gboolean propagate);
gboolean gtk_scrolled_window_get_propagate_natural_height(GtkScrolledWindow *scrolled_window);
void gtk_scrolled_window_set_propagate_natural_width(GtkScrolledWindow *scrolled_window, gboolean propagate);
gboolean gtk_scrolled_window_get_propagate_natural_width(GtkScrolledWindow *scrolled_window);

/* Round 30: GtkAssistant */
typedef struct _GtkAssistant GtkAssistant;
typedef enum { GTK_ASSISTANT_PAGE_CONTENT, GTK_ASSISTANT_PAGE_INTRO, GTK_ASSISTANT_PAGE_CONFIRM, GTK_ASSISTANT_PAGE_SUMMARY, GTK_ASSISTANT_PAGE_PROGRESS, GTK_ASSISTANT_PAGE_CUSTOM } GtkAssistantPageType;
typedef gint (*GtkAssistantPageFunc)(gint current_page, gpointer data);
GType gtk_assistant_get_type(void);
GtkWidget *gtk_assistant_new(void);
gint gtk_assistant_append_page(GtkAssistant *assistant, GtkWidget *page);
gint gtk_assistant_prepend_page(GtkAssistant *assistant, GtkWidget *page);
gint gtk_assistant_insert_page(GtkAssistant *assistant, GtkWidget *page, gint position);
void gtk_assistant_remove_page(GtkAssistant *assistant, gint page_num);
gint gtk_assistant_get_n_pages(GtkAssistant *assistant);
GtkWidget *gtk_assistant_get_nth_page(GtkAssistant *assistant, gint page_num);
gint gtk_assistant_get_current_page(GtkAssistant *assistant);
void gtk_assistant_set_current_page(GtkAssistant *assistant, gint page_num);
void gtk_assistant_next_page(GtkAssistant *assistant);
void gtk_assistant_previous_page(GtkAssistant *assistant);
gboolean gtk_assistant_get_page_complete(GtkAssistant *assistant, GtkWidget *page);
void gtk_assistant_set_page_complete(GtkAssistant *assistant, GtkWidget *page, gboolean complete);
gboolean gtk_assistant_get_page_has_padding(GtkAssistant *assistant, GtkWidget *page);
void gtk_assistant_set_page_has_padding(GtkAssistant *assistant, GtkWidget *page, gboolean has_padding);
const gchar *gtk_assistant_get_page_title(GtkAssistant *assistant, GtkWidget *page);
void gtk_assistant_set_page_title(GtkAssistant *assistant, GtkWidget *page, const gchar *title);
GtkAssistantPageType gtk_assistant_get_page_type(GtkAssistant *assistant, GtkWidget *page);
void gtk_assistant_set_page_type(GtkAssistant *assistant, GtkWidget *page, GtkAssistantPageType type);
GdkPixbuf *gtk_assistant_get_page_header_image(GtkAssistant *assistant, GtkWidget *page);
void gtk_assistant_set_page_header_image(GtkAssistant *assistant, GtkWidget *page, GdkPixbuf *pixbuf);
GdkPixbuf *gtk_assistant_get_page_side_image(GtkAssistant *assistant, GtkWidget *page);
void gtk_assistant_set_page_side_image(GtkAssistant *assistant, GtkWidget *page, GdkPixbuf *pixbuf);
void gtk_assistant_add_action_widget(GtkAssistant *assistant, GtkWidget *child);
void gtk_assistant_remove_action_widget(GtkAssistant *assistant, GtkWidget *child);
void gtk_assistant_set_forward_page_func(GtkAssistant *assistant, GtkAssistantPageFunc page_func, gpointer data, gpointer destroy);
void gtk_assistant_update_buttons_state(GtkAssistant *assistant);
void gtk_assistant_commit(GtkAssistant *assistant);

/* Round 31: GtkFontChooser / GtkPaperSize extras */
typedef struct _GtkFontChooser GtkFontChooser;
typedef enum { GTK_FONT_CHOOSER_LEVEL_FAMILY = 1 << 0, GTK_FONT_CHOOSER_LEVEL_STYLE = 1 << 1, GTK_FONT_CHOOSER_LEVEL_SIZE = 1 << 2, GTK_FONT_CHOOSER_LEVEL_VARIATIONS = 1 << 3, GTK_FONT_CHOOSER_LEVEL_FEATURES = 1 << 4, GTK_FONT_CHOOSER_LEVEL_ALL = (1 << 5) - 1 } GtkFontChooserLevel;
GType gtk_font_chooser_get_type(void);
GType gtk_font_button_get_type(void);
GType gtk_font_chooser_widget_get_type(void);
GType gtk_font_chooser_dialog_get_type(void);
GtkWidget *gtk_font_chooser_widget_new(void);
GtkWidget *gtk_font_chooser_dialog_new(const gchar *title, GtkWindow *parent);
gchar *gtk_font_chooser_get_font(GtkFontChooser *chooser);
void gtk_font_chooser_set_font(GtkFontChooser *chooser, const gchar *fontname);
PangoFontDescription *gtk_font_chooser_get_font_desc(GtkFontChooser *chooser);
void gtk_font_chooser_set_font_desc(GtkFontChooser *chooser, const PangoFontDescription *desc);
gchar *gtk_font_chooser_get_font_family(GtkFontChooser *chooser);
gchar *gtk_font_chooser_get_font_face(GtkFontChooser *chooser);
gchar *gtk_font_chooser_get_font_features(GtkFontChooser *chooser);
gint gtk_font_chooser_get_font_size(GtkFontChooser *chooser);
PangoFontMap *gtk_font_chooser_get_font_map(GtkFontChooser *chooser);
void gtk_font_chooser_set_font_map(GtkFontChooser *chooser, PangoFontMap *font_map);
gchar *gtk_font_chooser_get_language(GtkFontChooser *chooser);
void gtk_font_chooser_set_language(GtkFontChooser *chooser, const gchar *language);
gint gtk_font_chooser_get_level(GtkFontChooser *chooser);
void gtk_font_chooser_set_level(GtkFontChooser *chooser, GtkFontChooserLevel level);
gchar *gtk_font_chooser_get_preview_text(GtkFontChooser *chooser);
void gtk_font_chooser_set_preview_text(GtkFontChooser *chooser, const gchar *text);
gboolean gtk_font_chooser_get_show_preview_entry(GtkFontChooser *chooser);
void gtk_font_chooser_set_show_preview_entry(GtkFontChooser *chooser, gboolean show_preview_entry);
void gtk_font_chooser_set_filter_func(GtkFontChooser *chooser, gpointer filter, gpointer user_data, gpointer destroy);
GType gtk_paper_size_get_type(void);
GtkPaperSize *gtk_paper_size_new(const gchar *name);
GtkPaperSize *gtk_paper_size_new_custom(const gchar *name, const gchar *display_name, gdouble width, gdouble height, GtkUnit unit);
GtkPaperSize *gtk_paper_size_new_from_ppd(const gchar *ppd_name, const gchar *ppd_display_name, gdouble width, gdouble height);
GtkPaperSize *gtk_paper_size_new_from_ipp(const gchar *ipp_name, gdouble width, gdouble height);
GtkPaperSize *gtk_paper_size_new_from_key_file(gpointer key_file, const gchar *group_name, GError **error);
GtkPaperSize *gtk_paper_size_new_from_gvariant(gpointer variant);
GtkPaperSize *gtk_paper_size_copy(GtkPaperSize *src);
void gtk_paper_size_free(GtkPaperSize *size);
gchar *gtk_paper_size_get_name(GtkPaperSize *size);
gchar *gtk_paper_size_get_display_name(GtkPaperSize *size);
gchar *gtk_paper_size_get_ppd_name(GtkPaperSize *size);
gdouble gtk_paper_size_get_width(GtkPaperSize *size, GtkUnit unit);
gdouble gtk_paper_size_get_height(GtkPaperSize *size, GtkUnit unit);
gboolean gtk_paper_size_is_custom(GtkPaperSize *size);
gboolean gtk_paper_size_is_ipp(GtkPaperSize *size);
void gtk_paper_size_set_size(GtkPaperSize *size, gdouble width, gdouble height, GtkUnit unit);
gdouble gtk_paper_size_get_default_top_margin(GtkPaperSize *size, GtkUnit unit);
gdouble gtk_paper_size_get_default_bottom_margin(GtkPaperSize *size, GtkUnit unit);
gdouble gtk_paper_size_get_default_left_margin(GtkPaperSize *size, GtkUnit unit);
gdouble gtk_paper_size_get_default_right_margin(GtkPaperSize *size, GtkUnit unit);
const gchar *gtk_paper_size_get_default(void);
gboolean gtk_paper_size_is_equal(GtkPaperSize *size1, GtkPaperSize *size2);
GList *gtk_paper_size_get_paper_sizes(gboolean include_custom);
gboolean gtk_paper_size_to_key_file(GtkPaperSize *size, gpointer file, const gchar *group_name);
gpointer gtk_paper_size_to_gvariant(GtkPaperSize *size);

/* Round 32: drag and drop */
typedef struct _GdkDragContext GdkDragContext;
typedef guint GdkDragAction;
typedef enum { GTK_DEST_DEFAULT_MOTION = 1 << 0, GTK_DEST_DEFAULT_HIGHLIGHT = 1 << 1, GTK_DEST_DEFAULT_DROP = 1 << 2, GTK_DEST_DEFAULT_ALL = 0x07 } GtkDestDefaults;
typedef enum { GTK_DRAG_RESULT_SUCCESS, GTK_DRAG_RESULT_NO_TARGET, GTK_DRAG_RESULT_USER_CANCELLED, GTK_DRAG_RESULT_TIMEOUT_EXPIRED, GTK_DRAG_RESULT_GRAB_BROKEN, GTK_DRAG_RESULT_ERROR } GtkDragResult;
#ifndef GDK_ACTION_DEFAULT
#define GDK_ACTION_DEFAULT (1 << 0)
#define GDK_ACTION_COPY (1 << 1)
#define GDK_ACTION_MOVE (1 << 2)
#define GDK_ACTION_LINK (1 << 3)
#define GDK_ACTION_PRIVATE (1 << 4)
#define GDK_ACTION_ASK (1 << 5)
#endif
void gtk_drag_source_set(GtkWidget *widget, GdkModifierType start_button_mask, const GtkTargetEntry *targets, gint n_targets, GdkDragAction actions);
void gtk_drag_source_set_target_list(GtkWidget *widget, GtkTargetList *target_list);
GtkTargetList *gtk_drag_source_get_target_list(GtkWidget *widget);
void gtk_drag_source_add_text_targets(GtkWidget *widget);
void gtk_drag_source_add_image_targets(GtkWidget *widget);
void gtk_drag_source_add_uri_targets(GtkWidget *widget);
void gtk_drag_source_unset(GtkWidget *widget);
void gtk_drag_source_set_icon_pixbuf(GtkWidget *widget, GdkPixbuf *pixbuf);
void gtk_drag_source_set_icon_stock(GtkWidget *widget, const gchar *stock_id);
void gtk_drag_source_set_icon_name(GtkWidget *widget, const gchar *icon_name);
void gtk_drag_source_set_icon_gicon(GtkWidget *widget, gpointer icon);
void gtk_drag_dest_set(GtkWidget *widget, GtkDestDefaults flags, const GtkTargetEntry *targets, gint n_targets, GdkDragAction actions);
void gtk_drag_dest_set_target_list(GtkWidget *widget, GtkTargetList *target_list);
GtkTargetList *gtk_drag_dest_get_target_list(GtkWidget *widget);
void gtk_drag_dest_add_text_targets(GtkWidget *widget);
void gtk_drag_dest_add_image_targets(GtkWidget *widget);
void gtk_drag_dest_add_uri_targets(GtkWidget *widget);
void gtk_drag_dest_unset(GtkWidget *widget);
void gtk_drag_dest_set_proxy(GtkWidget *widget, gpointer proxy_window, gpointer protocol, gboolean use_coordinates);
void gtk_drag_dest_set_track_motion(GtkWidget *widget, gboolean track_motion);
gboolean gtk_drag_dest_get_track_motion(GtkWidget *widget);
GdkAtom gtk_drag_dest_find_target(GtkWidget *widget, GdkDragContext *context, GtkTargetList *target_list);
GdkDragContext *gtk_drag_begin(GtkWidget *widget, GtkTargetList *targets, GdkDragAction actions, gint button, GdkEvent *event);
GdkDragContext *gtk_drag_begin_with_coordinates(GtkWidget *widget, GtkTargetList *targets, GdkDragAction actions, gint button, GdkEvent *event, gint x, gint y);
GtkWidget *gtk_drag_get_source_widget(GdkDragContext *context);
void gtk_drag_finish(GdkDragContext *context, gboolean success, gboolean del, guint time);
gboolean gtk_drag_cancel(GdkDragContext *context);
gboolean gtk_drag_check_threshold(GtkWidget *widget, gint start_x, gint start_y, gint current_x, gint current_y);
void gtk_drag_get_data(GtkWidget *widget, GdkDragContext *context, GdkAtom target, guint time);
void gtk_drag_highlight(GtkWidget *widget);
void gtk_drag_unhighlight(GtkWidget *widget);
void gtk_drag_set_icon_default(GdkDragContext *context);
void gtk_drag_set_icon_widget(GdkDragContext *context, GtkWidget *widget, gint hot_x, gint hot_y);
void gtk_drag_set_icon_pixbuf(GdkDragContext *context, GdkPixbuf *pixbuf, gint hot_x, gint hot_y);
void gtk_drag_set_icon_stock(GdkDragContext *context, const gchar *stock_id, gint hot_x, gint hot_y);
void gtk_drag_set_icon_name(GdkDragContext *context, const gchar *icon_name, gint hot_x, gint hot_y);
void gtk_drag_set_icon_gicon(GdkDragContext *context, gpointer icon, gint hot_x, gint hot_y);
void gtk_drag_set_icon_surface(GdkDragContext *context, gpointer surface);

/* Round 33: cell view / cell layout extras */
typedef struct _GtkCellLayout GtkCellLayout;
typedef struct _GtkCellView GtkCellView;
GType gtk_cell_view_get_type(void);
GType gtk_cell_layout_get_type(void);
GType gtk_cell_editable_get_type(void);
GtkWidget *gtk_cell_view_new(void);
GtkWidget *gtk_cell_view_new_with_context(GtkCellArea *area, GtkCellAreaContext *context);
GtkWidget *gtk_cell_view_new_with_text(const gchar *text);
GtkWidget *gtk_cell_view_new_with_markup(const gchar *markup);
GtkWidget *gtk_cell_view_new_with_pixbuf(GdkPixbuf *pixbuf);
void gtk_cell_view_set_model(GtkCellView *cell_view, GtkTreeModel *model);
GtkTreeModel *gtk_cell_view_get_model(GtkCellView *cell_view);
void gtk_cell_view_set_displayed_row(GtkCellView *cell_view, GtkTreePath *path);
GtkTreePath *gtk_cell_view_get_displayed_row(GtkCellView *cell_view);
void gtk_cell_view_set_draw_sensitive(GtkCellView *cell_view, gboolean draw_sensitive);
gboolean gtk_cell_view_get_draw_sensitive(GtkCellView *cell_view);
void gtk_cell_view_set_fit_model(GtkCellView *cell_view, gboolean fit_model);
gboolean gtk_cell_view_get_fit_model(GtkCellView *cell_view);
gboolean gtk_cell_view_get_size_of_row(GtkCellView *cell_view, GtkTreePath *path, GtkRequisition *requisition);
void gtk_cell_view_set_background_color(GtkCellView *cell_view, const GdkColor *color);
void gtk_cell_view_set_background_rgba(GtkCellView *cell_view, const GdkRGBA *rgba);
void gtk_cell_layout_pack_start(GtkCellLayout *cell_layout, GtkCellRenderer *cell, gboolean expand);
void gtk_cell_layout_pack_end(GtkCellLayout *cell_layout, GtkCellRenderer *cell, gboolean expand);
void gtk_cell_layout_clear(GtkCellLayout *cell_layout);
void gtk_cell_layout_set_attributes(GtkCellLayout *cell_layout, GtkCellRenderer *cell, const gchar *first_property_name, ...);
void gtk_cell_layout_add_attribute(GtkCellLayout *cell_layout, GtkCellRenderer *cell, const gchar *attribute, gint column);
void gtk_cell_layout_clear_attributes(GtkCellLayout *cell_layout, GtkCellRenderer *cell);
void gtk_cell_layout_reorder(GtkCellLayout *cell_layout, GtkCellRenderer *cell, gint position);
GtkCellArea *gtk_cell_layout_get_area(GtkCellLayout *cell_layout);
GList *gtk_cell_layout_get_cells(GtkCellLayout *cell_layout);
void gtk_cell_layout_set_cell_data_func(GtkCellLayout *cell_layout, GtkCellRenderer *cell, gpointer func, gpointer func_data, gpointer destroy);
void gtk_cell_area_cell_get(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *first_property_name, ...);
void gtk_cell_area_cell_set(GtkCellArea *area, GtkCellRenderer *renderer, const gchar *first_property_name, ...);
void gtk_cell_area_context_get_preferred_width_for_height(GtkCellAreaContext *context, gint height, gint *minimum_width, gint *natural_width);
gboolean gtk_cell_area_event(GtkCellArea *area, GtkCellAreaContext *context, GdkEvent *event, GtkWidget *widget, const gchar *path, GdkRectangle *background_area, GdkRectangle *cell_area, guint flags);
gboolean gtk_cell_area_focus(GtkCellArea *area, guint direction);
GtkCellEditable *gtk_cell_editable_start_editing(GtkCellEditable *cell_editable, GdkEvent *event);
void gtk_cell_editable_editing_done(GtkCellEditable *cell_editable);
void gtk_cell_editable_remove_widget(GtkCellEditable *cell_editable);

/* Round 34: GtkRecentChooser */
typedef struct _GtkRecentChooser GtkRecentChooser;
typedef struct _GtkRecentChooserMenu GtkRecentChooserMenu;
typedef enum { GTK_RECENT_SORT_NONE, GTK_RECENT_SORT_MRU, GTK_RECENT_SORT_LRU, GTK_RECENT_SORT_CUSTOM } GtkRecentSortType;
GType gtk_recent_chooser_get_type(void);
GType gtk_recent_chooser_widget_get_type(void);
GType gtk_recent_chooser_menu_get_type(void);
GType gtk_recent_chooser_dialog_get_type(void);
GtkWidget *gtk_recent_chooser_widget_new(void);
GtkWidget *gtk_recent_chooser_widget_new_for_manager(GtkRecentManager *manager);
GtkWidget *gtk_recent_chooser_menu_new(void);
GtkWidget *gtk_recent_chooser_menu_new_for_manager(GtkRecentManager *manager);
GtkWidget *gtk_recent_chooser_dialog_new(const gchar *title, GtkWindow *parent, const gchar *first_button_text, ...);
GtkWidget *gtk_recent_chooser_dialog_new_for_manager(const gchar *title, GtkWindow *parent, GtkRecentManager *manager, const gchar *first_button_text, ...);
GtkRecentManager *gtk_recent_chooser_get_manager(gpointer chooser);
void gtk_recent_chooser_set_current_uri(gpointer chooser, const gchar *uri);
gchar *gtk_recent_chooser_get_current_uri(gpointer chooser);
GtkRecentInfo *gtk_recent_chooser_get_current_item(gpointer chooser);
gboolean gtk_recent_chooser_select_uri(gpointer chooser, const gchar *uri);
void gtk_recent_chooser_unselect_uri(gpointer chooser, const gchar *uri);
void gtk_recent_chooser_select_all(gpointer chooser);
void gtk_recent_chooser_unselect_all(gpointer chooser);
GList *gtk_recent_chooser_get_uris(gpointer chooser);
GList *gtk_recent_chooser_get_items(gpointer chooser);
void gtk_recent_chooser_add_filter(gpointer chooser, GtkRecentFilter *filter);
void gtk_recent_chooser_remove_filter(gpointer chooser, GtkRecentFilter *filter);
GList *gtk_recent_chooser_list_filters(gpointer chooser);
void gtk_recent_chooser_set_filter(gpointer chooser, GtkRecentFilter *filter);
GtkRecentFilter *gtk_recent_chooser_get_filter(gpointer chooser);
void gtk_recent_chooser_set_limit(gpointer chooser, gint limit);
gint gtk_recent_chooser_get_limit(gpointer chooser);
void gtk_recent_chooser_set_local_only(gpointer chooser, gboolean local_only);
gboolean gtk_recent_chooser_get_local_only(gpointer chooser);
void gtk_recent_chooser_set_select_multiple(gpointer chooser, gboolean select_multiple);
gboolean gtk_recent_chooser_get_select_multiple(gpointer chooser);
void gtk_recent_chooser_set_show_icons(gpointer chooser, gboolean show_icons);
gboolean gtk_recent_chooser_get_show_icons(gpointer chooser);
void gtk_recent_chooser_set_show_not_found(gpointer chooser, gboolean show_not_found);
gboolean gtk_recent_chooser_get_show_not_found(gpointer chooser);
void gtk_recent_chooser_set_show_private(gpointer chooser, gboolean show_private);
gboolean gtk_recent_chooser_get_show_private(gpointer chooser);
void gtk_recent_chooser_set_show_tips(gpointer chooser, gboolean show_tips);
gboolean gtk_recent_chooser_get_show_tips(gpointer chooser);
void gtk_recent_chooser_set_sort_type(gpointer chooser, GtkRecentSortType sort_type);
GtkRecentSortType gtk_recent_chooser_get_sort_type(gpointer chooser);
void gtk_recent_chooser_set_sort_func(gpointer chooser, gpointer sort_func, gpointer sort_data, gpointer data_destroy);
void gtk_recent_chooser_menu_set_show_numbers(GtkRecentChooserMenu *menu, gboolean show_numbers);
gboolean gtk_recent_chooser_menu_get_show_numbers(GtkRecentChooserMenu *menu);

/* Round 35: text attributes/tags/anchors/marks/serialization */
typedef void (*GtkTextTagTableForeach)(GtkTextTag *tag, gpointer data);
GType gtk_text_attributes_get_type(void);
GtkTextAttributes *gtk_text_attributes_new(void);
GtkTextAttributes *gtk_text_attributes_copy(GtkTextAttributes *src);
void gtk_text_attributes_copy_values(GtkTextAttributes *src, GtkTextAttributes *dest);
GtkTextAttributes *gtk_text_attributes_ref(GtkTextAttributes *values);
void gtk_text_attributes_unref(GtkTextAttributes *values);
GType gtk_text_child_anchor_get_type(void);
GtkTextChildAnchor *gtk_text_child_anchor_new(void);
GList *gtk_text_child_anchor_get_widgets(GtkTextChildAnchor *anchor);
gboolean gtk_text_child_anchor_get_deleted(GtkTextChildAnchor *anchor);
GType gtk_text_mark_get_type(void);
GtkTextMark *gtk_text_mark_new(const gchar *name, gboolean left_gravity);
GtkTextBuffer *gtk_text_mark_get_buffer(GtkTextMark *mark);
const gchar *gtk_text_mark_get_name(GtkTextMark *mark);
gboolean gtk_text_mark_get_left_gravity(GtkTextMark *mark);
GType gtk_text_tag_get_type(void);
GType gtk_text_tag_table_get_type(void);
GtkTextTag *gtk_text_tag_new(const gchar *name);
gint gtk_text_tag_get_priority(GtkTextTag *tag);
void gtk_text_tag_set_priority(GtkTextTag *tag, gint priority);
void gtk_text_tag_changed(GtkTextTag *tag, gboolean size_changed);
gboolean gtk_text_tag_event(GtkTextTag *tag, GObject *event_object, GdkEvent *event, const GtkTextIter *iter);
void gtk_text_tag_table_add(GtkTextTagTable *table, GtkTextTag *tag);
void gtk_text_tag_table_remove(GtkTextTagTable *table, GtkTextTag *tag);
GtkTextTag *gtk_text_tag_table_lookup(GtkTextTagTable *table, const gchar *name);
void gtk_text_tag_table_foreach(GtkTextTagTable *table, GtkTextTagTableForeach func, gpointer data);
gint gtk_text_tag_table_get_size(GtkTextTagTable *table);
gboolean gtk_text_iter_starts_tag(const GtkTextIter *iter, GtkTextTag *tag);
GdkAtom gtk_text_buffer_register_serialize_format(GtkTextBuffer *buffer, const gchar *mime_type, gpointer function, gpointer user_data, gpointer user_data_destroy);
GdkAtom gtk_text_buffer_register_deserialize_format(GtkTextBuffer *buffer, const gchar *mime_type, gpointer function, gpointer user_data, gpointer user_data_destroy);
GdkAtom gtk_text_buffer_register_serialize_tagset(GtkTextBuffer *buffer, const gchar *tagset_name);
GdkAtom gtk_text_buffer_register_deserialize_tagset(GtkTextBuffer *buffer, const gchar *tagset_name);
void gtk_text_buffer_unregister_serialize_format(GtkTextBuffer *buffer, GdkAtom format);
void gtk_text_buffer_unregister_deserialize_format(GtkTextBuffer *buffer, GdkAtom format);
void gtk_text_buffer_deserialize_set_can_create_tags(GtkTextBuffer *buffer, GdkAtom format, gboolean can_create_tags);
gboolean gtk_text_buffer_deserialize_get_can_create_tags(GtkTextBuffer *buffer, GdkAtom format);
GdkAtom *gtk_text_buffer_get_serialize_formats(GtkTextBuffer *buffer, gint *n_formats);
GdkAtom *gtk_text_buffer_get_deserialize_formats(GtkTextBuffer *buffer, gint *n_formats);
guint8 *gtk_text_buffer_serialize(GtkTextBuffer *register_buffer, GtkTextBuffer *content_buffer, GdkAtom format, const GtkTextIter *start, const GtkTextIter *end, gsize *length);
gboolean gtk_text_buffer_deserialize(GtkTextBuffer *register_buffer, GtkTextBuffer *content_buffer, GdkAtom format, GtkTextIter *iter, const guint8 *data, gsize length, GError **error);

/* Round 36: GtkTreeView helpers */
typedef void (*GtkTreeCellDataFunc)(GtkTreeView *tree_view, GtkCellRenderer *cell, GtkTreeModel *model, GtkTreeIter *iter, gpointer data);
typedef gboolean (*GtkTreeViewColumnDropFunc)(GtkTreeView *tree_view, GtkTreeViewColumn *column, GtkTreeViewColumn *prev_column, GtkTreeViewColumn *next_column, gpointer data);
typedef void (*GtkTreeViewMappingFunc)(GtkTreeView *tree_view, GtkTreePath *path, gpointer user_data);
typedef void (*GtkTreeDestroyCountFunc)(GtkTreeView *tree_view, gpointer tip_window, gint count, gpointer user_data);
typedef enum { GTK_TREE_VIEW_DROP_BEFORE, GTK_TREE_VIEW_DROP_AFTER, GTK_TREE_VIEW_DROP_INTO_OR_BEFORE, GTK_TREE_VIEW_DROP_INTO_OR_AFTER } GtkTreeViewDropPosition;
GType gtk_tree_view_get_type(void);
guint gtk_tree_view_get_n_columns(GtkTreeView *tree_view);
gboolean gtk_tree_view_get_headers_clickable(GtkTreeView *tree_view);
void gtk_tree_view_set_headers_clickable(GtkTreeView *tree_view, gboolean setting);
gboolean gtk_tree_view_get_hover_expand(GtkTreeView *tree_view);
void gtk_tree_view_set_hover_expand(GtkTreeView *tree_view, gboolean expand);
gboolean gtk_tree_view_get_hover_selection(GtkTreeView *tree_view);
void gtk_tree_view_set_hover_selection(GtkTreeView *tree_view, gboolean hover);
gint gtk_tree_view_get_level_indentation(GtkTreeView *tree_view);
void gtk_tree_view_set_level_indentation(GtkTreeView *tree_view, gint indentation);
gboolean gtk_tree_view_get_reorderable(GtkTreeView *tree_view);
void gtk_tree_view_set_reorderable(GtkTreeView *tree_view, gboolean reorderable);
gboolean gtk_tree_view_get_rubber_banding(GtkTreeView *tree_view);
void gtk_tree_view_set_rubber_banding(GtkTreeView *tree_view, gboolean enable);
gboolean gtk_tree_view_is_rubber_banding_active(GtkTreeView *tree_view);
gboolean gtk_tree_view_get_rules_hint(GtkTreeView *tree_view);
void gtk_tree_view_set_rules_hint(GtkTreeView *tree_view, gboolean setting);
gint gtk_tree_view_get_search_column(GtkTreeView *tree_view);
void gtk_tree_view_set_search_column(GtkTreeView *tree_view, gint column);
GtkWidget *gtk_tree_view_get_search_entry(GtkTreeView *tree_view);
void gtk_tree_view_set_search_entry(GtkTreeView *tree_view, GtkEntry *entry);
gpointer gtk_tree_view_get_search_equal_func(GtkTreeView *tree_view);
void gtk_tree_view_set_search_equal_func(GtkTreeView *tree_view, gpointer search_equal_func, gpointer search_user_data, gpointer search_destroy);
gpointer gtk_tree_view_get_search_position_func(GtkTreeView *tree_view);
void gtk_tree_view_set_search_position_func(GtkTreeView *tree_view, gpointer func, gpointer data, gpointer destroy);
gboolean gtk_tree_view_get_show_expanders(GtkTreeView *tree_view);
void gtk_tree_view_set_show_expanders(GtkTreeView *tree_view, gboolean show);
gint gtk_tree_view_get_tooltip_column(GtkTreeView *tree_view);
void gtk_tree_view_set_tooltip_column(GtkTreeView *tree_view, gint column);
void gtk_tree_view_set_tooltip_cell(GtkTreeView *tree_view, GtkTooltip *tooltip, GtkTreePath *path, GtkTreeViewColumn *column, GtkCellRenderer *cell);
void gtk_tree_view_set_tooltip_row(GtkTreeView *tree_view, GtkTooltip *tooltip, GtkTreePath *path);
gboolean gtk_tree_view_get_tooltip_context(GtkTreeView *tree_view, gint *x, gint *y, gboolean keyboard_tip, GtkTreeModel **model, GtkTreePath **path, GtkTreeIter *iter);
gboolean gtk_tree_view_get_enable_search(GtkTreeView *tree_view);
gboolean gtk_tree_view_get_enable_tree_lines(GtkTreeView *tree_view);
void gtk_tree_view_set_enable_tree_lines(GtkTreeView *tree_view, gboolean enabled);
gboolean gtk_tree_view_get_fixed_height_mode(GtkTreeView *tree_view);
void gtk_tree_view_set_fixed_height_mode(GtkTreeView *tree_view, gboolean fixed_height);
GtkTreeViewGridLines gtk_tree_view_get_grid_lines(GtkTreeView *tree_view);
void gtk_tree_view_set_grid_lines(GtkTreeView *tree_view, GtkTreeViewGridLines grid_lines);
GtkAdjustment *gtk_tree_view_get_hadjustment(GtkTreeView *tree_view);
void gtk_tree_view_set_hadjustment(GtkTreeView *tree_view, GtkAdjustment *adjustment);
GtkAdjustment *gtk_tree_view_get_vadjustment(GtkTreeView *tree_view);
void gtk_tree_view_set_vadjustment(GtkTreeView *tree_view, GtkAdjustment *adjustment);
gpointer gtk_tree_view_get_row_separator_func(GtkTreeView *tree_view);
void gtk_tree_view_set_row_separator_func(GtkTreeView *tree_view, gpointer func, gpointer data, gpointer destroy);
gboolean gtk_tree_view_get_activate_on_single_click(GtkTreeView *tree_view);
void gtk_tree_view_set_activate_on_single_click(GtkTreeView *tree_view, gboolean single);
GtkTreeViewColumn *gtk_tree_view_get_expander_column(GtkTreeView *tree_view);
void gtk_tree_view_set_expander_column(GtkTreeView *tree_view, GtkTreeViewColumn *column);
void gtk_tree_view_set_column_drag_function(GtkTreeView *tree_view, GtkTreeViewColumnDropFunc func, gpointer user_data, gpointer destroy);
void gtk_tree_view_set_destroy_count_func(GtkTreeView *tree_view, GtkTreeDestroyCountFunc func, gpointer data, gpointer destroy);
void gtk_tree_view_get_visible_rect(GtkTreeView *tree_view, GdkRectangle *visible);
void gtk_tree_view_get_cell_area(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewColumn *column, GdkRectangle *rect);
void gtk_tree_view_get_background_area(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewColumn *column, GdkRectangle *rect);
gboolean gtk_tree_view_get_path_at_pos(GtkTreeView *tree_view, gint x, gint y, GtkTreePath **path, GtkTreeViewColumn **column, gint *cell_x, gint *cell_y);
gboolean gtk_tree_view_is_blank_at_pos(GtkTreeView *tree_view, gint x, gint y, GtkTreePath **path, GtkTreeViewColumn **column, gint *cell_x, gint *cell_y);
gboolean gtk_tree_view_get_visible_range(GtkTreeView *tree_view, GtkTreePath **start_path, GtkTreePath **end_path);
void gtk_tree_view_convert_widget_to_tree_coords(GtkTreeView *tree_view, gint wx, gint wy, gint *tx, gint *ty);
void gtk_tree_view_convert_tree_to_widget_coords(GtkTreeView *tree_view, gint tx, gint ty, gint *wx, gint *wy);
void gtk_tree_view_convert_widget_to_bin_window_coords(GtkTreeView *tree_view, gint wx, gint wy, gint *bx, gint *by);
void gtk_tree_view_convert_bin_window_to_widget_coords(GtkTreeView *tree_view, gint bx, gint by, gint *wx, gint *wy);
void gtk_tree_view_convert_tree_to_bin_window_coords(GtkTreeView *tree_view, gint tx, gint ty, gint *bx, gint *by);
void gtk_tree_view_convert_bin_window_to_tree_coords(GtkTreeView *tree_view, gint bx, gint by, gint *tx, gint *ty);
void gtk_tree_view_scroll_to_point(GtkTreeView *tree_view, gint tree_x, gint tree_y);
void gtk_tree_view_row_activated(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewColumn *column);
gboolean gtk_tree_view_expand_row(GtkTreeView *tree_view, GtkTreePath *path, gboolean open_all);
gboolean gtk_tree_view_collapse_row(GtkTreeView *tree_view, GtkTreePath *path);
void gtk_tree_view_expand_all(GtkTreeView *tree_view);
void gtk_tree_view_collapse_all(GtkTreeView *tree_view);
void gtk_tree_view_expand_to_path(GtkTreeView *tree_view, GtkTreePath *path);
gboolean gtk_tree_view_row_expanded(GtkTreeView *tree_view, GtkTreePath *path);
void gtk_tree_view_map_expanded_rows(GtkTreeView *tree_view, GtkTreeViewMappingFunc func, gpointer data);
gint gtk_tree_view_insert_column_with_data_func(GtkTreeView *tree_view, gint position, const gchar *title, GtkCellRenderer *cell, GtkTreeCellDataFunc func, gpointer data, gpointer dnotify);
void gtk_tree_view_move_column_after(GtkTreeView *tree_view, GtkTreeViewColumn *column, GtkTreeViewColumn *base_column);
void gtk_tree_view_set_cursor_on_cell(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewColumn *focus_column, GtkCellRenderer *focus_cell, gboolean start_editing);
gboolean gtk_tree_view_get_dest_row_at_pos(GtkTreeView *tree_view, gint drag_x, gint drag_y, GtkTreePath **path, GtkTreeViewDropPosition *pos);
void gtk_tree_view_set_drag_dest_row(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewDropPosition pos);
void gtk_tree_view_get_drag_dest_row(GtkTreeView *tree_view, GtkTreePath **path, GtkTreeViewDropPosition *pos);
void gtk_tree_view_unset_rows_drag_source(GtkTreeView *tree_view);
void gtk_tree_view_unset_rows_drag_dest(GtkTreeView *tree_view);
void gtk_tree_view_enable_model_drag_source(GtkTreeView *tree_view, GdkModifierType start_button_mask, const GtkTargetEntry *targets, gint n_targets, GdkDragAction actions);
void gtk_tree_view_enable_model_drag_dest(GtkTreeView *tree_view, const GtkTargetEntry *targets, gint n_targets, GdkDragAction actions);
gpointer gtk_tree_view_create_row_drag_icon(GtkTreeView *tree_view, GtkTreePath *path);
gpointer gtk_tree_view_get_bin_window(GtkTreeView *tree_view);

/* Round 37: GtkTreeModelFilter/Sort, sortable, iter and tree store extras */
typedef enum { GTK_SORT_ASCENDING, GTK_SORT_DESCENDING } GtkSortType;
typedef struct _GtkTreeModelFilter GtkTreeModelFilter;
typedef struct _GtkTreeModelSort GtkTreeModelSort;
typedef struct _GtkTreeSortable GtkTreeSortable;
typedef struct _GtkTreeDragSource GtkTreeDragSource;
typedef struct _GtkTreeDragDest GtkTreeDragDest;
GType gtk_tree_iter_get_type(void);
GtkTreeIter *gtk_tree_iter_copy(GtkTreeIter *iter);
void gtk_tree_iter_free(GtkTreeIter *iter);
GType gtk_tree_sortable_get_type(void);
gboolean gtk_tree_sortable_get_sort_column_id(GtkTreeSortable *sortable, gint *sort_column_id, GtkSortType *order);
void gtk_tree_sortable_set_sort_column_id(GtkTreeSortable *sortable, gint sort_column_id, GtkSortType order);
void gtk_tree_sortable_set_sort_func(GtkTreeSortable *sortable, gint sort_column_id, gpointer sort_func, gpointer user_data, gpointer destroy);
void gtk_tree_sortable_set_default_sort_func(GtkTreeSortable *sortable, gpointer sort_func, gpointer user_data, gpointer destroy);
gboolean gtk_tree_sortable_has_default_sort_func(GtkTreeSortable *sortable);
void gtk_tree_sortable_sort_column_changed(GtkTreeSortable *sortable);
GType gtk_tree_model_filter_get_type(void);
GType gtk_tree_model_sort_get_type(void);
GtkTreeModel *gtk_tree_model_filter_new(GtkTreeModel *child_model, GtkTreePath *root);
GtkTreeModel *gtk_tree_model_filter_get_model(GtkTreeModelFilter *filter);
void gtk_tree_model_filter_set_visible_func(GtkTreeModelFilter *filter, gpointer func, gpointer data, gpointer destroy);
void gtk_tree_model_filter_set_visible_column(GtkTreeModelFilter *filter, gint column);
void gtk_tree_model_filter_set_modify_func(GtkTreeModelFilter *filter, gint n_columns, GType *types, gpointer func, gpointer data, gpointer destroy);
void gtk_tree_model_filter_refilter(GtkTreeModelFilter *filter);
void gtk_tree_model_filter_clear_cache(GtkTreeModelFilter *filter);
GtkTreePath *gtk_tree_model_filter_convert_child_path_to_path(GtkTreeModelFilter *filter, GtkTreePath *child_path);
GtkTreePath *gtk_tree_model_filter_convert_path_to_child_path(GtkTreeModelFilter *filter, GtkTreePath *filter_path);
void gtk_tree_model_filter_convert_child_iter_to_iter(GtkTreeModelFilter *filter, GtkTreeIter *filter_iter, GtkTreeIter *child_iter);
void gtk_tree_model_filter_convert_iter_to_child_iter(GtkTreeModelFilter *filter, GtkTreeIter *child_iter, GtkTreeIter *filter_iter);
GtkTreeModel *gtk_tree_model_sort_new_with_model(GtkTreeModel *child_model);
GtkTreeModel *gtk_tree_model_sort_get_model(GtkTreeModelSort *tree_model);
void gtk_tree_model_sort_clear_cache(GtkTreeModelSort *tree_model);
gboolean gtk_tree_model_sort_iter_is_valid(GtkTreeModelSort *tree_model, GtkTreeIter *iter);
void gtk_tree_model_sort_reset_default_sort_func(GtkTreeModelSort *tree_model);
GtkTreePath *gtk_tree_model_sort_convert_child_path_to_path(GtkTreeModelSort *tree_model_sort, GtkTreePath *child_path);
GtkTreePath *gtk_tree_model_sort_convert_path_to_child_path(GtkTreeModelSort *tree_model_sort, GtkTreePath *sorted_path);
void gtk_tree_model_sort_convert_child_iter_to_iter(GtkTreeModelSort *tree_model_sort, GtkTreeIter *sort_iter, GtkTreeIter *child_iter);
void gtk_tree_model_sort_convert_iter_to_child_iter(GtkTreeModelSort *tree_model_sort, GtkTreeIter *child_iter, GtkTreeIter *sorted_iter);
GType gtk_tree_drag_source_get_type(void);
GType gtk_tree_drag_dest_get_type(void);
gboolean gtk_tree_drag_source_row_draggable(GtkTreeDragSource *drag_source, GtkTreePath *path);
gboolean gtk_tree_drag_source_drag_data_delete(GtkTreeDragSource *drag_source, GtkTreePath *path);
gboolean gtk_tree_drag_source_drag_data_get(GtkTreeDragSource *drag_source, GtkTreePath *path, GtkSelectionData *selection_data);
gboolean gtk_tree_drag_dest_drag_data_received(GtkTreeDragDest *drag_dest, GtkTreePath *dest, GtkSelectionData *selection_data);
gboolean gtk_tree_drag_dest_row_drop_possible(GtkTreeDragDest *drag_dest, GtkTreePath *dest_path, GtkSelectionData *selection_data);
gboolean gtk_tree_get_row_drag_data(GtkSelectionData *selection_data, GtkTreeModel **tree_model, GtkTreePath **path);
gboolean gtk_tree_set_row_drag_data(GtkSelectionData *selection_data, GtkTreeModel *tree_model, GtkTreePath *path);

/* Round 38: GtkTreeStore helpers */
gboolean gtk_tree_store_is_ancestor(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *descendant);
gint gtk_tree_store_iter_depth(GtkTreeStore *tree_store, GtkTreeIter *iter);
void gtk_tree_store_set_valuesv(GtkTreeStore *tree_store, GtkTreeIter *iter, gint *columns, GValue *values, gint n_values);
void gtk_tree_store_set_valist(GtkTreeStore *tree_store, GtkTreeIter *iter, va_list var_args);
void gtk_tree_store_swap(GtkTreeStore *tree_store, GtkTreeIter *a, GtkTreeIter *b);
void gtk_tree_store_move_before(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *position);
void gtk_tree_store_move_after(GtkTreeStore *tree_store, GtkTreeIter *iter, GtkTreeIter *position);
void gtk_tree_store_reorder(GtkTreeStore *tree_store, GtkTreeIter *parent, gint *new_order);

/* Round 39: GtkApplication / GtkAppChooser extras */
typedef struct _GtkShortcutsWindow GtkShortcutsWindow;
typedef struct _GtkAppChooser GtkAppChooser;
typedef struct _GtkAppChooserWidget GtkAppChooserWidget;
typedef struct _GtkAppChooserDialog GtkAppChooserDialog;
typedef struct _GtkAppChooserButton GtkAppChooserButton;
GType gtk_application_get_type(void);
GType gtk_application_window_get_type(void);
void gtk_application_add_window(GtkApplication *application, GtkWindow *window);
void gtk_application_remove_window(GtkApplication *application, GtkWindow *window);
GList *gtk_application_get_windows(GtkApplication *application);
GtkWindow *gtk_application_get_active_window(GtkApplication *application);
GtkWindow *gtk_application_get_window_by_id(GtkApplication *application, guint id);
guint gtk_application_window_get_id(GtkApplicationWindow *window);
void gtk_application_window_set_show_menubar(GtkApplicationWindow *window, gboolean show_menubar);
gboolean gtk_application_window_get_show_menubar(GtkApplicationWindow *window);
void gtk_application_window_set_help_overlay(GtkApplicationWindow *window, GtkShortcutsWindow *help_overlay);
GtkShortcutsWindow *gtk_application_window_get_help_overlay(GtkApplicationWindow *window);
void gtk_application_set_accels_for_action(GtkApplication *application, const gchar *detailed_action_name, const gchar * const *accels);
gchar **gtk_application_get_accels_for_action(GtkApplication *application, const gchar *detailed_action_name);
gchar **gtk_application_get_actions_for_accel(GtkApplication *application, const gchar *accel);
void gtk_application_add_accelerator(GtkApplication *application, const gchar *accel, const gchar *id, gpointer target);
void gtk_application_remove_accelerator(GtkApplication *application, const gchar *id, gpointer target);
void gtk_application_set_app_menu(GtkApplication *application, gpointer app_menu);
gpointer gtk_application_get_app_menu(GtkApplication *application);
void gtk_application_set_menubar(GtkApplication *application, gpointer menubar);
gpointer gtk_application_get_menubar(GtkApplication *application);
gpointer gtk_application_get_menu_by_id(GtkApplication *application, const gchar *id);
gchar **gtk_application_list_action_descriptions(GtkApplication *application);
gboolean gtk_application_prefers_app_menu(GtkApplication *application);
guint gtk_application_inhibit(GtkApplication *application, GtkWindow *window, guint flags, const gchar *reason);
void gtk_application_uninhibit(GtkApplication *application, guint cookie);
gboolean gtk_application_is_inhibited(GtkApplication *application, guint flags);
GType gtk_app_chooser_get_type(void);
GType gtk_app_chooser_widget_get_type(void);
GType gtk_app_chooser_dialog_get_type(void);
GType gtk_app_chooser_button_get_type(void);
GtkWidget *gtk_app_chooser_widget_new(const gchar *content_type);
GtkWidget *gtk_app_chooser_dialog_new(GtkWindow *parent, GtkDialogFlags flags, const gchar *content_type);
GtkWidget *gtk_app_chooser_dialog_new_for_content_type(GtkWindow *parent, GtkDialogFlags flags, const gchar *content_type);
GtkWidget *gtk_app_chooser_button_new(const gchar *content_type);
gpointer gtk_app_chooser_get_app_info(GtkAppChooser *chooser);
gchar *gtk_app_chooser_get_content_type(GtkAppChooser *chooser);
void gtk_app_chooser_refresh(GtkAppChooser *chooser);
GtkWidget *gtk_app_chooser_dialog_get_widget(GtkAppChooserDialog *dialog);
const gchar *gtk_app_chooser_dialog_get_heading(GtkAppChooserDialog *dialog);
void gtk_app_chooser_dialog_set_heading(GtkAppChooserDialog *dialog, const gchar *heading);
const gchar *gtk_app_chooser_widget_get_default_text(GtkAppChooserWidget *widget);
void gtk_app_chooser_widget_set_default_text(GtkAppChooserWidget *widget, const gchar *text);
gboolean gtk_app_chooser_widget_get_show_all(GtkAppChooserWidget *widget);
void gtk_app_chooser_widget_set_show_all(GtkAppChooserWidget *widget, gboolean setting);
gboolean gtk_app_chooser_widget_get_show_default(GtkAppChooserWidget *widget);
void gtk_app_chooser_widget_set_show_default(GtkAppChooserWidget *widget, gboolean setting);
gboolean gtk_app_chooser_widget_get_show_fallback(GtkAppChooserWidget *widget);
void gtk_app_chooser_widget_set_show_fallback(GtkAppChooserWidget *widget, gboolean setting);
gboolean gtk_app_chooser_widget_get_show_other(GtkAppChooserWidget *widget);
void gtk_app_chooser_widget_set_show_other(GtkAppChooserWidget *widget, gboolean setting);
gboolean gtk_app_chooser_widget_get_show_recommended(GtkAppChooserWidget *widget);
void gtk_app_chooser_widget_set_show_recommended(GtkAppChooserWidget *widget, gboolean setting);
const gchar *gtk_app_chooser_button_get_heading(GtkAppChooserButton *button);
void gtk_app_chooser_button_set_heading(GtkAppChooserButton *button, const gchar *heading);
gboolean gtk_app_chooser_button_get_show_default_item(GtkAppChooserButton *button);
void gtk_app_chooser_button_set_show_default_item(GtkAppChooserButton *button, gboolean setting);
gboolean gtk_app_chooser_button_get_show_dialog_item(GtkAppChooserButton *button);
void gtk_app_chooser_button_set_show_dialog_item(GtkAppChooserButton *button, gboolean setting);
void gtk_app_chooser_button_append_custom_item(GtkAppChooserButton *button, const gchar *name, const gchar *label, gpointer icon);
void gtk_app_chooser_button_append_separator(GtkAppChooserButton *button);
void gtk_app_chooser_button_set_active_custom_item(GtkAppChooserButton *button, const gchar *name);

/* Round 40: GtkImage getters and GtkIconView */
typedef struct _GtkIconView GtkIconView;
typedef void (*GtkIconViewForeachFunc)(GtkIconView *icon_view, GtkTreePath *path, gpointer data);
GType gtk_image_get_type(void);
GtkWidget *gtk_image_new_from_pixbuf(GdkPixbuf *pixbuf);
GtkWidget *gtk_image_new_from_animation(gpointer animation);
GtkWidget *gtk_image_new_from_icon_set(gpointer icon_set, GtkIconSize size);
GtkWidget *gtk_image_new_from_gicon(gpointer icon, GtkIconSize size);
GtkWidget *gtk_image_new_from_resource(const gchar *resource_path);
GtkWidget *gtk_image_new_from_surface(gpointer surface);
GtkImageType gtk_image_get_storage_type(GtkImage *image);
GdkPixbuf *gtk_image_get_pixbuf(GtkImage *image);
gpointer gtk_image_get_animation(GtkImage *image);
gpointer gtk_image_get_gicon(GtkImage *image);
void gtk_image_get_icon_name(GtkImage *image, const gchar **icon_name, GtkIconSize *size);
void gtk_image_get_stock(GtkImage *image, gchar **stock_id, GtkIconSize *size);
void gtk_image_get_icon_set(GtkImage *image, gpointer *icon_set, GtkIconSize *size);
gint gtk_image_get_pixel_size(GtkImage *image);
GType gtk_icon_view_get_type(void);
GtkWidget *gtk_icon_view_new(void);
GtkWidget *gtk_icon_view_new_with_area(gpointer area);
GtkWidget *gtk_icon_view_new_with_model(GtkTreeModel *model);
GtkTreeModel *gtk_icon_view_get_model(GtkIconView *icon_view);
void gtk_icon_view_set_model(GtkIconView *icon_view, GtkTreeModel *model);
gint gtk_icon_view_get_columns(GtkIconView *icon_view);
void gtk_icon_view_set_columns(GtkIconView *icon_view, gint columns);
gint gtk_icon_view_get_item_width(GtkIconView *icon_view);
void gtk_icon_view_set_item_width(GtkIconView *icon_view, gint item_width);
gint gtk_icon_view_get_spacing(GtkIconView *icon_view);
void gtk_icon_view_set_spacing(GtkIconView *icon_view, gint spacing);
gint gtk_icon_view_get_row_spacing(GtkIconView *icon_view);
void gtk_icon_view_set_row_spacing(GtkIconView *icon_view, gint row_spacing);
gint gtk_icon_view_get_column_spacing(GtkIconView *icon_view);
void gtk_icon_view_set_column_spacing(GtkIconView *icon_view, gint column_spacing);
gint gtk_icon_view_get_margin(GtkIconView *icon_view);
void gtk_icon_view_set_margin(GtkIconView *icon_view, gint margin);
gint gtk_icon_view_get_item_padding(GtkIconView *icon_view);
void gtk_icon_view_set_item_padding(GtkIconView *icon_view, gint item_padding);
gint gtk_icon_view_get_text_column(GtkIconView *icon_view);
void gtk_icon_view_set_text_column(GtkIconView *icon_view, gint column);
gint gtk_icon_view_get_markup_column(GtkIconView *icon_view);
void gtk_icon_view_set_markup_column(GtkIconView *icon_view, gint column);
gint gtk_icon_view_get_pixbuf_column(GtkIconView *icon_view);
void gtk_icon_view_set_pixbuf_column(GtkIconView *icon_view, gint column);
gint gtk_icon_view_get_tooltip_column(GtkIconView *icon_view);
void gtk_icon_view_set_tooltip_column(GtkIconView *icon_view, gint column);
GtkSelectionMode gtk_icon_view_get_selection_mode(GtkIconView *icon_view);
void gtk_icon_view_set_selection_mode(GtkIconView *icon_view, GtkSelectionMode mode);
GtkOrientation gtk_icon_view_get_item_orientation(GtkIconView *icon_view);
void gtk_icon_view_set_item_orientation(GtkIconView *icon_view, GtkOrientation orientation);
gboolean gtk_icon_view_get_reorderable(GtkIconView *icon_view);
void gtk_icon_view_set_reorderable(GtkIconView *icon_view, gboolean reorderable);
gboolean gtk_icon_view_get_activate_on_single_click(GtkIconView *icon_view);
void gtk_icon_view_set_activate_on_single_click(GtkIconView *icon_view, gboolean single);
void gtk_icon_view_select_path(GtkIconView *icon_view, GtkTreePath *path);
void gtk_icon_view_unselect_path(GtkIconView *icon_view, GtkTreePath *path);
gboolean gtk_icon_view_path_is_selected(GtkIconView *icon_view, GtkTreePath *path);
void gtk_icon_view_select_all(GtkIconView *icon_view);
void gtk_icon_view_unselect_all(GtkIconView *icon_view);
GList *gtk_icon_view_get_selected_items(GtkIconView *icon_view);
void gtk_icon_view_selected_foreach(GtkIconView *icon_view, GtkIconViewForeachFunc func, gpointer data);
void gtk_icon_view_set_cursor(GtkIconView *icon_view, GtkTreePath *path, gpointer cell, gboolean start_editing);
gboolean gtk_icon_view_get_cursor(GtkIconView *icon_view, GtkTreePath **path, gpointer *cell);
gboolean gtk_icon_view_get_item_at_pos(GtkIconView *icon_view, gint x, gint y, GtkTreePath **path, gpointer *cell);
GtkTreePath *gtk_icon_view_get_path_at_pos(GtkIconView *icon_view, gint x, gint y);
gboolean gtk_icon_view_get_cell_rect(GtkIconView *icon_view, GtkTreePath *path, gpointer cell, GdkRectangle *rect);
gboolean gtk_icon_view_get_visible_range(GtkIconView *icon_view, GtkTreePath **start_path, GtkTreePath **end_path);
void gtk_icon_view_scroll_to_path(GtkIconView *icon_view, GtkTreePath *path, gboolean use_align, gfloat row_align, gfloat col_align);
gboolean gtk_icon_view_get_dest_item_at_pos(GtkIconView *icon_view, gint x, gint y, GtkTreePath **path, gpointer *pos);
void gtk_icon_view_set_drag_dest_item(GtkIconView *icon_view, GtkTreePath *path, gpointer pos);
void gtk_icon_view_get_drag_dest_item(GtkIconView *icon_view, GtkTreePath **path, gpointer *pos);
gpointer gtk_icon_view_create_drag_icon(GtkIconView *icon_view, GtkTreePath *path);
void gtk_icon_view_enable_model_drag_source(GtkIconView *icon_view, GdkModifierType start_button_mask, GtkTargetEntry *targets, gint n_targets, GdkDragAction actions);
void gtk_icon_view_enable_model_drag_dest(GtkIconView *icon_view, GtkTargetEntry *targets, gint n_targets, GdkDragAction actions);
void gtk_icon_view_unset_model_drag_source(GtkIconView *icon_view);
void gtk_icon_view_unset_model_drag_dest(GtkIconView *icon_view);
void gtk_icon_view_convert_widget_to_bin_window_coords(GtkIconView *icon_view, gint wx, gint wy, gint *bx, gint *by);
gint gtk_icon_view_get_item_row(GtkIconView *icon_view, GtkTreePath *path);
gint gtk_icon_view_get_item_column(GtkIconView *icon_view, GtkTreePath *path);
void gtk_icon_view_item_activated(GtkIconView *icon_view, GtkTreePath *path);
gboolean gtk_icon_view_get_tooltip_context(GtkIconView *icon_view, gint x, gint y, gboolean keyboard_tip, GtkTreeModel **model, GtkTreePath **path, GtkTreeIter *iter);
void gtk_icon_view_set_tooltip_cell(GtkIconView *icon_view, GtkTreePath *path, gpointer cell);
gboolean gtk_icon_view_set_tooltip_item(GtkIconView *icon_view, GtkTreePath *path, const gchar *tooltip);


/* Round 41: property extras */
typedef enum { GTK_SENSITIVITY_AUTO, GTK_SENSITIVITY_ON, GTK_SENSITIVITY_OFF } GtkSensitivityType;
typedef enum { GTK_UPDATE_ALWAYS, GTK_UPDATE_IF_VALID } GtkSpinButtonUpdatePolicy;
typedef enum { GTK_BASELINE_POSITION_TOP, GTK_BASELINE_POSITION_CENTER, GTK_BASELINE_POSITION_BOTTOM } GtkBaselinePosition;
typedef enum { GTK_STACK_TRANSITION_TYPE_NONE, GTK_STACK_TRANSITION_TYPE_CROSSFADE, GTK_STACK_TRANSITION_TYPE_SLIDE_RIGHT, GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT, GTK_STACK_TRANSITION_TYPE_SLIDE_UP, GTK_STACK_TRANSITION_TYPE_SLIDE_DOWN, GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT, GTK_STACK_TRANSITION_TYPE_SLIDE_UP_DOWN, GTK_STACK_TRANSITION_TYPE_OVER_UP, GTK_STACK_TRANSITION_TYPE_OVER_DOWN, GTK_STACK_TRANSITION_TYPE_OVER_LEFT, GTK_STACK_TRANSITION_TYPE_OVER_RIGHT, GTK_STACK_TRANSITION_TYPE_UNDER_UP, GTK_STACK_TRANSITION_TYPE_UNDER_DOWN, GTK_STACK_TRANSITION_TYPE_UNDER_LEFT, GTK_STACK_TRANSITION_TYPE_UNDER_RIGHT, GTK_STACK_TRANSITION_TYPE_OVER, GTK_STACK_TRANSITION_TYPE_UNDER } GtkStackTransitionType;
typedef GtkWidget GtkStackSidebar;
GType gtk_adjustment_get_type(void);
gdouble gtk_adjustment_get_value(GtkAdjustment *a);
void gtk_adjustment_set_value(GtkAdjustment *a, gdouble v);
gdouble gtk_adjustment_get_lower(GtkAdjustment *a);
void gtk_adjustment_set_lower(GtkAdjustment *a, gdouble v);
gdouble gtk_adjustment_get_upper(GtkAdjustment *a);
void gtk_adjustment_set_upper(GtkAdjustment *a, gdouble v);
gdouble gtk_adjustment_get_step_increment(GtkAdjustment *a);
void gtk_adjustment_set_step_increment(GtkAdjustment *a, gdouble v);
gdouble gtk_adjustment_get_page_increment(GtkAdjustment *a);
void gtk_adjustment_set_page_increment(GtkAdjustment *a, gdouble v);
gdouble gtk_adjustment_get_page_size(GtkAdjustment *a);
void gtk_adjustment_set_page_size(GtkAdjustment *a, gdouble v);
gdouble gtk_adjustment_get_minimum_increment(GtkAdjustment *a);
void gtk_adjustment_configure(GtkAdjustment *a, gdouble value, gdouble lower, gdouble upper, gdouble step, gdouble page, gdouble page_size);
void gtk_adjustment_clamp_page(GtkAdjustment *a, gdouble lower, gdouble upper);
void gtk_adjustment_changed(GtkAdjustment *a);
void gtk_adjustment_value_changed(GtkAdjustment *a);
GType gtk_button_get_type(void);
void gtk_button_pressed(GtkButton *b);
void gtk_button_released(GtkButton *b);
void gtk_button_enter(GtkButton *b);
void gtk_button_leave(GtkButton *b);
GtkWidget *gtk_button_new_from_stock(const gchar *stock_id);
void gtk_button_get_alignment(GtkButton *b, gfloat *x, gfloat *y);
void gtk_button_set_alignment(GtkButton *b, gfloat x, gfloat y);
gboolean gtk_button_get_always_show_image(GtkButton *b);
gpointer gtk_button_get_event_window(GtkButton *b);
gboolean gtk_button_get_focus_on_click(GtkButton *b);
GtkWidget *gtk_button_get_image(GtkButton *b);
GtkPositionType gtk_button_get_image_position(GtkButton *b);
void gtk_button_set_image_position(GtkButton *b, GtkPositionType p);
GtkReliefStyle gtk_button_get_relief(GtkButton *b);
gboolean gtk_button_get_use_stock(GtkButton *b);
void gtk_button_set_use_stock(GtkButton *b, gboolean v);
gboolean gtk_button_get_use_underline(GtkButton *b);
GType gtk_button_box_get_type(void);
GType gtk_range_get_type(void);
GtkAdjustment *gtk_range_get_adjustment(GtkRange *r);
void gtk_range_set_adjustment(GtkRange *r, GtkAdjustment *a);
void gtk_range_set_fill_level(GtkRange *r, gdouble v);
gdouble gtk_range_get_fill_level(GtkRange *r);
gboolean gtk_range_get_restrict_to_fill_level(GtkRange *r);
void gtk_range_set_restrict_to_fill_level(GtkRange *r, gboolean v);
gboolean gtk_range_get_show_fill_level(GtkRange *r);
void gtk_range_set_show_fill_level(GtkRange *r, gboolean v);
gboolean gtk_range_get_flippable(GtkRange *r);
void gtk_range_set_flippable(GtkRange *r, gboolean v);
gboolean gtk_range_get_inverted(GtkRange *r);
void gtk_range_set_inverted(GtkRange *r, gboolean v);
gint gtk_range_get_round_digits(GtkRange *r);
void gtk_range_set_round_digits(GtkRange *r, gint d);
gboolean gtk_range_get_slider_size_fixed(GtkRange *r);
void gtk_range_set_slider_size_fixed(GtkRange *r, gboolean v);
gint gtk_range_get_min_slider_size(GtkRange *r);
void gtk_range_set_min_slider_size(GtkRange *r, gint v);
GtkSensitivityType gtk_range_get_lower_stepper_sensitivity(GtkRange *r);
void gtk_range_set_lower_stepper_sensitivity(GtkRange *r, GtkSensitivityType s);
GtkSensitivityType gtk_range_get_upper_stepper_sensitivity(GtkRange *r);
void gtk_range_set_upper_stepper_sensitivity(GtkRange *r, GtkSensitivityType s);
void gtk_range_get_range_rect(GtkRange *r, GdkRectangle *rect);
void gtk_range_get_slider_range(GtkRange *r, gint *lower, gint *upper);
GType gtk_scale_get_type(void);
void gtk_scale_add_mark(GtkScale *s, gdouble v, GtkPositionType pos, const gchar *markup);
void gtk_scale_clear_marks(GtkScale *s);
gint gtk_scale_get_digits(GtkScale *s);
gboolean gtk_scale_get_draw_value(GtkScale *s);
gboolean gtk_scale_get_has_origin(GtkScale *s);
void gtk_scale_set_has_origin(GtkScale *s, gboolean v);
gpointer gtk_scale_get_layout(GtkScale *s);
void gtk_scale_get_layout_offsets(GtkScale *s, gint *x, gint *y);
GtkPositionType gtk_scale_get_value_pos(GtkScale *s);
GType gtk_scale_button_get_type(void);
GtkAdjustment *gtk_scale_button_get_adjustment(GtkScaleButton *b);
void gtk_scale_button_set_adjustment(GtkScaleButton *b, GtkAdjustment *a);
GtkWidget *gtk_scale_button_get_minus_button(GtkScaleButton *b);
GtkWidget *gtk_scale_button_get_plus_button(GtkScaleButton *b);
GtkWidget *gtk_scale_button_get_popup(GtkScaleButton *b);
GType gtk_spin_button_get_type(void);
void gtk_spin_button_button_configure(GtkSpinButton *s, GtkSpinButton *unused, gdouble min, gdouble max, gdouble step);
void gtk_spin_button_configure(GtkSpinButton *s, GtkAdjustment *a, gdouble climb_rate, guint digits);
GtkAdjustment *gtk_spin_button_get_adjustment(GtkSpinButton *s);
void gtk_spin_button_get_increments(GtkSpinButton *s, gdouble *step, gdouble *page);
void gtk_spin_button_get_range(GtkSpinButton *s, gdouble *min, gdouble *max);
gboolean gtk_spin_button_get_numeric(GtkSpinButton *s);
gboolean gtk_spin_button_get_snap_to_ticks(GtkSpinButton *s);
void gtk_spin_button_set_snap_to_ticks(GtkSpinButton *s, gboolean v);
gboolean gtk_spin_button_get_wrap(GtkSpinButton *s);
void gtk_spin_button_set_wrap(GtkSpinButton *s, gboolean v);
GtkSpinButtonUpdatePolicy gtk_spin_button_get_update_policy(GtkSpinButton *s);
void gtk_spin_button_set_update_policy(GtkSpinButton *s, GtkSpinButtonUpdatePolicy p);
GType gtk_grid_get_type(void);
gint gtk_grid_get_row_spacing(GtkGrid *g);
gint gtk_grid_get_column_spacing(GtkGrid *g);
gboolean gtk_grid_get_row_homogeneous(GtkGrid *g);
gboolean gtk_grid_get_column_homogeneous(GtkGrid *g);
gint gtk_grid_get_baseline_row(GtkGrid *g);
void gtk_grid_set_baseline_row(GtkGrid *g, gint r);
GtkBaselinePosition gtk_grid_get_row_baseline_position(GtkGrid *g, gint row);
void gtk_grid_set_row_baseline_position(GtkGrid *g, gint row, GtkBaselinePosition p);
GtkWidget *gtk_grid_get_child_at(GtkGrid *g, gint left, gint top);
void gtk_grid_insert_row(GtkGrid *g, gint pos);
void gtk_grid_remove_row(GtkGrid *g, gint pos);
void gtk_grid_insert_column(GtkGrid *g, gint pos);
void gtk_grid_remove_column(GtkGrid *g, gint pos);
void gtk_grid_insert_next_to(GtkGrid *g, GtkWidget *child, GtkPositionType side);
GType gtk_stack_get_type(void);
GtkWidget *gtk_stack_get_child_by_name(GtkStack *s, const gchar *name);
gboolean gtk_stack_get_hhomogeneous(GtkStack *s);
void gtk_stack_set_hhomogeneous(GtkStack *s, gboolean v);
gboolean gtk_stack_get_vhomogeneous(GtkStack *s);
void gtk_stack_set_vhomogeneous(GtkStack *s, gboolean v);
gboolean gtk_stack_get_homogeneous(GtkStack *s);
void gtk_stack_set_homogeneous(GtkStack *s, gboolean v);
gboolean gtk_stack_get_interpolate_size(GtkStack *s);
void gtk_stack_set_interpolate_size(GtkStack *s, gboolean v);
guint gtk_stack_get_transition_duration(GtkStack *s);
gboolean gtk_stack_get_transition_running(GtkStack *s);
GtkStackTransitionType gtk_stack_get_transition_type(GtkStack *s);
void gtk_stack_set_visible_child_full(GtkStack *s, const gchar *name, GtkStackTransitionType t);
GtkWidget *gtk_stack_sidebar_new(void);
GType gtk_stack_sidebar_get_type(void);
void gtk_stack_sidebar_set_stack(GtkStackSidebar *sb, GtkStack *s);
GtkStack *gtk_stack_sidebar_get_stack(GtkStackSidebar *sb);
GType gtk_stack_switcher_get_type(void);
GType gtk_expander_get_type(void);
gboolean gtk_expander_get_label_fill(GtkExpander *e);
void gtk_expander_set_label_fill(GtkExpander *e, gboolean v);
GtkWidget *gtk_expander_get_label_widget(GtkExpander *e);
void gtk_expander_set_label_widget(GtkExpander *e, GtkWidget *c);
gboolean gtk_expander_get_resize_toplevel(GtkExpander *e);
void gtk_expander_set_resize_toplevel(GtkExpander *e, gboolean v);
gint gtk_expander_get_spacing(GtkExpander *e);
void gtk_expander_set_spacing(GtkExpander *e, gint s);
gboolean gtk_expander_get_use_markup(GtkExpander *e);
void gtk_expander_set_use_markup(GtkExpander *e, gboolean v);
gboolean gtk_expander_get_use_underline(GtkExpander *e);
void gtk_expander_set_use_underline(GtkExpander *e, gboolean v);

/* Round 42: misc extras */
typedef GtkWidget GtkPlacesSidebar;
gboolean gtk_places_sidebar_get_show_connect_to_server(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_connect_to_server(GtkPlacesSidebar *sidebar, gboolean show);
gboolean gtk_places_sidebar_get_show_desktop(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_desktop(GtkPlacesSidebar *sidebar, gboolean show);
gboolean gtk_places_sidebar_get_show_enter_location(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_enter_location(GtkPlacesSidebar *sidebar, gboolean show);
gboolean gtk_places_sidebar_get_show_other_locations(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_other_locations(GtkPlacesSidebar *sidebar, gboolean show);
gboolean gtk_places_sidebar_get_show_recent(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_recent(GtkPlacesSidebar *sidebar, gboolean show);
gboolean gtk_places_sidebar_get_show_starred_location(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_starred_location(GtkPlacesSidebar *sidebar, gboolean show);
gboolean gtk_places_sidebar_get_show_trash(GtkPlacesSidebar *sidebar);
void gtk_places_sidebar_set_show_trash(GtkPlacesSidebar *sidebar, gboolean show);

typedef struct _GtkIMContext GtkIMContext;
typedef struct _GtkIMContextSimple GtkIMContextSimple;
typedef enum { GTK_PLACES_OPEN_NORMAL = 1 << 0, GTK_PLACES_OPEN_NEW_WINDOW = 1 << 1, GTK_PLACES_OPEN_NEW_TAB = 1 << 2 } GtkPlacesOpenFlags;
typedef enum { GTK_LICENSE_UNKNOWN, GTK_LICENSE_CUSTOM, GTK_LICENSE_GPL_2_0, GTK_LICENSE_GPL_3_0, GTK_LICENSE_LGPL_2_1, GTK_LICENSE_LGPL_3_0, GTK_LICENSE_BSD, GTK_LICENSE_MIT_X11, GTK_LICENSE_ARTISTIC, GTK_LICENSE_GPL_2_0_ONLY, GTK_LICENSE_GPL_3_0_ONLY, GTK_LICENSE_LGPL_2_1_ONLY, GTK_LICENSE_LGPL_3_0_ONLY, GTK_LICENSE_AGPL_3_0, GTK_LICENSE_AGPL_3_0_ONLY, GTK_LICENSE_BSD_3, GTK_LICENSE_APACHE_2_0, GTK_LICENSE_MPL_2_0 } GtkLicense;
typedef GtkWidget GtkPlacesSidebar;
GtkPageSetup *gtk_page_setup_new(void);
GtkPageSetup *gtk_page_setup_copy(GtkPageSetup *other);
GtkPageOrientation gtk_page_setup_get_orientation(GtkPageSetup *s);
void gtk_page_setup_set_orientation(GtkPageSetup *s, GtkPageOrientation o);
GtkPaperSize *gtk_page_setup_get_paper_size(GtkPageSetup *s);
void gtk_page_setup_set_paper_size(GtkPageSetup *s, GtkPaperSize *p);
void gtk_page_setup_set_paper_size_and_default_margins(GtkPageSetup *s, GtkPaperSize *p);
gdouble gtk_page_setup_get_top_margin(GtkPageSetup *s, GtkUnit u);
void gtk_page_setup_set_top_margin(GtkPageSetup *s, gdouble m, GtkUnit u);
gdouble gtk_page_setup_get_bottom_margin(GtkPageSetup *s, GtkUnit u);
void gtk_page_setup_set_bottom_margin(GtkPageSetup *s, gdouble m, GtkUnit u);
gdouble gtk_page_setup_get_left_margin(GtkPageSetup *s, GtkUnit u);
void gtk_page_setup_set_left_margin(GtkPageSetup *s, gdouble m, GtkUnit u);
gdouble gtk_page_setup_get_right_margin(GtkPageSetup *s, GtkUnit u);
void gtk_page_setup_set_right_margin(GtkPageSetup *s, gdouble m, GtkUnit u);
gdouble gtk_page_setup_get_paper_width(GtkPageSetup *s, GtkUnit u);
gdouble gtk_page_setup_get_paper_height(GtkPageSetup *s, GtkUnit u);
gdouble gtk_page_setup_get_page_width(GtkPageSetup *s, GtkUnit u);
gdouble gtk_page_setup_get_page_height(GtkPageSetup *s, GtkUnit u);
gboolean gtk_page_setup_load_file(GtkPageSetup *s, const gchar *f, GError **e);
gboolean gtk_page_setup_to_file(GtkPageSetup *s, const gchar *f, GError **e);
GtkPageSetup *gtk_page_setup_new_from_file(const gchar *f, GError **e);
gboolean gtk_page_setup_load_key_file(GtkPageSetup *s, gpointer kf, const gchar *g, GError **e);
gboolean gtk_page_setup_to_key_file(GtkPageSetup *s, gpointer kf, const gchar *g);
GtkPageSetup *gtk_page_setup_new_from_key_file(gpointer kf, const gchar *g, GError **e);
gpointer gtk_page_setup_to_gvariant(GtkPageSetup *s);
GtkPageSetup *gtk_page_setup_new_from_gvariant(gpointer v);
GType gtk_places_sidebar_get_type(void);
GtkWidget *gtk_places_sidebar_new(void);
gboolean gtk_places_sidebar_get_local_only(GtkPlacesSidebar *s);
void gtk_places_sidebar_set_local_only(GtkPlacesSidebar *s, gboolean v);
gpointer gtk_places_sidebar_get_location(GtkPlacesSidebar *s);
void gtk_places_sidebar_set_location(GtkPlacesSidebar *s, gpointer f);
GtkPlacesOpenFlags gtk_places_sidebar_get_open_flags(GtkPlacesSidebar *s);
void gtk_places_sidebar_set_open_flags(GtkPlacesSidebar *s, GtkPlacesOpenFlags f);
gpointer gtk_places_sidebar_get_nth_bookmark(GtkPlacesSidebar *s, gint n);
void gtk_places_sidebar_add_shortcut(GtkPlacesSidebar *s, gpointer loc);
void gtk_places_sidebar_remove_shortcut(GtkPlacesSidebar *s, gpointer loc);
gpointer gtk_places_sidebar_list_shortcuts(GtkPlacesSidebar *s);
void gtk_places_sidebar_set_drop_targets_visible(GtkPlacesSidebar *s, gboolean v, gpointer ctx);
GType gtk_im_context_get_type(void);
GType gtk_im_context_simple_get_type(void);
GType gtk_im_multicontext_get_type(void);
GtkIMContext *gtk_im_context_simple_new(void);
GtkIMContext *gtk_im_multicontext_new(void);
void gtk_im_context_set_client_window(GtkIMContext *c, gpointer w);
void gtk_im_context_get_preedit_string(GtkIMContext *c, gchar **str, gpointer attrs, gint *cursor);
gboolean gtk_im_context_filter_keypress(GtkIMContext *c, gpointer ev);
void gtk_im_context_focus_in(GtkIMContext *c);
void gtk_im_context_focus_out(GtkIMContext *c);
void gtk_im_context_reset(GtkIMContext *c);
void gtk_im_context_set_cursor_location(GtkIMContext *c, GdkRectangle *r);
void gtk_im_context_set_use_preedit(GtkIMContext *c, gboolean v);
void gtk_im_context_set_surrounding(GtkIMContext *c, const gchar *text, gint len, gint cursor_index);
gboolean gtk_im_context_get_surrounding(GtkIMContext *c, gchar **text, gint *cursor_index);
gboolean gtk_im_context_delete_surrounding(GtkIMContext *c, gint offset, gint n_chars);
void gtk_im_context_simple_add_table(GtkIMContextSimple *c, guint16 *data, gint max_seq_len, gint n_seqs);
void gtk_im_context_simple_add_compose_file(GtkIMContextSimple *c, const gchar *f);
const gchar *gtk_im_multicontext_get_context_id(GtkIMContext *c);
void gtk_im_multicontext_set_context_id(GtkIMContext *c, const gchar *id);
void gtk_im_multicontext_append_menuitems(GtkIMContext *c, gpointer box);
GType gtk_about_dialog_get_type(void);
gchar **gtk_about_dialog_get_artists(GtkAboutDialog *a);
void gtk_about_dialog_set_artists(GtkAboutDialog *a, const gchar **v);
gchar **gtk_about_dialog_get_authors(GtkAboutDialog *a);
gchar **gtk_about_dialog_get_documenters(GtkAboutDialog *a);
void gtk_about_dialog_set_documenters(GtkAboutDialog *a, const gchar **v);
const gchar *gtk_about_dialog_get_translator_credits(GtkAboutDialog *a);
void gtk_about_dialog_set_translator_credits(GtkAboutDialog *a, const gchar *t);
void gtk_about_dialog_add_credit_section(GtkAboutDialog *a, const gchar *name, const gchar **people);
GtkLicense gtk_about_dialog_get_license_type(GtkAboutDialog *a);
void gtk_about_dialog_set_license_type(GtkAboutDialog *a, GtkLicense l);
gpointer gtk_about_dialog_get_logo(GtkAboutDialog *a);
void gtk_about_dialog_set_logo(GtkAboutDialog *a, gpointer pb);
const gchar *gtk_about_dialog_get_logo_icon_name(GtkAboutDialog *a);
GType gtk_editable_get_type(void);
void gtk_editable_insert_text(GtkEditable *e, const gchar *text, gint len, gint *pos);
void gtk_editable_delete_text(GtkEditable *e, gint start, gint end);
gchar *gtk_editable_get_chars(GtkEditable *e, gint start, gint end);
void gtk_editable_set_position(GtkEditable *e, gint pos);
gint gtk_editable_get_position(GtkEditable *e);
void gtk_editable_select_region(GtkEditable *e, gint start, gint end);
gboolean gtk_editable_get_selection_bounds(GtkEditable *e, gint *start, gint *end);
void gtk_editable_cut_clipboard(GtkEditable *e);
void gtk_editable_copy_clipboard(GtkEditable *e);
void gtk_editable_paste_clipboard(GtkEditable *e);
void gtk_editable_delete_selection(GtkEditable *e);
gboolean gtk_editable_get_editable(GtkEditable *e);



/* Round 43: autogenerated remaining prototypes */
typedef int GActionGroup;
typedef int GIcon;
typedef int GListModel;
typedef int GMarkupParser;
typedef int GMenuModel;
typedef int GMountOperation;
typedef int GOptionEntry;
typedef int GOptionGroup;
typedef int GPermission;
typedef int GTokenType;
typedef int GVariant;
typedef int GdkGLContext;
typedef int GtkActionable;
typedef int GtkBindingSet;
typedef int GtkBuildable;
typedef int GtkColorChooser;
typedef int GtkCssSectionType;
typedef struct _GtkEventController GtkEventController;
typedef GtkEventController GtkEventControllerKey;
typedef GtkEventController GtkEventControllerMotion;
typedef GtkEventController GtkEventControllerScroll;
typedef enum { GTK_EVENT_CONTROLLER_SCROLL_NONE = 0, GTK_EVENT_CONTROLLER_SCROLL_VERTICAL = 1 << 0, GTK_EVENT_CONTROLLER_SCROLL_HORIZONTAL = 1 << 1, GTK_EVENT_CONTROLLER_SCROLL_DISCRETE = 1 << 2, GTK_EVENT_CONTROLLER_SCROLL_KINETIC = 1 << 3 } GtkEventControllerScrollFlags;
typedef GtkWidget *(*GtkFlowBoxCreateWidgetFunc)(gpointer item, gpointer user_data);
typedef gboolean (*GtkFlowBoxFilterFunc)(GtkFlowBoxChild *child, gpointer user_data);
typedef void (*GtkFlowBoxForeachFunc)(GtkFlowBox *box, GtkFlowBoxChild *child, gpointer user_data);
typedef gint (*GtkFlowBoxSortFunc)(GtkFlowBoxChild *child1, GtkFlowBoxChild *child2, gpointer user_data);
typedef GtkWidget GtkGLArea;
typedef int GtkInvisible;
typedef int GtkKeySnoopFunc;
typedef GtkWidget *(*GtkListBoxCreateWidgetFunc)(gpointer item, gpointer user_data);
typedef gboolean (*GtkListBoxFilterFunc)(GtkListBoxRow *row, gpointer user_data);
typedef void (*GtkListBoxForeachFunc)(GtkListBox *box, GtkListBoxRow *row, gpointer user_data);
typedef gint (*GtkListBoxSortFunc)(GtkListBoxRow *row1, GtkListBoxRow *row2, gpointer user_data);
typedef void (*GtkListBoxUpdateHeaderFunc)(GtkListBoxRow *row, GtkListBoxRow *before, gpointer user_data);
typedef int GtkLockButton;
typedef int GtkMountOperation;
typedef int GtkNativeDialog;
typedef int GtkOffscreenWindow;
typedef int GtkOrientable;
typedef int GtkPadActionEntry;
typedef int GtkPadActionType;
typedef int GtkPadController;
typedef int GtkPageSetupDoneFunc;
typedef enum { GTK_PHASE_NONE, GTK_PHASE_CAPTURE, GTK_PHASE_BUBBLE, GTK_PHASE_TARGET } GtkPropagationPhase;
typedef int GtkRcPropertyParser;
typedef int GtkRequestedSize;
typedef int GtkRevealerTransitionType;
typedef int GtkScrollable;
typedef int GtkScrollablePolicy;
typedef int GtkSettingsValue;
typedef int GtkShortcutLabel;
typedef int GtkStyleProperties;
typedef int PangoDirection;
typedef int PangoEllipsizeMode;
void gtk_accessible_connect_widget_destroyed (GtkAccessible *accessible);
GtkWidget *gtk_accessible_get_widget (GtkAccessible *accessible);
void gtk_accessible_set_widget (GtkAccessible *accessible, GtkWidget *widget);
GType gtk_action_bar_get_type (void);
const gchar * gtk_actionable_get_action_name (GtkActionable *actionable);
GVariant * gtk_actionable_get_action_target_value (GtkActionable *actionable);
GType gtk_actionable_get_type (void);
void gtk_actionable_set_action_name (GtkActionable *actionable, const gchar *action_name);
void gtk_actionable_set_action_target (GtkActionable *actionable, const gchar *format_string, ...);
void gtk_actionable_set_action_target_value (GtkActionable *actionable, GVariant *target_value);
void gtk_actionable_set_detailed_action_name (GtkActionable *actionable, const gchar *detailed_action_name);
gboolean gtk_alternative_dialog_button_order (GdkScreen *screen);
GType gtk_aspect_frame_get_type (void);
GType gtk_bin_get_type (void);
void gtk_binding_entry_add_signal (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers, const gchar *signal_name, guint n_args, ...);
GTokenType gtk_binding_entry_add_signal_from_string (GtkBindingSet *binding_set, const gchar *signal_desc);
void gtk_binding_entry_add_signall (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers, const gchar *signal_name, GSList *binding_args);
void gtk_binding_entry_remove (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers);
void gtk_binding_entry_skip (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers);
gboolean gtk_binding_set_activate (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers, GObject *object);
GtkBindingSet *gtk_binding_set_by_class (gpointer object_class);
GtkBindingSet *gtk_binding_set_find (const gchar *set_name);
GtkBindingSet *gtk_binding_set_new (const gchar *set_name);
gboolean gtk_bindings_activate (GObject *object, guint keyval, GdkModifierType modifiers);
gboolean gtk_bindings_activate_event (GObject *object, GdkEventKey *event);
GtkBaselinePosition gtk_box_get_baseline_position (GtkBox *box);
GtkWidget *gtk_box_get_center_widget (GtkBox *box);
GType gtk_box_get_type (void);
void gtk_box_query_child_packing (GtkBox *box, GtkWidget *child, gboolean *expand, gboolean *fill, guint *padding, GtkPackType *pack_type);
void gtk_box_reorder_child (GtkBox *box, GtkWidget *child, gint position);
void gtk_box_set_baseline_position (GtkBox *box, GtkBaselinePosition position);
void gtk_box_set_center_widget (GtkBox *box, GtkWidget *widget);
void gtk_box_set_child_packing (GtkBox *box, GtkWidget *child, gboolean expand, gboolean fill, guint padding, GtkPackType pack_type);
void gtk_buildable_add_child (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *type);
GObject * gtk_buildable_construct_child (GtkBuildable *buildable, GtkBuilder *builder, const gchar *name);
void gtk_buildable_custom_finished (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *tagname, gpointer data);
void gtk_buildable_custom_tag_end (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *tagname, gpointer *data);
gboolean gtk_buildable_custom_tag_start (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *tagname, GMarkupParser *parser, gpointer *data);
GObject * gtk_buildable_get_internal_child (GtkBuildable *buildable, GtkBuilder *builder, const gchar *childname);
const gchar * gtk_buildable_get_name (GtkBuildable *buildable);
GType gtk_buildable_get_type (void);
void gtk_buildable_parser_finished (GtkBuildable *buildable, GtkBuilder *builder);
void gtk_buildable_set_buildable_property (GtkBuildable *buildable, GtkBuilder *builder, const gchar *name, const GValue *value);
void gtk_buildable_set_name (GtkBuildable *buildable, const gchar *name);
gboolean gtk_cairo_should_draw_window (cairo_t *cr, GdkWindow *window);
void gtk_cairo_transform_to_window (cairo_t *cr, GtkWidget *widget, GdkWindow *window);
gint gtk_calendar_get_detail_height_rows (GtkCalendar *calendar);
gint gtk_calendar_get_detail_width_chars (GtkCalendar *calendar);
GType gtk_calendar_get_type (void);
void gtk_calendar_set_detail_height_rows (GtkCalendar *calendar, gint rows);
void gtk_calendar_set_detail_width_chars (GtkCalendar *calendar, gint chars);
GType gtk_check_button_get_type (void);
const gchar* gtk_check_version (guint required_major, guint required_minor, guint required_micro);
GType gtk_color_button_get_type (void);
void gtk_color_chooser_add_palette (GtkColorChooser *chooser, GtkOrientation orientation, gint colors_per_line, gint n_colors, GdkRGBA *colors);
GType gtk_color_chooser_dialog_get_type (void);
GtkWidget * gtk_color_chooser_dialog_new (const gchar *title, GtkWindow *parent);
void gtk_color_chooser_get_rgba (GtkColorChooser *chooser, GdkRGBA *color);
GType gtk_color_chooser_get_type (void);
gboolean gtk_color_chooser_get_use_alpha (GtkColorChooser *chooser);
void gtk_color_chooser_set_rgba (GtkColorChooser *chooser, const GdkRGBA *color);
void gtk_color_chooser_set_use_alpha (GtkColorChooser *chooser, gboolean use_alpha);
GType gtk_color_chooser_widget_get_type (void);
GtkWidget * gtk_color_chooser_widget_new (void);
GType gtk_combo_box_text_get_type (void);
guint gtk_css_section_get_end_line (const GtkCssSection *section);
guint gtk_css_section_get_end_position (const GtkCssSection *section);
GFile * gtk_css_section_get_file (const GtkCssSection *section);
GtkCssSection * gtk_css_section_get_parent (const GtkCssSection *section);
GtkCssSectionType gtk_css_section_get_section_type (const GtkCssSection *section);
guint gtk_css_section_get_start_line (const GtkCssSection *section);
guint gtk_css_section_get_start_position (const GtkCssSection *section);
GType gtk_css_section_get_type (void);
GtkCssSection * gtk_css_section_ref (GtkCssSection *section);
void gtk_css_section_unref (GtkCssSection *section);
void gtk_device_grab_add (GtkWidget *widget, GdkDevice *device, gboolean block_others);
void gtk_device_grab_remove (GtkWidget *widget, GdkDevice *device);
void gtk_dialog_add_buttons (GtkDialog *dialog, const gchar *first_button_text, ...);
GtkWidget * gtk_dialog_get_header_bar (GtkDialog *dialog);
gint gtk_dialog_get_response_for_widget (GtkDialog *dialog, GtkWidget *widget);
GType gtk_dialog_get_type (void);
GtkWidget* gtk_dialog_get_widget_for_response (GtkDialog *dialog, gint response_id);
void gtk_dialog_set_alternative_button_order (GtkDialog *dialog, gint first_response_id, ...);
void gtk_dialog_set_response_sensitive (GtkDialog *dialog, gint response_id, gboolean setting);
void gtk_disable_setlocale (void);
gint gtk_distribute_natural_allocation (gint extra_space, guint n_requested_sizes, GtkRequestedSize *sizes);
void gtk_draw_insertion_cursor (GtkWidget *widget, cairo_t *cr, const GdkRectangle *location, gboolean is_primary, GtkTextDirection direction, gboolean draw_arrow);
GType gtk_drawing_area_get_type (void);
GType gtk_event_box_get_type (void);
GtkPropagationPhase gtk_event_controller_get_propagation_phase (GtkEventController *controller);
GType gtk_event_controller_get_type (void);
GtkWidget * gtk_event_controller_get_widget (GtkEventController *controller);
gboolean gtk_event_controller_handle_event (GtkEventController *controller, const GdkEvent *event);
gboolean gtk_event_controller_key_forward (GtkEventControllerKey *controller, GtkWidget *widget);
guint gtk_event_controller_key_get_group (GtkEventControllerKey *controller);
GtkIMContext * gtk_event_controller_key_get_im_context (GtkEventControllerKey *controller);
GType gtk_event_controller_key_get_type (void);
GtkEventController *gtk_event_controller_key_new (GtkWidget *widget);
void gtk_event_controller_key_set_im_context (GtkEventControllerKey *controller, GtkIMContext *im_context);
GType gtk_event_controller_motion_get_type (void);
GtkEventController *gtk_event_controller_motion_new (GtkWidget *widget);
void gtk_event_controller_reset (GtkEventController *controller);
GtkEventControllerScrollFlags gtk_event_controller_scroll_get_flags (GtkEventControllerScroll *scroll);
GType gtk_event_controller_scroll_get_type (void);
GtkEventController *gtk_event_controller_scroll_new (GtkWidget *widget, GtkEventControllerScrollFlags flags);
void gtk_event_controller_scroll_set_flags (GtkEventControllerScroll *scroll, GtkEventControllerScrollFlags flags);
void gtk_event_controller_set_propagation_phase (GtkEventController *controller, GtkPropagationPhase phase);
gboolean gtk_false (void);
GType gtk_fixed_get_type (void);
void gtk_flow_box_bind_model (GtkFlowBox *box, GListModel *model, GtkFlowBoxCreateWidgetFunc create_widget_func, gpointer user_data, GDestroyNotify user_data_free_func);
void gtk_flow_box_child_changed (GtkFlowBoxChild *child);
GType gtk_flow_box_child_get_type (void);
gboolean gtk_flow_box_child_is_selected (GtkFlowBoxChild *child);
gboolean gtk_flow_box_get_activate_on_single_click (GtkFlowBox *box);
guint gtk_flow_box_get_column_spacing (GtkFlowBox *box);
guint gtk_flow_box_get_max_children_per_line (GtkFlowBox *box);
guint gtk_flow_box_get_min_children_per_line (GtkFlowBox *box);
guint gtk_flow_box_get_row_spacing (GtkFlowBox *box);
GType gtk_flow_box_get_type (void);
void gtk_flow_box_selected_foreach (GtkFlowBox *box, GtkFlowBoxForeachFunc func, gpointer data);
void gtk_flow_box_set_activate_on_single_click (GtkFlowBox *box, gboolean single);
void gtk_flow_box_set_filter_func (GtkFlowBox *box, GtkFlowBoxFilterFunc filter_func, gpointer user_data, GDestroyNotify destroy);
void gtk_flow_box_set_hadjustment (GtkFlowBox *box, GtkAdjustment *adjustment);
void gtk_flow_box_set_sort_func (GtkFlowBox *box, GtkFlowBoxSortFunc sort_func, gpointer user_data, GDestroyNotify destroy);
void gtk_flow_box_set_vadjustment (GtkFlowBox *box, GtkAdjustment *adjustment);
void gtk_frame_get_label_align (GtkFrame *frame, gfloat *xalign, gfloat *yalign);
GtkWidget *gtk_frame_get_label_widget (GtkFrame *frame);
GtkShadowType gtk_frame_get_shadow_type (GtkFrame *frame);
GType gtk_frame_get_type (void);
void gtk_frame_set_label_widget (GtkFrame *frame, GtkWidget *label_widget);
guint gtk_get_binary_age (void);
GdkEvent * gtk_get_current_event (void);
GdkDevice *gtk_get_current_event_device (void);
gboolean gtk_get_current_event_state (GdkModifierType *state);
guint32 gtk_get_current_event_time (void);
PangoLanguage *gtk_get_default_language (void);
GtkWidget *gtk_get_event_widget (GdkEvent *event);
guint gtk_get_interface_age (void);
GtkTextDirection gtk_get_locale_direction (void);
guint gtk_get_major_version (void);
guint gtk_get_micro_version (void);
guint gtk_get_minor_version (void);
GOptionGroup *gtk_get_option_group (gboolean open_default_display);
void gtk_gl_area_attach_buffers (GtkGLArea *area);
gboolean gtk_gl_area_get_auto_render (GtkGLArea *area);
GdkGLContext * gtk_gl_area_get_context (GtkGLArea *area);
GError * gtk_gl_area_get_error (GtkGLArea *area);
gboolean gtk_gl_area_get_has_alpha (GtkGLArea *area);
gboolean gtk_gl_area_get_has_depth_buffer (GtkGLArea *area);
gboolean gtk_gl_area_get_has_stencil_buffer (GtkGLArea *area);
void gtk_gl_area_get_required_version (GtkGLArea *area, gint *major, gint *minor);
GType gtk_gl_area_get_type (void);
gboolean gtk_gl_area_get_use_es (GtkGLArea *area);
void gtk_gl_area_make_current (GtkGLArea *area);
GtkWidget * gtk_gl_area_new (void);
void gtk_gl_area_queue_render (GtkGLArea *area);
void gtk_gl_area_set_auto_render (GtkGLArea *area, gboolean auto_render);
void gtk_gl_area_set_error (GtkGLArea *area, const GError *error);
void gtk_gl_area_set_has_alpha (GtkGLArea *area, gboolean has_alpha);
void gtk_gl_area_set_has_depth_buffer (GtkGLArea *area, gboolean has_depth_buffer);
void gtk_gl_area_set_has_stencil_buffer (GtkGLArea *area, gboolean has_stencil_buffer);
void gtk_gl_area_set_required_version (GtkGLArea *area, gint major, gint minor);
void gtk_gl_area_set_use_es (GtkGLArea *area, gboolean use_es);
void gtk_grab_add (GtkWidget *widget);
GtkWidget* gtk_grab_get_current (void);
void gtk_grab_remove (GtkWidget *widget);
GtkWidget *gtk_header_bar_get_custom_title (GtkHeaderBar *bar);
const gchar *gtk_header_bar_get_decoration_layout (GtkHeaderBar *bar);
gboolean gtk_header_bar_get_has_subtitle (GtkHeaderBar *bar);
gboolean gtk_header_bar_get_show_close_button (GtkHeaderBar *bar);
GType gtk_header_bar_get_type (void);
void gtk_header_bar_set_has_subtitle (GtkHeaderBar *bar, gboolean setting);
void gtk_hsv_to_rgb (gdouble h, gdouble s, gdouble v, gdouble *r, gdouble *g, gdouble *b);
void gtk_image_set_from_animation (GtkImage *image, GdkPixbufAnimation *animation);
void gtk_image_set_from_gicon (GtkImage *image, GIcon *icon, GtkIconSize size);
void gtk_image_set_from_icon_set (GtkImage *image, GtkIconSet *icon_set, GtkIconSize size);
void gtk_image_set_from_pixbuf (GtkImage *image, GdkPixbuf *pixbuf);
void gtk_image_set_from_resource (GtkImage *image, const gchar *resource_path);
void gtk_image_set_from_stock (GtkImage *image, const gchar *stock_id, GtkIconSize size);
void gtk_image_set_from_surface (GtkImage *image, cairo_surface_t *surface);
void gtk_info_bar_add_buttons (GtkInfoBar *info_bar, const gchar *first_button_text, ...);
GType gtk_info_bar_get_type (void);
void gtk_init_abi_check (int *argc, char ***argv, int num_checks, size_t sizeof_GtkWindow, size_t sizeof_GtkBox);
gboolean gtk_init_check_abi_check (int *argc, char ***argv, int num_checks, size_t sizeof_GtkWindow, size_t sizeof_GtkBox);
gboolean gtk_init_with_args (gint *argc, gchar ***argv, const gchar *parameter_string, const GOptionEntry *entries, const gchar *translation_domain, GError **error);
GdkScreen* gtk_invisible_get_screen (GtkInvisible *invisible);
GType gtk_invisible_get_type (void);
GtkWidget* gtk_invisible_new (void);
GtkWidget* gtk_invisible_new_for_screen (GdkScreen *screen);
void gtk_invisible_set_screen (GtkInvisible *invisible, GdkScreen *screen);
guint gtk_key_snooper_install (GtkKeySnoopFunc snooper, gpointer func_data);
void gtk_key_snooper_remove (guint snooper_handler_id);
GdkWindow* gtk_layout_get_bin_window (GtkLayout *layout);
GType gtk_layout_get_type (void);
void gtk_layout_set_hadjustment (GtkLayout *layout, GtkAdjustment *adjustment);
void gtk_layout_set_vadjustment (GtkLayout *layout, GtkAdjustment *adjustment);
gboolean gtk_level_bar_get_inverted (GtkLevelBar *self);
GType gtk_level_bar_get_type (void);
void gtk_level_bar_set_inverted (GtkLevelBar *self, gboolean inverted);
GType gtk_link_button_get_type (void);
void gtk_list_box_bind_model (GtkListBox *box, GListModel *model, GtkListBoxCreateWidgetFunc create_widget_func, gpointer user_data, GDestroyNotify user_data_free_func);
void gtk_list_box_drag_highlight_row (GtkListBox *box, GtkListBoxRow *row);
void gtk_list_box_drag_unhighlight_row (GtkListBox *box);
GtkAdjustment *gtk_list_box_get_adjustment (GtkListBox *box);
GType gtk_list_box_get_type (void);
void gtk_list_box_invalidate_headers (GtkListBox *box);
GType gtk_list_box_row_get_type (void);
gboolean gtk_list_box_row_is_selected (GtkListBoxRow *row);
void gtk_list_box_selected_foreach (GtkListBox *box, GtkListBoxForeachFunc func, gpointer data);
void gtk_list_box_set_adjustment (GtkListBox *box, GtkAdjustment *adjustment);
void gtk_list_box_set_filter_func (GtkListBox *box, GtkListBoxFilterFunc filter_func, gpointer user_data, GDestroyNotify destroy);
void gtk_list_box_set_header_func (GtkListBox *box, GtkListBoxUpdateHeaderFunc update_header, gpointer user_data, GDestroyNotify destroy);
void gtk_list_box_set_sort_func (GtkListBox *box, GtkListBoxSortFunc sort_func, gpointer user_data, GDestroyNotify destroy);
GType gtk_list_store_get_type (void);
void gtk_list_store_insert_after (GtkListStore *list_store, GtkTreeIter *iter, GtkTreeIter *sibling);
void gtk_list_store_insert_before (GtkListStore *list_store, GtkTreeIter *iter, GtkTreeIter *sibling);
void gtk_list_store_insert_with_valuesv (GtkListStore *list_store, GtkTreeIter *iter, gint position, gint *columns, GValue *values, gint n_values);
void gtk_list_store_move_after (GtkListStore *store, GtkTreeIter *iter, GtkTreeIter *position);
void gtk_list_store_move_before (GtkListStore *store, GtkTreeIter *iter, GtkTreeIter *position);
void gtk_list_store_reorder (GtkListStore *store, gint *new_order);
void gtk_list_store_set_column_types (GtkListStore *list_store, gint n_columns, GType *types);
void gtk_list_store_set_valist (GtkListStore *list_store, GtkTreeIter *iter, va_list var_args);
void gtk_list_store_set_valuesv (GtkListStore *list_store, GtkTreeIter *iter, gint *columns, GValue *values, gint n_values);
void gtk_list_store_swap (GtkListStore *store, GtkTreeIter *a, GtkTreeIter *b);
GPermission *gtk_lock_button_get_permission (GtkLockButton *button);
GType gtk_lock_button_get_type (void);
GtkWidget *gtk_lock_button_new (GPermission *permission);
void gtk_lock_button_set_permission (GtkLockButton *button, GPermission *permission);
void gtk_main_do_event (GdkEvent *event);
guint gtk_main_level (void);
void gtk_menu_shell_bind_model (GtkMenuShell *menu_shell, GMenuModel *model, const gchar *action_namespace, gboolean with_separators);
void gtk_menu_shell_deselect (GtkMenuShell *menu_shell);
gboolean gtk_menu_shell_get_take_focus (GtkMenuShell *menu_shell);
void gtk_message_dialog_format_secondary_markup (GtkMessageDialog *message_dialog, const gchar *message_format, ...);
GtkWidget * gtk_message_dialog_get_image (GtkMessageDialog *dialog);
GtkWidget *gtk_message_dialog_get_message_area (GtkMessageDialog *message_dialog);
GType gtk_message_dialog_get_type (void);
void gtk_message_dialog_set_image (GtkMessageDialog *dialog, GtkWidget *image);
GType gtk_model_button_get_type (void);
GtkWidget * gtk_model_button_new (void);
GtkWindow * gtk_mount_operation_get_parent (GtkMountOperation *op);
GdkScreen *gtk_mount_operation_get_screen (GtkMountOperation *op);
GType gtk_mount_operation_get_type (void);
gboolean gtk_mount_operation_is_showing (GtkMountOperation *op);
GMountOperation *gtk_mount_operation_new (GtkWindow *parent);
void gtk_mount_operation_set_parent (GtkMountOperation *op, GtkWindow *parent);
void gtk_mount_operation_set_screen (GtkMountOperation *op, GdkScreen *screen);
void gtk_native_dialog_destroy (GtkNativeDialog *self);
gboolean gtk_native_dialog_get_modal (GtkNativeDialog *self);
const char * gtk_native_dialog_get_title (GtkNativeDialog *self);
GtkWindow * gtk_native_dialog_get_transient_for (GtkNativeDialog *self);
gboolean gtk_native_dialog_get_visible (GtkNativeDialog *self);
void gtk_native_dialog_hide (GtkNativeDialog *self);
gint gtk_native_dialog_run (GtkNativeDialog *self);
void gtk_native_dialog_set_modal (GtkNativeDialog *self, gboolean modal);
void gtk_native_dialog_set_title (GtkNativeDialog *self, const char *title);
void gtk_native_dialog_set_transient_for (GtkNativeDialog *self, GtkWindow *parent);
void gtk_native_dialog_show (GtkNativeDialog *self);
GdkPixbuf *gtk_offscreen_window_get_pixbuf (GtkOffscreenWindow *offscreen);
cairo_surface_t *gtk_offscreen_window_get_surface (GtkOffscreenWindow *offscreen);
GType gtk_offscreen_window_get_type (void);
GtkWidget *gtk_offscreen_window_new (void);
GtkOrientation gtk_orientable_get_orientation (GtkOrientable *orientable);
GType gtk_orientable_get_type (void);
void gtk_orientable_set_orientation (GtkOrientable *orientable, GtkOrientation orientation);
gboolean gtk_overlay_get_overlay_pass_through (GtkOverlay *overlay, GtkWidget *widget);
GType gtk_overlay_get_type (void);
void gtk_overlay_reorder_overlay (GtkOverlay *overlay, GtkWidget *child, int index_);
GType gtk_pad_controller_get_type (void);
GtkPadController *gtk_pad_controller_new (GtkWindow *window, GActionGroup *group, GdkDevice *pad);
void gtk_pad_controller_set_action (GtkPadController *controller, GtkPadActionType type, gint index, gint mode, const gchar *label, const gchar *action_name);
void gtk_pad_controller_set_action_entries (GtkPadController *controller, const GtkPadActionEntry *entries, gint n_entries);
GdkWindow * gtk_paned_get_handle_window (GtkPaned *paned);
GType gtk_paned_get_type (void);
gboolean gtk_parse_args (int *argc, char ***argv);
void gtk_popover_bind_model (GtkPopover *popover, GMenuModel *model, const gchar *action_namespace);
GtkWidget * gtk_popover_get_default_widget (GtkPopover *popover);
gboolean gtk_popover_get_transitions_enabled (GtkPopover *popover);
GType gtk_popover_get_type (void);
GType gtk_popover_menu_get_type (void);
GtkWidget * gtk_popover_new_from_model (GtkWidget *relative_to, GMenuModel *model);
void gtk_popover_set_default_widget (GtkPopover *popover, GtkWidget *widget);
GtkPageSetup *gtk_print_run_page_setup_dialog (GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings);
void gtk_print_run_page_setup_dialog_async (GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings, GtkPageSetupDoneFunc done_cb, gpointer data);
PangoEllipsizeMode gtk_progress_bar_get_ellipsize (GtkProgressBar *pbar);
gboolean gtk_progress_bar_get_inverted (GtkProgressBar *pbar);
gdouble gtk_progress_bar_get_pulse_step (GtkProgressBar *pbar);
gboolean gtk_progress_bar_get_show_text (GtkProgressBar *pbar);
const gchar * gtk_progress_bar_get_text (GtkProgressBar *pbar);
GType gtk_progress_bar_get_type (void);
void gtk_progress_bar_set_ellipsize (GtkProgressBar *pbar, PangoEllipsizeMode mode);
void gtk_progress_bar_set_pulse_step (GtkProgressBar *pbar, gdouble fraction);
void gtk_propagate_event (GtkWidget *widget, GdkEvent *event);
GType gtk_radio_button_get_type (void);
void gtk_radio_button_join_group (GtkRadioButton *radio_button, GtkRadioButton *group_source);
GtkWidget* gtk_radio_button_new_with_mnemonic_from_widget (GtkRadioButton *radio_group_member, const gchar *label);
gboolean gtk_rc_property_parse_border (const GParamSpec *pspec, const GString *gstring, GValue *property_value);
gboolean gtk_rc_property_parse_color (const GParamSpec *pspec, const GString *gstring, GValue *property_value);
gboolean gtk_rc_property_parse_enum (const GParamSpec *pspec, const GString *gstring, GValue *property_value);
gboolean gtk_rc_property_parse_flags (const GParamSpec *pspec, const GString *gstring, GValue *property_value);
gboolean gtk_rc_property_parse_requisition (const GParamSpec *pspec, const GString *gstring, GValue *property_value);
void gtk_render_activity (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_arrow (GtkStyleContext *context, cairo_t *cr, gdouble angle, gdouble x, gdouble y, gdouble size);
void gtk_render_background (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_background_get_clip (GtkStyleContext *context, gdouble x, gdouble y, gdouble width, gdouble height, GdkRectangle *out_clip);
void gtk_render_check (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_expander (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_extension (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height, GtkPositionType gap_side);
void gtk_render_focus (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_frame (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_frame_gap (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height, GtkPositionType gap_side, gdouble xy0_gap, gdouble xy1_gap);
void gtk_render_handle (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_icon (GtkStyleContext *context, cairo_t *cr, GdkPixbuf *pixbuf, gdouble x, gdouble y);
GdkPixbuf * gtk_render_icon_pixbuf (GtkStyleContext *context, const GtkIconSource *source, GtkIconSize size);
void gtk_render_icon_surface (GtkStyleContext *context, cairo_t *cr, cairo_surface_t *surface, gdouble x, gdouble y);
void gtk_render_insertion_cursor (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, PangoLayout *layout, int index, PangoDirection direction);
void gtk_render_layout (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, PangoLayout *layout);
void gtk_render_line (GtkStyleContext *context, cairo_t *cr, gdouble x0, gdouble y0, gdouble x1, gdouble y1);
void gtk_render_option (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height);
void gtk_render_slider (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height, GtkOrientation orientation);
gboolean gtk_revealer_get_child_revealed (GtkRevealer *revealer);
guint gtk_revealer_get_transition_duration (GtkRevealer *revealer);
GtkRevealerTransitionType gtk_revealer_get_transition_type (GtkRevealer *revealer);
GType gtk_revealer_get_type (void);
void gtk_rgb_to_hsv (gdouble r, gdouble g, gdouble b, gdouble *h, gdouble *s, gdouble *v);
gboolean gtk_scrollable_get_border (GtkScrollable *scrollable, GtkBorder *border);
GtkAdjustment *gtk_scrollable_get_hadjustment (GtkScrollable *scrollable);
GtkScrollablePolicy gtk_scrollable_get_hscroll_policy (GtkScrollable *scrollable);
GType gtk_scrollable_get_type (void);
GtkAdjustment *gtk_scrollable_get_vadjustment (GtkScrollable *scrollable);
GtkScrollablePolicy gtk_scrollable_get_vscroll_policy (GtkScrollable *scrollable);
void gtk_scrollable_set_hadjustment (GtkScrollable *scrollable, GtkAdjustment *hadjustment);
void gtk_scrollable_set_hscroll_policy (GtkScrollable *scrollable, GtkScrollablePolicy policy);
void gtk_scrollable_set_vadjustment (GtkScrollable *scrollable, GtkAdjustment *vadjustment);
void gtk_scrollable_set_vscroll_policy (GtkScrollable *scrollable, GtkScrollablePolicy policy);
GType gtk_scrollbar_get_type (void);
GtkWidget * gtk_scrollbar_new (GtkOrientation orientation, GtkAdjustment *adjustment);
GType gtk_search_bar_get_type (void);
GType gtk_search_entry_get_type (void);
gboolean gtk_search_entry_handle_event (GtkSearchEntry *entry, GdkEvent *event);
GType gtk_separator_get_type (void);
GType gtk_separator_menu_item_get_type (void);
GType gtk_separator_tool_item_get_type (void);
void gtk_set_debug_flags (guint flags);
GtkSettings* gtk_settings_get_default (void);
GtkSettings* gtk_settings_get_for_screen (GdkScreen *screen);
GType gtk_settings_get_type (void);
void gtk_settings_install_property (GParamSpec *pspec);
void gtk_settings_install_property_parser (GParamSpec *pspec, GtkRcPropertyParser parser);
void gtk_settings_reset_property (GtkSettings *settings, const gchar *name);
void gtk_settings_set_double_property (GtkSettings *settings, const gchar *name, gdouble v_double, const gchar *origin);
void gtk_settings_set_long_property (GtkSettings *settings, const gchar *name, glong v_long, const gchar *origin);
void gtk_settings_set_property_value (GtkSettings *settings, const gchar *name, const GtkSettingsValue *svalue);
void gtk_settings_set_string_property (GtkSettings *settings, const gchar *name, const gchar *v_string, const gchar *origin);
const gchar *gtk_shortcut_label_get_accelerator (GtkShortcutLabel *self);
const gchar *gtk_shortcut_label_get_disabled_text (GtkShortcutLabel *self);
GType gtk_shortcut_label_get_type (void);
GtkWidget *gtk_shortcut_label_new (const gchar *accelerator);
void gtk_shortcut_label_set_accelerator (GtkShortcutLabel *self, const gchar *accelerator);
void gtk_shortcut_label_set_disabled_text (GtkShortcutLabel *self, const gchar *disabled_text);
GType gtk_shortcuts_group_get_type (void);
GType gtk_shortcuts_section_get_type (void);
GType gtk_shortcuts_shortcut_get_type (void);
GType gtk_shortcuts_window_get_type (void);
void gtk_show_about_dialog (GtkWindow *parent, const gchar *first_property_name, ...);
gboolean gtk_show_uri (GdkScreen *screen, const gchar *uri, guint32 timestamp, GError **error);
gboolean gtk_show_uri_on_window (GtkWindow *parent, const char *uri, guint32 timestamp, GError **error);
gboolean gtk_size_group_get_ignore_hidden (GtkSizeGroup *size_group);
GType gtk_size_group_get_type (void);
void gtk_size_group_set_ignore_hidden (GtkSizeGroup *size_group, gboolean ignore_hidden);
void gtk_spin_button_set_adjustment (GtkSpinButton *spin_button, GtkAdjustment *adjustment);
GType gtk_spinner_get_type (void);
GType gtk_statusbar_get_type (void);
GtkIconFactory * gtk_style_provider_get_icon_factory (GtkStyleProvider *provider, GtkWidgetPath *path);
GtkStyleProperties *gtk_style_provider_get_style (GtkStyleProvider *provider, GtkWidgetPath *path);
gboolean gtk_style_provider_get_style_property (GtkStyleProvider *provider, GtkWidgetPath *path, GtkStateFlags state, GParamSpec *pspec, GValue *value);
GType gtk_style_provider_get_type (void);
GType gtk_switch_get_type (void);
GtkWidget* gtk_test_create_simple_window (const gchar *window_title, const gchar *dialog_text);
GtkWidget* gtk_test_create_widget (GType widget_type, const gchar *first_property_name, ...);
GtkWidget* gtk_test_display_button_window (const gchar *window_title, const gchar *dialog_text, ...);
GtkWidget* gtk_test_find_label (GtkWidget *widget, const gchar *label_pattern);
GtkWidget* gtk_test_find_sibling (GtkWidget *base_widget, GType widget_type);
GtkWidget* gtk_test_find_widget (GtkWidget *widget, const gchar *label_pattern, GType widget_type);
void gtk_test_init (int *argcp, char ***argvp, ...);
const GType* gtk_test_list_all_types (guint *n_types);
void gtk_test_register_all_types (void);
double gtk_test_slider_get_value (GtkWidget *widget);
void gtk_test_slider_set_perc (GtkWidget *widget, double percentage);
gboolean gtk_test_spin_button_click (GtkSpinButton *spinner, guint button, gboolean upwards);
gchar* gtk_test_text_get (GtkWidget *widget);
void gtk_test_text_set (GtkWidget *widget, const gchar *string);
gboolean gtk_test_widget_click (GtkWidget *widget, guint button, GdkModifierType modifiers);
gboolean gtk_test_widget_send_key (GtkWidget *widget, guint keyval, GdkModifierType modifiers);
void gtk_test_widget_wait_for_draw (GtkWidget *widget);
gint gtk_text_view_get_indent (GtkTextView *text_view);
gboolean gtk_toggle_button_get_inconsistent (GtkToggleButton *toggle_button);
gboolean gtk_toggle_button_get_mode (GtkToggleButton *toggle_button);
GType gtk_toggle_button_get_type (void);
void gtk_toggle_button_set_inconsistent (GtkToggleButton *toggle_button, gboolean setting);
gboolean gtk_true (void);
GdkWindow* gtk_viewport_get_bin_window (GtkViewport *viewport);
GtkAdjustment* gtk_viewport_get_hadjustment (GtkViewport *viewport);
GType gtk_viewport_get_type (void);
GtkAdjustment* gtk_viewport_get_vadjustment (GtkViewport *viewport);
GdkWindow* gtk_viewport_get_view_window (GtkViewport *viewport);
void gtk_viewport_set_hadjustment (GtkViewport *viewport, GtkAdjustment *adjustment);
void gtk_viewport_set_vadjustment (GtkViewport *viewport, GtkAdjustment *adjustment);
GType gtk_volume_button_get_type (void);
GdkScreen* gtk_window_get_screen (GtkWindow *window);
GtkWindowType gtk_window_get_window_type (GtkWindow *window);
void gtk_window_group_add_window (GtkWindowGroup *window_group, GtkWindow *window);
GtkWidget * gtk_window_group_get_current_device_grab (GtkWindowGroup *window_group, GdkDevice *device);
GtkWidget * gtk_window_group_get_current_grab (GtkWindowGroup *window_group);
GType gtk_window_group_get_type (void);
GList * gtk_window_group_list_windows (GtkWindowGroup *window_group);
GtkWindowGroup * gtk_window_group_new (void);
void gtk_window_group_remove_window (GtkWindowGroup *window_group, GtkWindow *window);
/* Final debug/module names */
guint gtk_get_debug_flags(void);
void gtk_module_init(gint *argc, gchar ***argv);
void gtk_module_display_init(gpointer display);
