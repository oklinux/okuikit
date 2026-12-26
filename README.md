# okuikit 轻量化图形库（正式实现）

okuikit 是一个面向 ok-de 风格的最小 C 图形库：不依赖 GTK/Qt，只使用 X11 + MIT-SHM、FreeType 和 libm；控件由主题令牌驱动、纯 C 绘制，同时保留第一版实验的 `.okui` 图集 9-slice 皮肤通道。公共 API 在 `include/okuikit.h`，并在 `include/okuikit_std.h` 提供约 2000 个 `ok_*` 标准 API（GTK 形状，零外部依赖）。`compat/` 下提供 GTK3 模拟 API 兼容层，使标准 GTK3 C 源码可通过 `pkg-config gtk+-3.0` 直接编译运行。

## 目录结构

```
include/okuikit.h      公共 API（Surface / Asset / Font / Theme / Widget / Layout / Window）
include/okuikit_std.h  标准 ok_* API（2000 个 GTK 形状函数 + GLib 基础类型/常量/6 个释放辅助）
src/internal.h         模块间共享的内部 helper
src/surface.c          像素缓冲、填充、边框、渐变、圆角、圆、颜色混合、矩形工具
src/asset.c            .okui 图集加载与 9-slice 绘制（保留给皮肤素材）
src/font.c             FreeType 字体缓存、UTF-8 文本测量与裁剪绘制
src/theme.c            ok-de 主题令牌表（redflag-classic / classic-blue）
src/layout.c           ok_layout_vbox / ok_layout_hbox
src/widget.c           控件树、事件（悬停/按下/焦点/Tab/输入/滑块捕获）、内置主题绘制
src/window_x11.c       X11 窗口、MIT-SHM 后备缓冲（失败回退 XImage）、事件循环
examples/demo.c        第一版实验 demo（沿用 .okui 图集皮肤）
examples/okde_demo.c   第二版实验 demo（自绘 ok-de 桌面）
examples/formal_demo.c 正式 API 演示（主题 + 布局 + 内置控件 + 自定义外框）
tests/test_core.c      无 X11/字体依赖的核心单元测试
compat/gtk/            GTK3 兼容层公共头（gtk/gtk.h）
compat/glib/           GLib 兼容头与实现（内存、字符串、列表、哈希、GString 等）
compat/gobject/        GObject 兼容头与实现（引用计数、信号、qdata 等）
compat/gtk_compat.c    GTK3 控件、布局、事件、对话框与主循环兼容实现
compat/gtk_builder.c   GtkBuilder：零外部依赖的 .ui XML 解析、对象表、属性/packing 与信号绑定
compat/gtk_clipboard.c 进程内剪贴板、GtkSelectionData、GtkTargetList、GDK atom 与内存 GdkPixbuf 子集
compat/gtk_style.c     GtkStyleContext、GtkWidgetPath、GtkBorder 与 GtkCssProvider 子集
compat/gtk_extra.c     Round 11 扩展：GtkLabel / GtkEntry / GtkComboBox / GtkWindow 属性与辅助 API
compat/gtk_text_extra.c Round 12 扩展：GtkTextIter 移动/搜索/切片与 GtkTextBuffer 标记/标签/剪贴板 API
compat/gtk_textview_extra.c Round 13 扩展：GtkTextView 边框、对齐、输入提示、显示行移动与子控件定位 API
compat/gtk_icon_extra.c Round 14 扩展：图标主题、图标信息、图标源、图标集与图标工厂 API
compat/gtk_print_extra.c Round 15 扩展：GtkPrintSettings、GtkPrintOperation、打印上下文与预览 API
compat/gtk_recent_extra.c Round 16 扩展：GtkRecentManager、GtkRecentInfo、GtkRecentFilter API
compat/gtk_gesture_extra.c Round 17 扩展：GtkGesture 及 drag/long-press/multi-press/pan/rotate/swipe/zoom/stylus API
compat/gtk_cell_extra.c Round 18 扩展：CellRenderer 子类、CellArea/CellAreaBox/CellAreaContext API
compat/gtk_tool_extra.c Round 19 扩展：GtkToolItem/ToolButton/ToolItemGroup/ToolPalette/GtkTooltip 辅助 API
compat/gtk_menu_extra.c Round 20 扩展：GtkMenu/GtkMenuBar/GtkMenuButton/GtkMenuItem 状态与辅助 API
compat/gtk_widget_extra.c Round 21 扩展：GtkWidget 辅助、模板、父子和样式类 API
compat/gtk_tree_extra.c Round 22 扩展：树模型、树路径多级索引、行引用、选择与树列扩展 API
compat/gtk_file_extra.c Round 23 扩展：文件选择器动作/URI/预览/额外控件/过滤列表与 GtkFileChooserNative 标签 API
compat/gtk_treestore_extra.c Round 24 扩展：GtkTreeStore 多级树模型、父子迭代、路径、插入与值读写
compat/gtk_accel_extra.c Round 25 扩展：快捷键组、快捷键解析/命名/标签、快捷键映射表与 GtkAccelLabel
compat/gtk_container_extra.c Round 26 扩展：容器焦点链、焦点子控件、调整量、尺寸模式与子属性读写
compat/gtk_entry_extra.c Round 27 扩展：GtkEntryBuffer 文本缓冲与 GtkEntryCompletion 内联选择、前缀、动作项
compat/gtk_notebook_extra.c Round 28 扩展：Notebook 页面插入/排序/分离、标签与菜单标签、分组和操作控件
compat/gtk_scrolled_extra.c Round 29 扩展：滚动窗口策略、内容最小/最大尺寸、调整量、角落放置与滚动属性
compat/gtk_assistant_extra.c Round 30 扩展：向导页面增删/前后翻页、页面完成/内边距/类型/标题/图片与动作控件
compat/gtk_fontpaper_extra.c Round 31 扩展：字体选择器（字体/语言/预览/级别/过滤）与纸张尺寸（标准/自定义/单位换算/边距）
compat/gtk_drag_extra.c Round 32 扩展：拖放源/目标、目标列表、拖动上下文、阈值判断、图标与取消
compat/gtk_cellview_extra.c Round 33 扩展：GtkCellView 模型/显示行/背景、CellLayout 打包排序与 CellEditable 占位
compat/gtk_recentchooser_extra.c Round 34 扩展：最近文件选择器的列表/对话框/菜单、URI 选择、过滤与显示选项
compat/gtk_textmore_extra.c Round 35 扩展：文本属性、文本标签与标签表、子锚点、Mark 和文本序列化/反序列化
compat/gtk_treeview_extra.c Round 36 扩展：树视图列/搜索/提示/坐标/可见区/展开折叠、调整量、拖放目标与行激活等属性
compat/gtk_treemodel_extra.c Round 37 扩展：树模型过滤/排序包装、可排序接口、树迭代复制释放、树拖放与行拖放数据占位
compat/gtk_treestore_extra.c Round 38 补充：树节点深度、祖先判断、批量设值、交换与移动/重排占位
compat/gtk_application_extra.c Round 39 扩展：应用窗口管理/动作快捷键/菜单与抑制计数，GtkAppChooser 组件/对话框/按钮
compat/gtk_image_extra.c Round 40 扩展：GtkImage 存储类型与读取，GtkIconView 模型/布局/选择/坐标/拖放占位
compat/gtk_props_extra.c Round 41 扩展：Adjustment/Button/Range/Scale/SpinButton/Grid/Stack/Expander 属性与查询接口
compat/gtk_misc_extra.c Round 42 扩展：页面设置纸张与边距、位置侧栏、输入法上下文、关于对话框信息、可编辑文本接口
compat/gtk_autostubs.c Round 43 补齐：剩余公开 GTK3 API 名称的声明与轻量占位实现（GL/事件控制器/渲染/测试辅助/CSS/构建器/Native 等）
compat/gtk_event_extra.c Round 44 替换占位：事件控制器（键盘/指针/滚动）持有的 widget、传播阶段、IM 上下文与滚动标志
compat/gtk_gltest_extra.c Round 45 替换占位：GtkGLArea 属性状态、gtk_test 窗口/查找/文本/滑块/点击辅助
compat/gtk_listflow_extra.c Round 46 替换占位：ListBox/FlowBox 选择与回调绑定、ListStore 批量/插入/移动/重排/交换
compat/gtk_interfaces_extra.c Round 47 替换占位：Scrollable 调整量与策略、Buildable 名称/子控件、ColorChooser 颜色与 alpha、ProgressBar 文本/方向/省略
compat/gtk_more_extra.c Round 48 替换占位：Actionable 动作名/目标值、GtkImage 各来源 setter、Viewport 调整量；Round 49 补齐 entry max length 与 widget accelerator 声明对应实现
compat/gtk_state_extra.c Round 50 替换占位：GTK 版本/全局查询、GtkSettings 属性存储、CSS Section 引用计数与范围、StyleProvider 查询
compat/gtk_widgetstate_extra.c Round 51 替换占位：WindowGroup、Box 打包/居中控件、Dialog 按钮、Frame/Toggle/Revealer/Orientable/SizeGroup/Calendar/LevelBar/Progress/Popover/HeaderBar/ShortcutLabel/Invisible/MountOperation/MessageDialog 状态
compat/gtk_render_extra.c Round 52 替换占位：基于 cairo 的背景/边框/焦点/勾选/箭头/滑块/手柄/活动条等渲染原语
compat/gtk_morestate_extra.c Round 53 替换占位：原生对话框/布局/锁按钮/离屏窗口/手柄控制器/无障碍/抓取/菜单/覆盖层/窗口/颜色与尺寸辅助
compat/gtk_bindingrc_extra.c Round 54 替换占位：按键绑定集合及 RC 属性解析器；自动占位文件已清空移除，剩余轻量占位为 0
compat/gtk_texttag_extra.c Round 55：文本框标签表、标签区间增删、标签迭代查询与标签写入；TreeView 展开状态记录与映射回调；对话框响应按钮查找与按钮顺序；Frame 标签控件和 ToggleButton 模式状态
compat/gtk_fontpaper_extra.c Round 31 扩展：字体选择器字体/字号/语言/预览/级别与 GtkPaperSize 尺寸/单位/边距/复制比较
compat/gtk1/gtk/gtk.h  GTK 1.2 模拟 API 头（853 个公开函数原型，含 GtkCList / GtkCTree / GtkList / GtkTree / GtkCombo / GtkTooltips / GtkPreview / GtkCurve / GtkPacker / GtkRuler / GtkHandleBox / GtkItemFactory 等）
compat/gtk2/gtk/gtk.h  GTK 2.24 模拟 API 头（618 个公开函数原型，含 GtkAction / GtkUIManager / GtkStatusIcon / GtkRecentManager / GtkFontSelection / GtkColorSelection / GtkComboBoxText 等）
compat/gtk_legacy_extra.c  GTK1/GTK2 兼容层公共对象、信号、CList / Table / Text / Combo / Tooltips / Progress 桥接
compat/gtk_legacy_widgets.c  GTK1/GTK2 List / Tree / Window / Notebook / Image / ButtonBox 状态桥接
compat/gtk_legacy_actions.c  GTK2 GtkAction / ToggleAction / RadioAction / ActionGroup / UIManager / Stock / StatusIcon
compat/gtk_legacy_style.c  GTK1/GTK2 GtkStyle / GtkRcStyle / rc 配置解析与控件样式修饰
compat/gtk_legacy_objects.c  GTK1/GTK2 ItemFactory / ColorSelection / FontSelection / Preview / Curve / Packer / Ruler / HandleBox / HSV / Plug / Socket
compat/gtk_legacy_ctree.c  GTK1 GtkCTree 节点层级、展开折叠、选择、查找与遍历
compat/gtk_legacy_ui_extra.c  GTK1/GTK2 容器包装、Range / Scale / Scrollbar、Recent / Toolbar / 输入源注册与对话框辅助
compat/gtk_legacy_final.c  GTK1/GTK2 draw/paint 钩子、GC、AccelGroup、Activatable、GtkArg 与 PatternSpec 匹配
compat/tests/test_legacy.c  GTK1 兼容层回归测试（47 checks）
compat/tests/test_legacy2.c  GTK2 兼容层回归测试（37 checks）
compat/gtk_internal.h  兼容层内部结构体与原型
compat/examples/gtk_settings.c  标准 GTK3 API 设置中心示例
compat/examples/gtk_gallery.c   标准 GTK3 API 新控件示例（HeaderBar / Stack / Expander / SpinButton / Revealer）
compat/examples/gtk_editor.c    标准 GTK3 API 编辑器示例（ListStore / TreeView / TextBuffer / TextView）
compat/examples/gtk_containers.c 标准 GTK3 API 容器与反馈控件示例（Paned / ListBox / FlowBox / ActionBar / InfoBar / SearchBar / Spinner / LevelBar / Statusbar）
compat/examples/gtk_menus.c      标准 GTK3 API 菜单与工具栏示例（MenuBar / Menu / Check/Radio/Separator MenuItem / MenuButton / Toolbar / ToolButton / ToggleToolButton / MenuToolButton）
compat/examples/gtk_drawing.c    标准 GTK3 API 绘图与事件示例（DrawingArea / Cairo 子集 draw 信号 / configure / button / motion / scroll / key 事件）
compat/examples/gtk_pickers.c    标准 GTK3 API 选择器与日历示例（Popover / Calendar / ColorButton / FontButton / LinkButton / ButtonBox / AspectFrame）
compat/examples/gtk_round5.c     标准 GTK3 API 其他控件示例（EventBox / Viewport / Arrow / SizeGroup / ScaleButton / VolumeButton / RadioToolButton / PopoverMenu / AboutDialog）
compat/examples/gtk_round6.c     标准 GTK3 API 文件选择与布局示例（Layout / Entry 图标与补全 / FileChooserDialog / FileChooserButton / FileFilter / Window helpers）
compat/examples/gtk_builder_demo.ui  GtkBuilder 界面描述文件
compat/examples/gtk_round7.c     标准 GTK3 API GtkBuilder 示例（从 .ui 构建完整窗口、信号绑定、回调符号）
compat/examples/gtk_round8.c     标准 GTK3 API 剪贴板示例（文本/URI 列表/图像、自定义 get_func、目标查询与清空）
compat/examples/gtk_round10.c    标准 GTK3 API 样式上下文示例（状态/类/区域/路径/颜色与 CSS 读取）
compat/examples/gtk_round11.c    标准 GTK3 API 标签/输入框/下拉/窗口属性示例
compat/examples/gtk_round9.c     标准 GTK3 API GtkWidget 状态/可见性/尺寸协商示例
compat/tests/test_gtk.c         兼容层 headless 单元测试
compat/ok_std.c                 标准 ok_* API 薄包装实现（由 tools/gen_std_api.py 生成）
tools/gen_std_api.py            从 GTK3 兼容头生成标准 ok_* API 头与包装的脚本
tests/test_std.c                标准 ok_* API 回归测试（32 checks）
compat/pkgconfig/      gtk+-3.0.pc.in / okuikit-gtk.pc.in 模板
assets/                第一版 AI 皮肤图集与原始 PNG
tools/build_assets.py  PNG -> .okui 打包脚本
```

