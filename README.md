# Banana Player 简体中文汉化

[Banana Player](https://github.com/tonywei92/banana-player) 是 BananaOS 掌机的双屏媒体播放器。本仓库提供它的**简体中文界面汉化**：可直接投入使用的 aarch64 整机安装包、预编译二进制，以及可对上游源码重建的完整补丁。适配 BananaOS 0.7.0 / 0.8.0。

- 汉化基于上游 **v0.9.12**（commit `8b1f15d`）
- 目标设备：Anbernic RG DS Plus（BananaOS，aarch64 双屏）
- 汉化词条：**576 条**（英文 → 简体中文）

## 下载

| 文件 | 用途 |
|---|---|
| `BananaPlayer-0.9.12-zh-aarch64.zip` | **整机可用包**（推荐）：解压到 `/data/store/apps` 再跑一次 `install.sh`，菜单里就有带图标的「Banana Player」，点开即中文 |
| `banana-player-zh-0.2.0.zip` / `.tar.gz` | 源码包：补丁、完整源码、预编译二进制，供自建或审阅 |
| `prebuilt/banana-player-aarch64-zh` | 只有二进制，替换现有安装用 |

整机包校验：

| 项目 | 值 |
|---|---|
| 大小 | 36,347,759 字节 |
| SHA256 | `bf9e27a1efa391101d0dcac3d27902e06ca8114db19a48403ff430bf5b211eae` |
| 内含中文二进制 MD5 | `0c73e4d1dbc9ac042b5da4a16fc4f5b7` |

## 安装到设备

### 方式一：整机包（推荐，解压即用）

掌机终端或 SSH 里：

```sh
cd /data/store/apps
unzip -o /path/to/BananaPlayer-0.9.12-zh-aarch64.zip
sh /data/store/apps/bananaplayer/install.sh

# 掌机上没有 unzip 时：
# python3 -m zipfile -e /path/to/BananaPlayer-0.9.12-zh-aarch64.zip /data/store/apps
```

包里是上游 0.9.12 的完整运行时（`lib/`、`share/`、`java/`、`launch.sh`）加上中文二进制，不联网、不用另装依赖。`install.sh` 会：

1. 给 `launch.sh`、`bin/banana-player` 补可执行位；
2. 把 `assets/icon.png` 装到 `/data/store/tiles/images/bananaplayer-icon.png`；
3. 生成磁贴脚本 `/data/store/tiles/bananaplayer.sh`；
4. 在 `/data/store/tiles/gamelist.xml` 里给该条目补上名称、图标、简介（改动前自动备份为 `gamelist.xml.bak-zh-时间戳`）。

`install.sh` 是幂等的，重复执行不会产生重复条目。

回滚英文原版（包里带了官方二进制）：

```sh
D=/data/store/apps/bananaplayer
cp -f "$D/bin/banana-player.orig-0.9.12" "$D/bin/banana-player"
chmod +x "$D/bin/banana-player"
```

### 方式二：只替换二进制

已经有官方 0.9.12 安装时，只需换 `bin/banana-player`：

```sh
D=/data/store/apps/bananaplayer/bin
cp -a "$D/banana-player" "$D/banana-player.orig"    # 先备份原版
cp -a prebuilt/banana-player-aarch64-zh "$D/banana-player"
chmod +x "$D/banana-player"
```

预编译二进制：aarch64 ELF64，19,755,432 字节，MD5 `0c73e4d1dbc9ac042b5da4a16fc4f5b7`。

## 菜单图标

商店菜单由 `/data/store/tiles/gamelist.xml` 驱动，磁贴图标写在条目的 `<image>` 里：

```xml
<game>
	<path>./bananaplayer.sh</path>
	<name>Banana Player</name>
	<image>./images/bananaplayer-icon.png</image>
	<desc>Banana Player 0.9.12 简体中文版（汉化 0.1.0）：双屏媒体播放器……</desc>
</game>
```

此前用文件管理器导入的条目只有 `path` 和 `name`，没有 `<image>`，所以磁贴空白——`install.sh` 补的就是这一项。图标取自应用自带的 `share/banana-player/bananaplayer-tile.png`（512×512），另存一份到 `packaging/icon.png`。

## 语言切换

汉化由环境变量控制，优先级从高到低：

1. `BP_LANG=zh` 开启中文；`BP_LANG=en`（或其他非中文值）回到英文；
2. 未设 `BP_LANG` 时，按 `LC_ALL` / `LC_MESSAGES` / `LANG` 判断是否中文区域；
3. 都不满足时界面保持英文。

BananaOS 默认系统语言为 `zh-cn`，正常开机即为中文，无需额外设置。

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

## 从源码重建

两条路都可以：

**一是直接用本仓库的 `source/`**，它就是上游 v0.9.12 加汉化后的完整源码：

```sh
cd source
cmake -S . -B build
cmake --build build -j
```

交叉编译到 aarch64 所需的工具链与 sysroot 见 `source/DEVELOPMENT.md`（本仓库未收录）。编好后把产物放到 `prebuilt/banana-player-aarch64-zh`，再用下面的脚本重打整机包。

**二是对上游原版打补丁**，想要干净的上游历史时用这个：

```sh
git clone https://github.com/tonywei92/banana-player.git
cd banana-player
git checkout 8b1f15d          # v0.9.12
git apply /path/to/patches/banana-player-v0.9.12-zh.patch
```

**重打整机包**（需要 Linux，脚本会去下上游运行时）：

```sh
sh packaging/make-app-package.sh /tmp/out
```

补丁共改动 8 个文件（表内路径相对于源码根，本仓库中即 `source/` 下的同名文件）：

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
├── source/                                    # 完整源码：上游 v0.9.12 + 汉化，可直接构建
│   ├── CMakeLists.txt
│   ├── src/i18n.cpp                           # 词条表（576 条）
│   ├── src/i18n.h                             # 汉化接口声明
│   └── ...                                    # 上游其余源码与资源
├── prebuilt/banana-player-aarch64-zh          # 已编译好的 aarch64 中文版
└── packaging/                                 # 整机包素材与打包脚本
    ├── install.sh                             # 装图标、写磁贴、补 gamelist 条目
    ├── icon.png                               # 512×512 菜单图标
    ├── 中文说明.txt                            # 随包说明
    └── make-app-package.sh                    # 重建整机包
```

`source/` 里的上游开发文档（`docs/`）已剔除，需要时从上游仓库取。

## 更新日志

**0.2.0**

- 新增**整机可用包** `BananaPlayer-0.9.12-zh-aarch64.zip`：上游 0.9.12 运行时 + 中文二进制，解压到 `/data/store/apps` 即可运行；
- 新增 `packaging/install.sh`：一行装好菜单磁贴、图标和 `gamelist.xml` 条目，并补齐可执行位（幂等）；
- 修正菜单磁贴无图标的问题（`gamelist.xml` 条目缺 `<image>`）；
- 新增 `packaging/make-app-package.sh`，可从上游 releases 重建整机包。

**0.1.0**

- 首个版本：576 条词条的运行时汉化、完整补丁、完整源码、预编译二进制。

## 已知说明

- 中文比英文宽，词条刻意保持简短，以适配下屏 640×480 的逻辑宽度；
- 运行时拼接的完整句子（如「3 of 12」）只翻译固定部分，数字由程序填入；
- 界面里仍可能出现零散英文，通常是词条表未收录的碎片句或第三方内容，不影响使用；
- 整机包的 `VERSION` 保持 `0.9.12`，避免商店把它当成「有新版本」重下官方包覆盖汉化；但在播放器里执行更新或在商店里重新安装，汉化会被官方版覆盖，重新解压整机包即可恢复。

## 许可

上游 Banana Player 采用 MIT 许可，版权归 [tonywei92](https://github.com/tonywei92) 所有，见 [LICENSE](LICENSE)。本仓库的汉化代码与补丁同样以 MIT 许可发布；预编译二进制是上游作品的衍生作品，同样受 MIT 条款约束。

上游打包的字体（Pixelify Sans、Inter、Fusion Pixel Font 等）各自遵循 SIL Open Font License 1.1，它们随 `source/assets/fonts/` 一同分发，授权原文在同目录的 `licenses/` 下，保留原样即可。
