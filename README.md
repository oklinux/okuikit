# okuikit 轻量化图形库（正式实现）

okuikit 是一个面向 ok-de 风格的最小 C 图形库：不依赖 GTK/Qt，只使用 X11 + MIT-SHM、FreeType 和 libm；控件由主题令牌驱动、纯 C 绘制，同时保留第一版实验的 `.okui` 图集 9-slice 皮肤通道。公共 API 在 `include/okuikit.h`，GTK3 模拟 API 兼容层尚未接入（见知识库方案文档）。

## 目录结构

```
include/okuikit.h      公共 API（Surface / Asset / Font / Theme / Widget / Layout / Window）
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
assets/                第一版 AI 皮肤图集与原始 PNG
tools/build_assets.py  PNG -> .okui 打包脚本
```

构建产物在 `build/`：`libokuikit.a`、`formal-demo`、`okuikit-demo`、`okde-demo`、`test_core`。

## 构建与测试

依赖：`pkg-config` 可找到 `x11`、`xext`、`freetype2`。

```sh
make            # 编译 libokuikit.a 与三个 demo
make test       # 运行 tests/test_core（约 125 项断言，不需要 DISPLAY）
DISPLAY=:99 ./build/formal-demo
```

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

## 后续

- GTK3 模拟 API 兼容层（独立目录、`gtk+-3.0.pc` 入口）按方案文档推进；
- AI 生成的新皮肤可通过 `.okui` 图集 + `ok_asset_draw_9slice()` 或控件 `draw` 回调接入，不影响主题令牌与事件逻辑。