构建产物在 `build/`：`libokuikit.a`、`libokuikit-gtk.a`、`pkgconfig/gtk+-3.0.pc`、`pkgconfig/okuikit-gtk.pc`、`formal-demo`、`okuikit-demo`、`okde-demo`、`gtk-settings`、`gtk-gallery`、`gtk-editor`、`gtk-containers`、`gtk-menus`、`gtk-drawing`、`gtk-round7`、`gtk-round8`、`gtk-round9`、`test_core`、`test_std`、`test_gtk`、`test_legacy1`、`test_legacy2`。

## 构建与测试

依赖：`pkg-config` 可找到 `x11`、`xext`、`freetype2`。

```sh
make            # 编译 libokuikit.a、libokuikit-gtk.a、pkg-config 文件与全部 demo
make test       # 运行 test_core/test_std/test_gtk/test_legacy1/test_legacy2，不需要 DISPLAY
DISPLAY=:99 ./build/formal-demo
DISPLAY=:99 ./build/gtk-settings
DISPLAY=:99 ./build/gtk-gallery
DISPLAY=:99 ./build/gtk-editor
DISPLAY=:99 ./build/gtk-containers
DISPLAY=:99 ./build/gtk-menus
DISPLAY=:99 ./build/gtk-drawing
DISPLAY=:99 ./build/gtk-pickers
DISPLAY=:99 ./build/gtk-round5
DISPLAY=:99 ./build/gtk-round6
DISPLAY=:99 ./build/gtk-round7 compat/examples/gtk_builder_demo.ui
DISPLAY=:99 ./build/gtk-round8
DISPLAY=:99 ./build/gtk-round9
DISPLAY=:99 ./build/gtk-round10
DISPLAY=:99 ./build/gtk-round11
```

测试不依赖 X11 与字体文件；三个 demo、`gtk-settings`、`gtk-gallery`、`gtk-editor`、`gtk-containers`、`gtk-menus`、`gtk-drawing`、`gtk-pickers`、`gtk-round5`、`gtk-round6`、`gtk-round7`、`gtk-round8` 、`gtk-round9`、`gtk-round10` 与 `gtk-round11` 需要可用的 X11 DISPLAY（例如 Xvfb `:99`）。

## 快速上手

```c
OkUiContext ui;
ok_ui_init_theme(&ui, ok_font_load(FONT_REG, 2, 13), ok_theme_default());

OkWidget *btn = ok_ui_add_widget(&ui, OK_WIDGET_BUTTON, (OkRect){ 20, 20, 100, 30 });
ok_ui_set_text(btn, "应用");
btn->on_click = on_apply;

OkWidget *slider = ok_ui_add_widget(&ui, OK_WIDGET_SLIDER, (OkRect){ 20, 70, 180, 28 });
slider->max_value = 100;
slider->step = 5;
slider->value = 60;
slider->on_value_changed = on_volume;

OkWindow *win = ok_window_open_ex(&ui, 800, 600, "demo", 0);
ok_window_run(win);   /* 阻塞事件循环；回调里置 ui.running = 0 或按 Esc 退出 */
ok_window_destroy(win);
```

