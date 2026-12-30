#!/bin/sh
# Banana Player 简体中文版 · BananaOS 商店菜单集成
# 用法：把它解压到 /data/store/apps 后执行  sh /data/store/apps/bananaplayer/install.sh
D="$(cd "$(dirname "$0")" && pwd)"
TILES=/data/store/tiles
IMG="$TILES/images"
GL="$TILES/gamelist.xml"
ICON=bananaplayer-icon.png
REL="./images/$ICON"

echo "== 应用目录：$D"

# 1) 可执行位（zip 解压可能丢权限）
chmod +x "$D/launch.sh" "$D/bin/banana-player" 2>/dev/null
[ -f "$D/bin/banana-player.orig-0.9.12" ] && chmod +x "$D/bin/banana-player.orig-0.9.12" 2>/dev/null
echo "== 可执行位：已设置"

if [ ! -d "$TILES" ]; then
	echo "!! 没有 $TILES，跳过菜单集成（应用本身已可用）"
	exit 0
fi

# 2) 图标进 tiles/images
mkdir -p "$IMG"
if [ -f "$D/assets/icon.png" ]; then
	cp -f "$D/assets/icon.png" "$IMG/$ICON"
	chmod 666 "$IMG/$ICON" 2>/dev/null
	echo "== 图标：$IMG/$ICON"
else
	echo "!! 缺 assets/icon.png，图标不会显示"
fi

# 3) 磁贴脚本
printf '#!/bin/sh\n# Banana Player（简体中文版），由安装包生成\nexec "%s/launch.sh" "$@"\n' "$D" > "$TILES/bananaplayer.sh"
chmod 755 "$TILES/bananaplayer.sh"
echo "== 磁贴：$TILES/bananaplayer.sh"

# 4) gamelist.xml：补 name / image / desc（先备份）
if [ ! -f "$GL" ]; then
	echo "!! 没有 $GL，跳过条目更新"
elif ! command -v python3 >/dev/null 2>&1; then
	echo "!! 没有 python3，跳过条目更新"
else
	cp -f "$GL" "$GL.bak-zh-$(date +%Y%m%d%H%M%S)" 2>/dev/null
	python3 - "$GL" <<'PY'
import re, sys
p = sys.argv[1]
REL = './images/bananaplayer-icon.png'
NAME = 'Banana Player'
DESC = ('Banana Player 0.9.12 简体中文版（汉化 0.1.0）：双屏媒体播放器。上屏播放画面，'
        '下屏是控制与列表；支持本地视频、音乐、图片、网络与 SMB 共享，'
        '界面已整体汉化。由 tonywei92 开发，汉化 xboo1985。')
s = open(p, encoding='utf-8').read()
patched = [False]

def fix(m):
    b = m.group(0)
    if '<path>./bananaplayer.sh</path>' not in b:
        return b
    patched[0] = True
    if re.search(r'<name>.*?</name>', b, re.S):
        b = re.sub(r'<name>.*?</name>', '<name>%s</name>' % NAME, b, count=1, flags=re.S)
    else:
        b = b.replace('</path>', '</path>\n\t\t<name>%s</name>' % NAME, 1)
    if re.search(r'<image>', b):
        b = re.sub(r'<image>.*?</image>', '<image>%s</image>' % REL, b, count=1, flags=re.S)
    else:
        b = b.replace('</name>', '</name>\n\t\t<image>%s</image>' % REL, 1)
    if '<desc>' not in b:
        b = b.replace('<image>%s</image>' % REL,
                      '<image>%s</image>\n\t\t<desc>%s</desc>' % (REL, DESC), 1)
    return b

s = re.sub(r'\t<game>.*?</game>', fix, s, flags=re.S)
if not patched[0]:
    entry = ('\t<game>\n\t\t<path>./bananaplayer.sh</path>\n\t\t<name>%s</name>\n'
             '\t\t<image>%s</image>\n\t\t<desc>%s</desc>\n\t</game>\n') % (NAME, REL, DESC)
    s = s.replace('</gameList>', entry + '</gameList>')
open(p, 'w', encoding='utf-8').write(s)
print('== gamelist：%s' % ('已更新已有条目' if patched[0] else '已新增条目'))
PY
fi

# 5) 让前端重新读一次 gamelist（触摸时间戳；有的前端只在进菜单时重读）
touch "$GL" 2>/dev/null
echo
echo "全部完成。回到菜单（必要时退出重进商店页）即可看到带图标的 Banana Player。"
echo "回滚英文原版： cp -f \"$D/bin/banana-player.orig-0.9.12\" \"$D/bin/banana-player\" && chmod +x \"$D/bin/banana-player\""
