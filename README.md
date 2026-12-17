# Banana Player 简体中文汉化

[Banana Player](https://github.com/tonywei92/banana-player) 是 BananaOS 掌机的双屏媒体播放器。本仓库提供它的**简体中文界面汉化**：可直接投入使用的 aarch64 预编译二进制，以及可对上游源码重建的完整补丁。适配BananaOS 0.7.0 和 0.8.0

- 汉化基于上游 **v0.9.12**（commit `8b1f15d`）
- 目标设备：Anbernic RG DS Plus（BananaOS，aarch64 双屏）
- 汉化词条：**576 条**（英文 → 简体中文）

## 实现方式

界面文字本身是英文，所以汉化没有改动几百处调用点，而是在绘制入口做一次查表：

- 新增 `source/src/i18n.cpp` / `source/src/i18n.h`，内置一张英文原文 → 中文的词条表；
- 下屏文本绘制（`source/src/ui_draw.cpp`）与上屏卡片、预览面板（`source/src/cardcanvas.h`、`source/src/previewpane.cpp`）在绘制前查表，命中即画中文；
- 词条表里没有的字符串原样输出，因此不认识的文案不会变空，也不会错位；
- 播放器的解码、格式支持、SMB 网络同步等功能逻辑完全没有改动，只做界面文本本地化。

## 汉化范围

覆盖主菜单八个分区（最近、文件、音乐、视频、书籍、扩展、设置、搜索）及其顶部说明文字，以及：

- 播放状态行：已播放 / 已停在、位于、卡已拔出、SD 卡 1/2、内置存储、还没有播放列表等；
- 计数与组合行中运行时拼接句的固定部分，例如「3 of 12」中的固定文案；
- 上屏预览面板标签（修复了逐字绘制导致词条不生效的问题）；
- 播放列表、文件浏览、设置、搜索、浏览器等页面的常用标签与短句。

保持原文的内容：应用名「Banana Player」、主题名「Mint」等专有名词，第三方内容来源、作者名与仓库链接，以及个别文档卡片里的碎片短句。

## 安装到设备

把 `prebuilt/banana-player-aarch64-zh` 覆盖到应用目录下的二进制即可：

```sh
D=/data/store/apps/bananaplayer/bin
cp -a "$D/banana-player" "$D/banana-player.orig"    # 先备份原版
cp -a banana-player-aarch64-zh "$D/banana-player"
chmod +x "$D/banana-player"
```

然后在菜单里重新打开 Banana Player 生效。回滚就是用 `banana-player.orig` 覆盖回去。

预编译二进制的校验信息：

| 项目 | 值 |
|---|---|
| 架构 | aarch64（ELF64） |
| 大小 | 19,755,432 字节 |
| MD5 | `0c73e4d1dbc9ac042b5da4a16fc4f5b7` |

## 语言切换

汉化由环境变量控制，优先级从高到低：

1. `BP_LANG=zh` 开启中文；`BP_LANG=en`（或其他非中文值）回到英文；
2. 未设 `BP_LANG` 时，按 `LC_ALL` / `LC_MESSAGES` / `LANG` 判断是否中文区域；
3. 都不满足时界面保持英文。

BananaOS 默认系统语言为 `zh-cn`，正常开机即为中文，无需额外设置。

## 从源码重建

两条路都可以，先看你要哪种：

**一是直接用本仓库的 `source/`。** 它就是上游 v0.9.12 加上汉化补丁后的完整源码，已可直接构建：

```sh
cd source
cmake -S . -B build
cmake --build build -j
```

交叉编译到 aarch64（掌机）所需的工具链与 sysroot 见 `source/DEVELOPMENT.md`，本仓库不包含。

**二是对上游原版打补丁。** 想要干净的上游分支历史时用这个：

```sh
git clone https://github.com/tonywei92/banana-player.git
cd banana-player
git checkout 8b1f15d          # v0.9.12
git apply /path/to/patches/banana-player-v0.9.12-zh.patch
```

两种方式编出来的产物都替换设备上的 `bin/banana-player` 即可。

补丁共改动 8 个文件：

| 文件 | 改动 |
|---|---|
| `CMakeLists.txt` | 把 `i18n.cpp` 加入可执行文件源列表 |
| `src/i18n.cpp`、`src/i18n.h` | 新增汉化模块（词条表与查询接口） |
| `src/ui_draw.cpp`、`src/cardcanvas.h`、`src/previewpane.cpp` | 上屏 / 下屏文本绘制处接入词条查询 |
| `src/net_smb.cpp`、`src/videoframe.cpp` | 配套小改动 |

## 仓库结构

```
.
├── patches/banana-player-v0.9.12-zh.patch     # 完整汉化补丁，可对上游 v0.9.12 应用
├── source/                                     # 完整源码：上游 v0.9.12 + 汉化，可直接构建
│   ├── CMakeLists.txt
│   ├── src/i18n.cpp                            # 词条表（576 条）
│   ├── src/i18n.h                              # 汉化接口声明
│   └── ...                                     # 上游其余源码与资源
└── prebuilt/banana-player-aarch64-zh           # 已编译好的 aarch64 中文版
```

`source/` 里的上游开发文档（`docs/`）已剔除，需要时从上游仓库取。

## 已知说明

- 中文比英文宽，词条刻意保持简短，以适配下屏 640×480 的逻辑宽度；
- 运行时拼接的完整句子（如「3 of 12」）只翻译固定部分，数字由程序填入；
- 界面里仍可能出现零散英文，通常是词条表未收录的碎片句或第三方内容，不影响使用。

## 许可

上游 Banana Player 采用 MIT 许可，版权归 [tonywei92](https://github.com/tonywei92) 所有，见 [LICENSE](LICENSE)。本仓库的汉化代码与补丁同样以 MIT 许可发布；预编译二进制是上游作品的衍生作品，同样受 MIT 条款约束。

上游打包的字体（Pixelify Sans、Inter、Fusion Pixel Font 等）各自遵循 SIL Open Font License 1.1，它们随 `source/assets/fonts/` 一同分发，授权原文在同目录的 `licenses/` 下，保留原样即可。