窗口缩放后调用 `ok_ui_resize()` 并触发 `ctx.on_resize`，在回调里重新计算控件矩形（参见 `formal_demo.c` 的 `layout_demo`）。

## ok_* 标准 API 层

`include/okuikit.h` 末尾会包含 `include/okuikit_std.h`；也可以单独包含 `include/okuikit_std.h`。这一层提供 **2000 个 `ok_*` 函数**（从 `compat/gtk/gtk/gtk.h` 的 GTK3 兼容面按同样语义生成，覆盖初始化、主循环、窗口、容器、按钮/标签/输入框/开关/滑块/进度条、Notebook/Grid/Frame、ComboBox、TreeView/ListStore、TextBuffer/TextView、CellRenderer 等，直到 `ok_cell_renderer_get_visible`），另加 `ok_g_free` / `ok_g_strdup` / `ok_g_list_free` / `ok_g_slist_free` / `ok_g_strfreev` / `ok_g_error_free` 六个 GLib 基础辅助。

- **类型映射**：`GtkWidget`/各控件类型映射为 `OkWidget` 与 `OkButton`/`OkLabel`/`OkEntry` 等 `typedef`（`GtkWindow` 也归到 `OkWidget`，避免与核心原生窗口 `OkWindow` 冲突）；`Gdk*` → `OkGdk*`，`Pango*` → `OkPango*`，`cairo_*` → `OkCairo*`，`G*` → `OkG*`；`GtkAlign` 因与核心 `OkAlign` 冲突，使用 `OkGtkAlign` 与 `OK_GTK_ALIGN_FILL/START/END/CENTER/BASELINE`。
- **常量/宏**：GTK 常量改为 `OK_*`，GDK 常量改为 `OK_GDK_*`，Pango 常量改为 `OK_PANGO_*`；常用类型标签提供 `OK_TYPE_INT/STRING/BOOLEAN/...`。
- **实现复用**：`compat/ok_std.c` 为每个 `ok_*` 函数做薄包装并转发到同语义 `gtk_*` 兼容实现，因此不引入 GTK/GLib/Pango/Cairo 外部库依赖；`libokuikit.a` 与 `libokuikit-gtk.a` 都已包含该层，直接 `-lokuikit` 即可使用。
- **重新生成**：修改 GTK3 兼容头后可运行 `python3 tools/gen_std_api.py` 重新生成头与包装；测试为 `make test` 中的 `test_std`。

```c
#include "okuikit.h"   /* 同时引入 ok_* 标准 API */
ok_init_check(NULL, NULL);
OkWidget *win = ok_window_new(OK_WINDOW_TOPLEVEL);
ok_window_set_title(win, "demo");
OkWidget *box = ok_box_new(OK_ORIENTATION_VERTICAL, 4);
ok_box_pack_start((OkBox *)box, ok_button_new_with_label("OK"), 0, 0, 0);
ok_container_add((OkContainer *)win, box);
ok_widget_show_all(win);
```

## GTK3 模拟 API 兼容层

`compat/` 实现常用 GLib / GObject / GTK3 API 子集，控件仍由 okuikit 核心与主题令牌绘制。目标是**源码级兼容**：已按 GTK3 API 编写的 C 程序可只改构建参数直接编译运行，不提供与系统 GTK3 的二进制 ABI 兼容，也不依赖系统 GTK/GLib 库。按 GTK 3.24.41 `gtk.h` 包含的 218 个公开头文件统计，当前声明 3681 / 3681 个公开 `gtk_*` 函数名（约 100%）；覆盖率为函数名口径，部分高级接口为轻量实现，行为细节见下方限制。

### 构建与使用

```sh
make
export PKG_CONFIG_PATH=$PWD/build/pkgconfig

pkg-config --modversion gtk+-3.0        # 3.24.0
pkg-config --cflags --libs gtk+-3.0     # -Icompat/... -Lbuild -lokuikit-gtk ...

cc app.c $(pkg-config --cflags --libs gtk+-3.0) -o app
DISPLAY=:99 ./app
```

`make` 生成静态库 `build/libokuikit-gtk.a`（核心 + 兼容层）、`build/pkgconfig/gtk+-3.0.pc` 和 `build/pkgconfig/okuikit-gtk.pc`。`gtk+-3.0.pc` 的 `Version` 报告为 `3.24.0`，用于满足常见 GTK3 构建脚本的版本检查。

标准 GTK3 示例见 `compat/examples/`：

- `gtk_settings.c`：`GtkApplication` + 860×560 设置中心窗口，包含头部、三页 Notebook（常规/编辑/关于）、下拉框、开关、复选框、单选组、切换按钮、滑块、输入框、进度条、状态栏、自定义模态对话框和 `GtkMessageDialog`。
- `gtk_gallery.c`：900×560 新控件演示，包含 `GtkHeaderBar`、`GtkStack` + `GtkStackSwitcher`、`GtkExpander`、`GtkRevealer`、`GtkSpinButton` 与消息对话框。
- `gtk_containers.c`：960×620 容器与反馈控件示例，包含 `GtkInfoBar`、`GtkSearchBar` + `GtkSearchEntry`、`GtkPaned` + `GtkListBox`、`GtkFlowBox`、`GtkLevelBar`、`GtkSpinner`、`GtkActionBar` 与 `GtkStatusbar`，支持列表选行、磁贴激活、进度刷新、同步开关与状态栏消息更新。
- `gtk_menus.c`：900×560 菜单与工具栏示例，包含 `GtkMenuBar`（文件/编辑/视图/帮助）、`GtkMenu` + `GtkMenuItem` / `GtkCheckMenuItem` / `GtkRadioMenuItem` / `GtkSeparatorMenuItem`、`GtkMenuButton`、`GtkToolbar` + `GtkToolButton` / `GtkToggleToolButton` / `GtkMenuToolButton` / `GtkSeparatorToolItem`，所有动作写入日志视图与状态栏。
- `gtk_drawing.c`：900×560 绘图与事件示例，`GtkDrawingArea` 上以 `draw` 信号 + Cairo 子集绘制网格、正弦曲线、柱状图与圆形，支持按住拖动记录路径、悬停十字标记、滚轮调笔刷、`1/2/3` 换色、`C`/`Esc` 清空，并在状态栏回显 `configure`、`button`、`motion`、`scroll`、`key` 事件。
- `gtk_pickers.c`：920×620 选择器与日历示例，包含带日期标记与月份/日期选择的 `GtkCalendar`、`GtkAspectFrame`、`GtkColorButton`（30 色浮层调色板）、`GtkFontButton`（8 个字体预设列表）、`GtkLinkButton`（`activate-link` 回显 URI）、`GtkButtonBox`（SPREAD 布局）以及带关闭按钮的 `GtkPopover` 浮层，所有交互写入状态栏。
- `gtk_round5.c`：880×560 其他控件示例，包含带可见窗口的 `GtkEventBox` 与四种方向 `GtkArrow`、内阴影 `GtkViewport`、`GtkSizeGroup` 等宽按钮组、`GtkScaleButton` 与 `GtkVolumeButton`、工具栏 `GtkRadioToolButton` 单选、`GtkMenuButton` + `GtkPopoverMenu` 浮层菜单、经典 `GtkMenu` 下拉以及 `GtkAboutDialog` 关于对话框（程序名/版本/说明/版权/网站/许可证/作者），交互结果写入状态栏。
- `gtk_round6.c`：900×580 文件选择与布局示例，包含 320×110 绝对定位 `GtkLayout`、带主/次图标与 `GtkEntryCompletion` 配置的 `GtkEntry`、`GtkFileChooserDialog`（打开/保存/选择文件夹三种动作，带 `GtkFileFilter` 与多选设置）、`GtkFileChooserButton` 及其 `file-set` 回调、以及额外的 `GtkWindow` 属性设置辅助。
- `gtk_round7.c`：760×520 GtkBuilder 示例，界面完全由 `compat/examples/gtk_builder_demo.ui` 描述：窗口/Box/Grid/Entry/ComboBoxText/CheckButton/Notebook/ProgressBar/Button/Label 均由 XML 创建，演示 `gtk_builder_add_from_file`、`gtk_builder_get_object`、`gtk_builder_add_callback_symbol`、`gtk_builder_connect_signals` 与按钮点击计数、复选框禁用按钮、Notebook 翻页。
- `gtk_round8.c`：880×560 剪贴板示例，展示 `gtk_clipboard_set_text` / `wait_for_text`、`gtk_clipboard_set_with_data` 自定义 `get_func` 按需生成 `text/uri-list` 与文本、`gtk_clipboard_wait_for_uris`、`gtk_clipboard_set_image` / `wait_for_image`（32×24 ARGB 内存像素）、`wait_for_targets` 与 `clear`，页内状态标签回显每次操作结果。
- `gtk_round9.c`：880×500 GtkWidget 状态示例，演示 `gtk_widget_set_state_flags` / `unset_state_flags` / `get_state` / `get_state_flags`（SELECTED、INSENSITIVE）、`gtk_widget_get_sensitive`、`gtk_widget_set_child_visible` + `set_visible`、`gtk_widget_get_allocated_size` / `get_preferred_size` / `get_direction` / `get_opacity`，状态标签实时回显目标按钮的分配尺寸、自然尺寸与状态。
- `gtk_round10.c`：900×520 样式上下文示例，演示 `GtkStyleContext` 的类（`add_class` / `remove_class` / `has_class` / `list_classes`）、区域（`add_region` / `has_region`）、状态（PRELIGHT/FOCUSED/INSENSITIVE）、`save` / `restore`、缩放/方向/屏幕/时钟、`GtkWidgetPath` 追加类型/类/区域与字符串、`GtkBorder` 边距查询、`lookup_color`（命名主题色与 `#hex`）以及 `GtkCssProvider` 文本读取。
- `gtk_round11.c`：900×520 标签/输入框/下拉/窗口属性示例，演示 `GtkLabel` 的 mnemonic/markup/角度/换行/选区、`GtkEntry` 的边框/对齐/进度/图标/占位文本、`GtkComboBox` 的标题/换行宽/跨度/灵敏度/模型、`GtkWindow` 的最大化/透明度/可删除/焦点与默认控件/`parse_geometry`。
- `gtk_editor.c`：900×560 文本编辑器示例，左侧为 `GtkListStore` + `GtkTreeView` 示例文件列表（文件 / 行数 / 类型三列），右侧为 `GtkTextBuffer` + `GtkTextView` 编辑区；支持单击选中、双击或 Enter 打开文件、编辑（字符与回车换行、方向键、Home/End）、只读模式、清空、“更新行数”把编辑区行数写回列表模型（`gtk_list_store_set` 触发 TreeView 重绘）、鼠标滚轮按行滚动与 `grab_focus` 初始焦点。

```sh
DISPLAY=:99 ./build/gtk-settings
DISPLAY=:99 ./build/gtk-gallery
DISPLAY=:99 ./build/gtk-editor
DISPLAY=:99 ./build/gtk-containers
DISPLAY=:99 ./build/gtk-menus
DISPLAY=:99 ./build/gtk-drawing
DISPLAY=:99 ./build/gtk-pickers
DISPLAY=:99 ./build/gtk-round5
DISPLAY=:99 ./build/gtk-round6
DISPLAY=:99 ./build/gtk-round7 compat/examples/gtk_builder_demo.ui
DISPLAY=:99 ./build/gtk-round8
DISPLAY=:99 ./build/gtk-round9
```

示例效果见 `screenshots/gtk-settings-*.png`（设置中心各页与对话框）、`screenshots/gtk-gallery-*.png`（新控件演示）、`screenshots/gtk-editor-*.png`（编辑器初始打开、编辑并输入、更新行数、只读模式与关于对话框）、`screenshots/gtk-containers-*.png`（容器示例初始与交互状态）、`screenshots/gtk-menus-*.png`（菜单示例初始、工具栏与菜单按钮展开、单选菜单切换）、`screenshots/gtk-drawing-*.png`（绘图示例初始、拖拽滚轮按键交互、清空路径）、`screenshots/gtk-pickers-*.png`（选择器与日历示例初始、色板浮层、主浮层、选择日期/颜色/字体后的状态）、`screenshots/gtk-round5-*.png`（其他控件示例初始、音量/单选工具按钮交互、浮层菜单、关于对话框）、`screenshots/gtk-round6-*.png`（文件选择与布局示例初始、文件选择对话框目录列表、接受选择后的主窗口结果）、`screenshots/gtk-round7-*.png`（GtkBuilder 示例初始、点击计数后、关闭复选后按钮禁用、Notebook 第二页）、`screenshots/gtk-round8-*.png`（剪贴板示例初始、文本复制粘贴与目标查询、URI 列表读取、图像读取）、`screenshots/gtk-round9-*.png`（控件状态示例初始、SELECTED 标志与目标按钮禁用、child_visible 隐藏子项）。

### 已支持范围

- **GLib**：`g_malloc*` / `g_free` / `g_strdup*` / `g_strdup_printf` / `g_strsplit` / `g_strjoin*` / `g_strstrip` / `g_str_equal` / `g_str_hash`、`GList` / `GSList`、`GHashTable`（线性表实现）、`GString`、`GPtrArray`、UTF-8 校验与转换辅助、`g_timeout_add` / `g_idle_add` / `g_source_remove`。
- **GObject**：`GObject` 引用计数、`g_object_new` / `g_object_set` / `g_object_get`、属性到 setter 的映射、weak ref、qdata、quark、`g_signal_connect*` / `g_signal_connect_swapped` / `g_signal_handlers_disconnect_by_func` 与信号分发；内置 `clicked`、`toggled`、`changed`、`activate`、`value-changed`、`delete-event`、`destroy`、`response`、`switch-page` 等信号。
- **窗口与容器**：`GtkApplication` / `GtkApplicationWindow` / `GtkWindow`（标题、默认尺寸、模态、关闭请求、`gtk_window_set_titlebar` / `gtk_window_get_titlebar`）、`GtkBox` / `GtkHBox` / `GtkVBox`、`GtkGrid`、`GtkFixed`、`GtkOverlay`、`GtkScrolledWindow`（布局容器，不提供滚动条交互）、`GtkFrame`、`GtkNotebook`、`GtkHeaderBar`（标题/副标题与起止两端按钮）、`GtkStack` + `GtkStackSwitcher`、`GtkExpander`、`GtkRevealer`。
- **控件**：`GtkLabel`（含多行文本）、`GtkButton`、`GtkToggleButton`、`GtkCheckButton`、`GtkRadioButton`（组互斥）、`GtkEntry`（单向输入与占位符）、`GtkSwitch`、`GtkProgressBar`、`GtkScale`、`GtkSeparator`、`GtkComboBoxText`（弹层选择）、`GtkImage`（占位图标）、`GtkSpinButton`（`new` / `new_with_range`、按步长吸附、上下箭头与 Enter 解析输入）。
- **容器与反馈控件**：`GtkPaned`（水平/垂直分栏、可拖动分隔条、`set_position` / 宽手柄）、`GtkListBox` + `GtkListBoxRow`（单选/多选/无选择、单击激活、双击延后激活、`row-selected` / `row-activated`）、`GtkFlowBox` + `GtkFlowBoxChild`（按宽度自动换行、单选/多选、`child-activated`）、`GtkActionBar`（起始/结束按钮与居中控件）、`GtkInfoBar`（消息类型色条、内容区、动作区、响应信号、关闭按钮与显示切换）、`GtkSearchBar` + `GtkSearchEntry`（搜索模式显隐、占位符）、`GtkSpinner`（定时旋转）、`GtkLevelBar`（连续/分段模式与 offset 标记）、`GtkStatusbar`（多上下文消息栈 push/pop/remove）。
- **绘图与事件**：`GtkDrawingArea`（`gtk_drawing_area_new`、`draw` 信号与 `cairo_t` 上下文、`gtk_widget_queue_draw`、`configure-event`、`button-press-event`、`button-release-event`、`motion-notify-event`、`key-press-event`、`scroll-event`、`gtk_widget_set_can_focus` / `gtk_widget_grab_focus` 键盘焦点）。提供零依赖软件 Cairo 子集：`set_source_rgb/rgba`、`set_line_width`、`rectangle`、`arc`、`move_to` / `line_to` / `curve_to`、`fill` / `stroke`、`paint`、`save` / `restore`、`translate` / `scale`、`show_text`、`text_extents` / `font_extents`、`pattern_create_rgb/rgba`、`set_dash` 等（无抗锯齿，文字用内置 FreeType 字体）。
- **菜单与工具栏**：`GtkMenuBar` / `GtkMenu` / `GtkMenuShell`（追加、前插、插入、移除、`GtkMenuItem` 激活与 `activate` 信号、`GtkCheckMenuItem` 勾选与 `toggled`、`GtkRadioMenuItem` 互斥组、`GtkSeparatorMenuItem`、`GtkImageMenuItem`）、`GtkMenuButton`（标签与弹出 `GtkMenu`）、`GtkToolbar`（`insert` / 项计数 / 样式 / 显示箭头）、`GtkToolItem`、`GtkToolButton`（`clicked` 信号）、`GtkToggleToolButton`（按下状态与 `toggled`）、`GtkMenuToolButton`、`GtkSeparatorToolItem`。弹出菜单使用无边框顶层弹出窗口，在子控件当前所在屏幕位置下方或右侧打开。
- **选择器与日历**：`GtkPopover`（`relative_to`、`position`、`modal`、`constrain_to`、`pointing_to`、`transitions_enabled`、`popup` / `popdown` / `get_visible`，无边框浮层窗口，支持单个子控件，随锚点控件下方/上方/左右定位）；`GtkCalendar`（当前日期初始化、显示月份/日期、上一月/下一月箭头与 `month-changed`、点击选择日期与 `day-selected` / `day-selected-double-click`、`select_month` / `select_day` / `get_date`、`mark_day` / `unmark_day` / `clear_marks` / `get_day_is_marked`、`display_options`）；`GtkColorButton`（`new_with_rgba` / `new_with_color`、RGBA 与 GdkColor 读写、alpha 与 use_alpha、标题、30 色固定调色板浮层与 `color-set`）；`GtkFontButton`（字体名读写、use_font/use_size/show_style/show_size 属性、8 个内置字体预设浮层与 `font-set`）；`GtkLinkButton`（URI 与标签、`activate-link` 带 URI 参数且返回 gboolean 可阻止 `clicked`、visited 状态）；`GtkButtonBox`（`hbutton_box_new` / `vbutton_box_new` / `button_box_new`，布局样式与 child_secondary / child_non_homogeneous 属性）、`GtkAspectFrame`（比例、对齐与 obey_child 保存）、`gtk_hbox_new` / `gtk_vbox_new` / `gtk_hseparator_new` / `gtk_vseparator_new`。
- **其他控件与工具**：`GtkEventBox`（可见窗口/above_child 属性，单子控件容器）、`GtkViewport`（阴影类型、单子控件填满）、`GtkArrow`（四方向箭头绘制与 `gtk_arrow_set`）、`GtkSizeGroup`（HORIZONTAL / VERTICAL / BOTH 在布局同步时统一成员自然尺寸）、`GtkScaleButton` 与 `GtkVolumeButton`（范围钳制、步进、点击两端或条带设值、`value-changed`、方向与图标属性）、`GtkRadioToolButton`（工具栏内互斥单选、`toggled`）、`GtkPopoverMenu`（`gtk_popover_menu_new` / `add_child`）、`GtkMenuButton` 的 `set_popover` / `get_popover` 与点击展开浮层、`GtkEntryCompletion`（模型、文本列、最小键长、弹出/内联补全与宽度开关属性）、`GtkAboutDialog`（程序名、版本、说明、版权、网站与标签、许可证、作者，标题与正文标签同步刷新，含“关闭”按钮）。
- **文件选择与布局**：`GtkLayout`（基于绝对定位容器，`gtk_layout_put` / `move` / `set_size` / `get_size`，adjustment 查询返回 NULL）；`GtkFileChooserDialog`（`gtk_file_chooser_dialog_new` 变参按钮、当前目录/文件名/当前名称读写、`GtkFileChooser` 通用 getter/setter、目录列表 `..`/子目录/文件浏览与点击进入、当前位置输入框、`response` 时解析相对/绝对路径、`get_filenames`）；`GtkFileFilter`（名称与通配模式保存）；`GtkFileChooserButton`（标题与宽度字符数、点击弹出文件选择对话框并派发 `file-set`、共用 `GtkFileChooser` 字段访问）；`GtkEntry` 增加 completion 关联与主/次图标设置（`icon_name` / pixbuf 标记、存储类型、activatable、绘制占位图标）；以及 `gtk_window_set_transient_for` / `get_transient_for`、`get_modal`、`get_decorated`、`get_default_size`、`set/get_role`、`set_skip_pager_hint` / `accept_focus` / `focus_on_map` / `urgency_hint` / `gravity` / `set_icon_from_file` / `set_default_icon_name` 等窗口辅助函数。
- **GtkBuilder（.ui XML）**：`gtk_builder_new` / `new_from_string` / `new_from_file` / `new_from_resource`、`add_from_*` / `add_objects_from_*`、`get_object` / `get_objects` / `expose_object`、`add_callback_symbol(s)` / `lookup_callback_symbol`、`connect_signals` / `connect_signals_full`、`set/get_translation_domain`、`set/get_application`、`get_type_from_name`、`error_quark`、`extend_with_template`。内置零外部依赖 XML 解析器：支持 `<interface>/<object class id>/<property>/<child>/<packing>/<signal>/<items>/<style>`、实体解码（`&amp;` 等与数字实体）、注释/XML 声明/CDATA；覆盖 GtkWindow / Dialog / Box / Grid / Notebook（含 tab 标签子项）/ Stack / Toolbar / HeaderBar / Paned / ComboBoxText / Entry / Label / Button / CheckButton / RadioButton / ToggleButton / ProgressBar / Scale / SpinButton / Switch / Image / TextView / TreeView / DrawingArea / Menu 系列及 Round 4–6 控件等类名；常用属性映射到 setter/字段，Box/Grid/Paned/Notebook/HeaderBar/Stack/Toolbar/ComboBoxText 支持 packing 与子项挂载，信号按 id 对象重新连接。
- **GtkWidget 状态与工具 API**：`gtk_widget_get_type` / `gtk_widget_new`、`GtkRequisition` new/copy/free/get_type；名称/提示（`set/get_name`、`set_tooltip_text/markup`、`get_tooltip_text/markup`、`set/get_has_tooltip`、`set/get_tooltip_window`）；透明度、halign/valign、hexpand/vexpand 及 `_set` 标志、全部 margin 读取；`child_visible`、`no_show_all`（`show_all` 会跳过）、`can_default` / `receives_default` / `has_default`、`app_paintable`、`focus_on_click`、`has_window`、`double_buffered`、`support_multidevice`、`redraw_on_allocate`；状态标志（`GtkStateFlags` 全套位、`set/unset/get_state_flags`、`get/set_state`、与 `sensitive` 同步）与 `GtkStateType`；事件掩码 `set/add/get_events`、设备事件与 `device_enabled`；生命周期 `realize/unrealize`、`map/unmap`、`set/get_mapped`、`get_realized`、`is_drawable`、`is_toplevel`、`in_destruction`；显示辅助（`get_display/screen/clipboard/scale_factor`，`get_settings/visual/parent_window/root_window/frame_clock` 返回 NULL）；尺寸与几何（`get_preferred_size`、`get_preferred_width/height_for_*`、`get_request_mode`、`get_child_requisition`、`size_request`、`get_allocated_size/baseline`、`set_allocation`、`get/set_clip`、`intersect`、`translate_coordinates`、`is_ancestor`）；方向 `get/set_default_direction` + `get/set_direction`；激活辅助 `activate` / `mnemonic_activate` / `can_activate_accel` / `child_focus` / `keynav_failed` / `error_bell` / `trigger_tooltip_query`；队列刷新与 no-op 辅助（`queue_draw_area/region`、`queue_allocate`、`queue_resize_no_redraw`、`freeze/thaw_child_notify`、`reset_style`、`style_get*`、`push/pop_composite_child`、`get/set_composite_name`、`destroyed` 等）。
- **文本迭代器与缓冲区扩展（Round 12）**：`GtkTextIter` 补全 copy/free/assign/get_buffer、is_start/is_end/in_range/order、forward/backward chars、lines/visible_lines、forward_to_line_end、starts_line/ends_line、line_index/bytes_in_line/chars_in_line/visible_line_index/visible_line_offset、cursor_position(s) 与 visible_cursor_position(s)、word 判定与 forward/backward_word_end(s)/start(s)（含 visible 变体）、sentence 判定与 forward/backward_sentence_end(s)/start(s)、get_text/get_slice/get_visible_text/get_visible_slice、forward/backward_search（大小写不敏感、limit）、forward/backward_find_char、editable/can_insert、get_marks、get_type；`GtkTextBuffer` 补全 get_type、modified 读写、has_selection、select_range、add_mark/delete_mark/delete_mark_by_name/move_mark_by_name、create_tag/get_tag_table 占位、get_slice、copy/cut/paste_clipboard（接进程内剪贴板）、begin/end_user_action、get_copy/paste_target_list、insert_with_tags(/by_name)、insert_range(/interactive)、insert_pixbuf/child_anchor、insert_interactive(_at_cursor)、delete_interactive、create_child_anchor/get_iter_at_child_anchor、apply/remove_tag(_by_name)/remove_all_tags。
- **标签/输入框/下拉/窗口扩展（Round 11）**：`GtkLabel` 补全 `get_type` / `new_with_mnemonic` / `get_label` / `set_label` / `set_markup_with_mnemonic` / `set_text_with_mnemonic` / `set_pattern`、角度、markup/underline、ellipsize、justify、line-wrap/mode/lines、max-width/width chars、x/y align、mnemonic widget/keyval、selectable 与选区、single-line、track-visited-links、attributes/layout 占位；`GtkEntry` 补全 `get_type` / `new_with_buffer` / buffer、文本长度、对齐、activates-default、has-frame、max-width/width chars、visibility/invisible-char、overwrite、进度与 pulse、placeholder getter、图标 stock/gicon/pixbuf/tooltip/sensitivity/drag-source/位置/区域、文字区域、inner-border/tabs/layout 与索引映射、cursor hadjustment、input hints/purpose、attributes、grab-focus-without-selecting、IM 占位；`GtkComboBox` 补全 `get_type` / `new` 系列与 with-model/entry/area、has-entry、active-iter/model、wrap/span/tearoff/focus-on-click/button-sensitivity/popup-fixed-width/id-column/entry-text-column/title/row-separator-func、popup/popdown；`GtkWindow` 补全 `get_type`、焦点/默认控件与激活、mnemonic、移动/缩放拖拽、iconify/deiconify/fullscreen/maximize/stick、active/maximized/toplevel-focus、accept-focus/deletable/destroy-with-parent/focus-map/focus-visible、gravity/type-hint/skip hints/urgency/mnemonics/modifier、resize-grip/hide-titlebar-when-maximized、keep-above/below、opacity、position/size/geometry/parse_geometry、attached-to/application、默认图标与窗口图标、role/group 占位、list_toplevels 占位。
- **样式上下文与路径**：`GtkStyleContext`（`new` / `get_type`、`add_class` / `remove_class` / `has_class` / `list_classes`、`add_region` / `remove_region` / `has_region` / `list_regions`、`set_state` / `get_state` / `state_is_running`、`set_scale` / `get_scale`、`set_direction` / `get_direction`、`set_junction_sides` / `get_junction_sides`、`set_parent` / `get_parent`、`set_path` / `get_path`、`save` / `restore`、`set_screen` / `get_screen`、`set_frame_clock` / `get_frame_clock`、`add_provider` / `remove_provider` / `add_provider_for_screen` / `remove_provider_for_screen`（记录不应用）、`get_color` / `get_background_color` / `get_border_color`（内置默认与状态色）、`lookup_color`（主题名、基本色名与 `#rgb/#rrggbb`）、`get_border` / `get_padding` / `get_margin`（默认值）、`get_property` / `get_valist` / `get`、`get_style_property`、`to_string` 及空操作动画/重绘辅助）；`GtkWidgetPath`（`new` / `ref` / `unref` / `copy`、`append_type` / `prepend_type` / `append_for_widget` / `append_with_siblings`、`length` / `is_type` / `has_parent` / `get_object_type`、`iter_*` 类型/对象名/名称/类/区域/状态/兄弟索引与兄弟路径、`to_string`）；`GtkBorder`（`new` / `copy` / `free` / `get_type`）；`GtkCssProvider`（`new` / `load_from_data` / `load_from_path`（文件或目录下 `gtk.css`）/ `load_from_resource`（映射到 `data/`）/ `to_string` / `get_default` / `get_named` / `load_from_file` 占位返回 FALSE）。
- **剪贴板与选区**：`GtkClipboard`（`gtk_clipboard_get` / `get_for_display` / `get_default` / `get_selection` / `get_display`、`set_text` / `set_image` / `set_with_data` / `set_with_owner` / `get_owner` / `clear` / `store` / `set_can_store`、`wait_for_text` / `wait_for_image` / `wait_for_uris` / `wait_for_rich_text` / `wait_for_targets` / `wait_for_contents`、`wait_is_text_available` / `wait_is_image_available` / `wait_is_uris_available` / `wait_is_rich_text_available` / `wait_is_target_available`，以及 `request_text` / `request_image` / `request_uris` / `request_rich_text` / `request_targets` / `request_contents` 同步回调）；`GtkSelectionData` 全套 set/get/copy/free（文本、URI 列表、内存 pixbuf、TARGETS/ATOM_PAIR 目标表、raw data、targets_include_*）；`GtkTargetList` / `GtkTargetEntry` / `gtk_targets_include_*`；GDK atom（`gdk_atom_intern` / `gdk_atom_name` 与常用 `GDK_SELECTION_*` / `GDK_TARGET_*` 宏）；旧式 `gtk_selection_owner_set` / `add_target(s)` / `clear_targets` / `convert` / `remove_all` 记录型兼容；进程内 CLIPBOARD/PRIMARY 等选区各自独立；最小 `GdkPixbuf`：`gdk_pixbuf_new` / `new_from_data` / `copy` / `ref` / `unref` / 尺寸/通道/stride/像素/byte_length 查询（`new_from_file` 返回不支持错误）。
- **模型与文本控件**：`GValue` 基础类型（boolean / int / uint / long / ulong / int64 / uint64 / float / double / string / pointer）的初始化、读写、复制与兼容性检查；`GtkListStore` / `GtkTreeModel` / `GtkTreePath`（`gtk_list_store_new` / `newv` / `append` / `prepend` / `insert` / `insert_with_values` / `set` / `set_value` / `remove` / `clear` / `get_iter` / `iter_is_valid`、按列类型 `gtk_tree_model_get` 与遍历、路径生成与比较）；`GtkTreeView`（`GtkTreeViewColumn` 与 `GtkCellRendererText` 构造/属性绑定、表头显示切换、`GtkTreeSelection`、单击选中、双击与 Enter 触发 `row-activated`、方向键/Home/End 导航并保持选中行可见、滚轮滚动、空表提示）；`GtkTextBuffer`（UTF-8 插入/删除/替换、`insert_at_cursor`、`changed` 信号、默认 `insert` / `selection_bound` mark 与 mark 偏移维护、`char_count` / `line_count`、获取/设置文本与游标）、`GtkTextIter`、`GtkTextMark`、`GtkTextView`（鼠标点击定位光标、字符/回车/退格/删除/方向键/Home/End 编辑、只读、边距、滚轮按行滚动、`scroll_to_mark` / `scroll_to_iter` / 位置查询）。
- **对话框与主循环**：`GtkDialog`、`GtkMessageDialog`、`gtk_dialog_run()` 模态嵌套循环、`gtk_dialog_response()`、默认响应、`gtk_main()` / `gtk_main_quit()` / `gtk_main_iteration*`；GLib 定时器与空闲源在窗口事件循环中驱动。
- **窗口行为**：点击输入框只聚焦，Enter 才触发 `activate`；Escape 关闭弹出层或触发 `delete-event`；关闭窗口时向应用派发 `destroy` 并退出该窗口事件循环。

### 限制与暂不支持

- 这是常用 API 子集，**不是完整 GTK3 实现**：未实现 GTK CSS、Pango 富文本与标记（`*_with_markup` 仅去除标记按纯文本显示）、输入法（IME）、拖放、无障碍、HiDPI 缩放、Wayland。
- 剪贴板为**进程内**实现，不连接 X11 CLIPBOARD/PRIMARY 选区，因此不能与其它应用互通；rich text 由 `get_func` 返回原始字节，`wait_for_rich_text` 仅透传字节与格式 atom（不解析 HTML/RTF）；`GdkPixbuf` 仅支持内存像素与复制，文件解码（PNG/JPEG/BMP）未实现，`gtk_selection_data_set_pixbuf` 保存的是内存引用而非编码后的 PNG 字节；`gtk_clipboard_request_*` 为同步即时回调，不经过主循环异步 pump；`gtk_clipboard_store` 为保存 can_store 列表的空操作。
- `GtkBuilder` 为轻量 `.ui` 子集：不支持 GtkSizeGroup / Adjustment / GtkGrid 列行属性完整语义、菜单 `GMenuModel`、模板继承、复合控件 `<template>` 完整语义、资源内嵌打包、自定义类型注册与全部类属性；未知类或属性会静默忽略，`<property>` 仅解析纯文本值，信号处理器需通过 `gtk_builder_add_callback_symbol` 提供（`gtk_builder_connect_signals` 不按符号名自动链接可执行文件导出符号）。
- 未实现 `GtkFileChooser` / `GtkAppChooser` / `GtkRecentChooser` 等文件与系统集成控件。
- Round 22 的树模型扩展仍只支持 GtkListStore 的扁平行；多级 GtkTreePath 可构建与比较，但 GtkTreeStore 尚未实现，`selected_foreach` 为空实现。
- Round 21 的 GtkWidget 辅助接口中 tick 回调、模板绑定、样式属性、动作组与无障碍访问仅为占位，不接入主循环或模板实例化。
- Round 20 的菜单扩展只维护菜单标题、加速路径、tearoff、监控器等状态；`popup_at_rect` 复用现有弹出逻辑，无真实屏幕矩形定位。
- Round 19 的 ToolItemGroup 与 ToolPalette 为轻量独立对象，不参与 okuikit 控件布局；Tooltip 为无绘制占位。
- Round 18 的 CellArea 仅做渲染器增删、焦点与上下文记录，不做真实布局分配或编辑控件托管；CellRenderer 绘制与激活为空实现。
- Round 17 的手势族只记录状态与配置，未接入事件控制器或真实手势识别（识别、活动状态不会由输入事件自动改变）。
- Round 16 的最近文件接口为内存实现，不读写 `recently-used.xbel`；`GtkRecentInfo` 的 MIME、图标与应用信息使用默认值。
- Round 15 的打印接口仅做内存状态与设置键值存储：`gtk_print_operation_run` 不输出真实打印或 PDF 文件，`GtkPrintContext` 的 Pango/Cairo 对象返回 NULL，纸张尺寸接口为空实现。
- Round 13 的 `GtkTextView` 光标位置、可见矩形与行高按字符数近似估算，不进行真实 Pango 文本整形；`get_window` 返回 NULL，`get_hadjustment`/`get_vadjustment` 未接入滚动条。
- Round 12 的文本标签/属性/child anchor 为无操作占位（`create_tag` 返回空结构、`get_tag_table` 返回 NULL、`apply_tag` 不记录范围）；`insert_pixbuf`/`insert_child_anchor` 仅插入 U+FFFC 占位字符；`get_slice` 由 `get_text` 透传，隐藏字符暂未建模；`gtk_text_buffer_add_mark` 按名复用已有标记（重名时返回原标记）；`gtk_text_iter_forward_search` 对 UTF-8 按字节匹配，尚未做大小写 Unicode 折叠；`get_marks` 只列出同一缓冲区内标记。
- Round 11 的 `GtkLabel` 属性（角度、换行、选区、markup 标志等）只做存储与查询，核心标签绘制仍使用纯文本；`GtkEntry` 的边框/对齐/进度/图标/掩码不作为渲染输入，`GtkEntryBuffer` 仅有空句柄占位；`GtkComboBox` 仅实现文本选项模型（`*_text_append` 等），`GtkTreeModel`/active-iter 不驱动真实行渲染，popup/popdown 为空操作；`GtkWindow` 的 `maximize`/`fullscreen`/`iconify`/stick/opacity/keep-above 等仅更新状态字段，不向窗口管理器发起真实请求；`gtk_window_list_toplevels` 返回空表，`gtk_window_get_group` 无组管理，`get_icon_list` 返回空；`gtk_window_set_default_icon_name` 返回 void 为兼容旧声明。
- `GtkCssProvider` 仅保存 CSS 文本并提供给应用枚举，尚未解析选择器/属性，也未接入 okuikit 核心渲染；`GtkStyleContext` 的类/状态/区域在渲染时不改变控件外观，`get_color` 等返回内置默认色；`GtkStyleContext` 的 `gtk_style_context_new` 返回非 GObject 结构，不参与 `g_object_unref` 引用计数；`gtk_css_provider_load_from_file` 未处理 GFile；`gtk_widget_get_style_context` 的控件路径默认为空，需应用 `set_path` 或 `gtk_widget_path_append_for_widget` 自行填充。
- `GtkRevealer` 不播放过渡动画，展开/收起即时生效；`GtkHeaderBar` 不提供窗口控制按钮装饰；`GtkSpinButton` 以复合子控件实现，内部 Entry 的文本编辑能力受本兼容层 Entry 限制。
- `GtkTreeView` 为轻量实现：行高固定 22px、表头高 22px（有表头时）；只支持文本渲染器列与单选，不支持排序、列宽拖拽、列重排、单元格编辑、图标/进度渲染器、`GtkTreeModel` 过滤/排序模型、行展开与水平滚动；双击以 0.4 秒内同列第二次点击判定；列宽由 `fixed_width` / `min_width` / `expand` 分配，未指定时按 100px 处理。
- `GtkDrawingArea` 的 `draw` 信号在每次窗口重绘时调用，只提供立即模式绘制，不保留离屏 cairo surface；`cairo_create` / 图像 surface 返回 NULL，不支持裁剪区（`clip` 为空操作）、旋转、渐变/图像 pattern、路径填充规则与虚线样式；`cairo_arc` 填入 `fill` 时按整圆绘制。`GdkEvent` 为联合体，支持 `type`、`button`、`motion`、`key`、`scroll`、`configure` 成员字段；事件由核心轮询分发，不含多键同时按下的修饰状态（除拖动时的 `GDK_BUTTON1_MASK`）。
- `GtkFileChooserDialog` 为轻量本地目录浏览：列表不排序、不分页、无滚动条（超出高度需直接输入路径），不支持多选实际勾选（`select_multiple` 仅保存并在 `get_filenames` 返回单个路径）、网络 URI、书签、过滤规则不参与列表过滤、`GtkFileChooserButton` 只能通过对话框选择、不支持拖放；`GtkLayout` 不提供滚动偏移（仅按 `GtkFixed` 绝对定位与尺寸记录）；`GtkEntry` 的 completion 只保存配置对象，不驱动输入时的下拉补全；图标绘制为固定色块占位，不加载主题图标，也不派发 `icon-press` / `icon-release` 信号；新增的窗口辅助中部分 hint 函数为空操作。
- `GtkEventBox` 只提供容器与背景绘制，不额外模拟事件掩码；`GtkViewport` 不维护滚动偏移与滚动条；`GtkScaleButton` / `GtkVolumeButton` 不弹出独立滑块窗口，垂直方向仅保存属性，点击两端按步长调整、点击条带按位置取值；`GtkSizeGroup` 仅在 `okgtk_layout_and_sync` 时均衡自然尺寸；`GtkPopoverMenu` 不使用 `GMenuModel`，通过 `add_child` 放入任意控件，`open_submenu` 返回 FALSE；`GtkMenuButton` 设置 popover 后点击展开该浮层（不会同时弹出 `GtkMenu`）；`GtkEntryCompletion` 只保存配置属性，不驱动 Entry 下拉补全；`GtkAboutDialog` 以多行标签聚合文本，不绘制 Logo 图标与可点击网站链接。
- `GtkPopover` 不播放过渡动画，不自动在点击外部区域或按 Escape 时关闭（需应用或内部按钮调用 `gtk_popover_popdown`），不绘制指向锚点的箭头，也不参与主窗口布局；`GtkColorButton` 调色板固定 30 色且不使用透明通道预览，`GtkFontButton` 仅提供 8 个预设字体项、不弹出系统字体选择器；`GtkCalendar` 只显示 6 行月历（不显示周数/详情区），`NO_MONTH_CHANGE` 仅禁止点击箭头切月；`GtkAspectFrame` 保存比例字段但不强制改变子控件宽高。
- 菜单弹出层支持单级与多级子菜单、点击菜单项后关闭全部弹出层，但暂不支持悬停自动切换菜单、键盘上下选择、方向键展开子菜单以及点击弹层外部区域关闭；弹出菜单定位用 `ok_window_move` 直接放到菜单栏项/控件下方，边缘超出屏幕时不自动翻转。
- `GtkToolbar` 只支持水平布局与文字标签绘制，`GTK_TOOLBAR_ICONS`/`BOTH` 仅保存样式值；工具项图标区域以圆点占位。
- `GtkListBox` / `GtkFlowBox` 的选择与激活由鼠标点击完成，暂不支持方向键在行/磁贴间移动；`GtkPaned` 分隔条固定 6px（宽手柄 10px）且不支持子控件最小尺寸协商。
- `GtkInfoBar` 不播放显隐动画，`GtkSearchBar::handle-event` 暂不解析按键事件（Escape 关闭需应用自行处理），`GtkSpinner` 以 90ms 定时重绘，`GtkStatusbar` 只绘制单行文本。
- `GtkTextView` 只支持纯文本编辑：`wrap_mode` 仅保存属性，**不进行视觉换行**（超宽行按窗口裁剪），需由调用方自行控制行宽；不支持 tag/属性、选择文本与复制粘贴、撤销/重做、IME、滚动条绘制（可用鼠标滚轮滚动，编辑时自动保证光标行可见）；`monospace` 标志会保存，但实际字体仍使用主题字体。
- `GValue` 仅实现上述基础类型，不包含 `G_VALUE_INIT` 之外的复杂类型（对象、boxed、variant、GParamSpec 等）。
- `GtkWidget` 状态 API 中，`sensitive` / `visible` / `child_visible` / `no_show_all` / 尺寸分配会实际影响布局与绘制；`GTK_STATE_FLAG_*`（除 INSENSITIVE 同步敏感态外）、`opacity`、tooltip 文本/自定义 tooltip 窗口目前只保存并可查询，不驱动主题重绘或悬浮提示窗口；`get_display/screen` 返回占位指针，Pango context/layout、GtkWidgetPath、GdkWindow 相关 getter 返回 NULL；`add_tick_callback` / `remove_tick_callback` 未实现；`gtk_widget_new` 复用 `okgtk_object_new` 属性系统。
- 布局为简化实现：支持 `margin_*`、`hexpand` / `vexpand`、`halign` / `valign` 基本对齐、Box padding/spacing、Grid attach、Notebook 分页；不保证与 GTK 的尺寸协商细节逐像素一致。
- 程序链接的是内置静态库；若需要与系统 GTK 共享库的插件或 ABI 互操作（如 GTK 模块、Python GI 绑定），不适用。
- 仅支持 X11 后端（与 okuikit 核心一致）。

## 主题令牌

`ok_theme_default()` 返回 `redflag-classic`，`ok_theme_by_name("classic-blue")` 返回经典蓝简化主题；令牌数值取自 ok-de 的 `ui/common/okde.css` 与页面样式。`ok_ui_set_theme()` 可运行时切换，下一次 `ok_ui_render()` 即生效。

绘制优先级：`w->draw` 自定义回调 > `ctx->theme != NULL` 时的内置主题绘制 > `ctx->theme == NULL` 时的旧 `.okui` 图集皮肤绘制。旧 demo 走第三条路径，正式应用使用主题路径。

## 内置控件与行为

- `PANEL` / `LABEL`：背景块与可裁剪文本，支持 `text_align`。
- `BUTTON`：悬停/按下/禁用/焦点虚框，点击触发 `on_click`，Enter/Space 激活。
- `ENTRY`：聚焦输入、UTF-8 插入、退格、`on_changed`、光标绘制。
- `CHECKBOX` / `SWITCH`：点击切换 `checked`，触发 `on_toggle` 与 `on_click`；`ok_ui_set_checked()` 可编程设置。
- `RADIO`：同 `group`（非 0）互斥；`ok_ui_set_checked(w, 1)` 同样做互斥。
- `PROGRESS`：`min_value..max_value` 归一化填充。
- `SLIDER`：按下捕获指针拖动，超出控件仍跟踪；`step` 吸附；值变化触发 `on_value_changed`。
- 焦点遍历（Tab/Shift+Tab）只经过 `visible && enabled && focusable` 的控件。
- 自定义绘制控件可通过 `OkWidget` 的 `on_key` / `on_mouse_down` / `on_wheel` 回调接管焦点键盘输入、点击与滚轮事件（GTK 兼容层的 `GtkTreeView` / `GtkTextView` 即由此驱动）。

内置控件尺寸：`vbox/hbox` 中主轴方向尺寸为 0 的控件均分剩余空间（余数逐个分配），非 0 的保持固定；`padding` 四周内缩，`gap` 为控件间距。

## 正式演示

`formal_demo.c` 是 ok-de 经典蓝设置的正式 API 版本：

- 壁纸、桌面图标、任务栏、窗口外框/标题栏、预览表与标题栏关闭按钮使用自定义绘制；
- 其余控件（主题按钮、标题输入框、应用/关闭/重置按钮、复选框、单选框组、开关、音量滑块、进度条、状态标签）全部由库创建与绘制；
- 点击“主题”切换 `classic-blue`，整个桌面、标题栏、内置控件与预览表即时重绘；
- 输入标题实时更新标题栏与任务栏；滑块驱动进度条与音量标签；复选框“显示底部状态栏”隐藏/显示状态栏；
- 截图：`screenshots/formal-initial.png`（初始）、`screenshots/formal-blue.png`（切换经典蓝）、`screenshots/formal-interact.png`（输入标题、切换控件、拖动滑块后）。

## 测试覆盖

`tests/test_core.c` 不依赖 X11 与字体（字体指针传 `NULL`）：

- 两套主题的关键令牌值与查找/越界；
- 矩形 inset/intersect/union/contains/empty；
- Surface 裁剪填充、横竖/三段渐变、边框、圆角、圆、颜色混合；
- vbox/hbox 固定/弹性尺寸、间距、内边距与余数分配；
- 按钮点击与按下/松开错位、禁用；输入框 UTF-8 输入与退格；复选框/开关/单选框互斥组；滑块捕获拖动/步进吸附/范围钳制；Tab/Shift+Tab 跳过禁用与不可见控件；键盘激活；
- 离屏渲染主题切换、禁用样式、自定义 draw 回调优先级、旧图集路径空安全。

`compat/tests/test_gtk.c` 同样不依赖 X11，覆盖 GLib 容器/字符串/定时器、GObject 信号、单选框组、输入框 click 不触发 activate 而 Enter 触发、下拉选择、开关、进度/滑块、Notebook 分页、图片、对话框信号与响应链路，以及 Box/Grid/Notebook/Dialog 的 headless 布局与边距；包括 `GtkHeaderBar` / `GtkStack` + `GtkStackSwitcher` / `GtkExpander` / `GtkRevealer` / `GtkSpinButton` 的 headless 布局、点击与信号测试，以及 `GValue`、`GtkListStore` / `GtkTreeModel` / `GtkTreePath` / `GtkTreeView`（列属性、点击选行、双击 `row-activated`、键盘导航、选择模式、表头切换）、`GtkTextBuffer` / `GtkTextIter` / `GtkTextMark` / `GtkTextView`（插入删除、游标移动、点击定位、只读、滚轮与 mark 偏移）的 headless 测试，以及 `GtkPaned` / `GtkListBox` / `GtkFlowBox` / `GtkActionBar` / `GtkInfoBar` / `GtkSearchBar` / `GtkSpinner` / `GtkLevelBar` / `GtkStatusbar` 的布局、拖动、选择、激活、响应与消息栈测试，`GtkMenuBar` / `GtkMenu` / `GtkMenuItem` / `GtkCheckMenuItem` / `GtkRadioMenuItem` / `GtkMenuButton` / `GtkToolbar` / `GtkToolButton` / `GtkToggleToolButton` / `GtkMenuToolButton` 的结构、测量布局、勾选互斥、信号与点击测试，`GtkDrawingArea` 的布局、`draw` 信号、像素级 Cairo 绘制（填充/描边/圆/变换）、configure/button/motion/scroll/key 事件与焦点测试，`GtkPopover` / `GtkCalendar`（含闰年日期钳制、标记、箭头切月与日期点击信号）/ `GtkColorButton` / `GtkFontButton` / `GtkLinkButton`（`activate-link` 处理与回退）/ `GtkButtonBox` / `GtkAspectFrame` 与旧式 box/separator 构造函数，`GtkEventBox` / `GtkViewport` / `GtkArrow` / `GtkSizeGroup`（等宽均衡）/ `GtkEntryCompletion` / `GtkScaleButton` 与 `GtkVolumeButton`（钳制、步进与点击改值）/ `GtkRadioToolButton`（互斥切换）/ `GtkPopoverMenu` 与 `GtkMenuButton` popover / `GtkAboutDialog` 的 headless 测试，以及 `GtkLayout` / `GtkFileFilter` / `GtkFileChooserDialog`（目录列表、文件夹与文件名读写、多选与本地开关）/ `GtkFileChooserButton` / `GtkEntry` completion 与图标属性 / 额外窗口辅助函数的测试，以及 `GtkBuilder` XML 解析、属性/packing/对象表/类型查询/信号回调/translation domain/expose_object 的测试，以及 GDK atom、`GtkTargetList`/`GtkTargetEntry`、`GdkPixbuf` 内存像素、剪贴板文本/图像/URI 与自定义 `get_func`/`clear_func`/owner、`GtkSelectionData`、PRIMARY 独立性与旧式 selection 辅助函数的测试，以及 `GtkRequisition`、`GtkWidget` 名称/提示/透明度/对齐/边距/扩展标志、`no_show_all`/`child_visible` 与 `show_all`、状态标志与敏感态同步、事件掩码、realize/map、首选/分配尺寸、裁剪、相交、坐标转换、祖先判断、方向、默认按钮、激活、生命周期与复合子控件辅助的测试以及 `GtkBorder`、`GtkWidgetPath` 追加/前置/兄弟/类/区域/状态/字符串、`GtkStyleContext` 类/区域/状态/缩放/方向/保存恢复/颜色/内边距/字符串/提供者记录、`GtkCssProvider` 数据与文件加载的测试以及 `GtkLabel` 54 项与 `GtkEntry`/`GtkComboBox`/`GtkWindow` 111 项 Round 11 属性与辅助 API 的测试以及 `GtkTextView` Round 13 边框/显示行/坐标转换/子控件 34 项测试，`GtkIconTheme`/`GtkIconInfo`/`GtkIconSource`/`GtkIconSet`/`GtkIconFactory` 图标主题与图标源 27 项测试、图标主题 27 项测试以及 `GtkPrintSettings`/`GtkPrintOperation` 打印设置与操作 26 项测试以及最近文件管理器/信息/过滤 20 项测试以及手势族 24 项测试以及 CellRenderer/CellArea 25 项测试以及工具栏/工具项/工具面板/提示 22 项测试以及菜单扩展 18 项测试以及 GtkWidget 辅助 API 21 项测试以及树模型/路径/行引用/选择/列 27 项测试以及文件选择器/过滤器 Round 23 的 22 项测试、GtkTreeStore Round 24 的 24 项测试、快捷键 Round 25 的 24 项测试、容器辅助 Round 26 的 12 项测试、输入缓冲/补全 Round 27 的 18 项测试、Notebook Round 28 的 16 项测试、滚动窗口 Round 29 的 14 项测试、向导 Round 30 的 16 项测试、字体/纸张 Round 31 的 23 项测试（共 1485 项断言）。

## 后续

- 扩展 GTK3 兼容层控件与布局细节（如拖放与手势、图标主题、更多容器、滚动交互、Pango 基础标记）；
- AI 生成的新皮肤可通过 `.okui` 图集 + `ok_asset_draw_9slice()` 或控件 `draw` 回调接入，不影响主题令牌与事件逻辑。

## 说明：Round 43 占位范围

为达到 GTK 3.24.41 公开 `gtk_*` 函数名 100% 声明覆盖，Round 43 对剩余高级接口提供轻量占位实现，主要为 NULL/0/FALSE 返回，不含完整渲染或交互语义。核心控件、布局、模型、文本、设置和对话框仍为前述实现。
