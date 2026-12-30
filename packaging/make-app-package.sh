#!/bin/sh
# 重建 Banana Player 中文版「整机可用包」：
#   上游 0.9.12 运行时 + 本仓库 prebuilt/ 的中文二进制 + 图标 + install.sh
#
# 用法： sh packaging/make-app-package.sh [输出目录]
# 依赖： curl、unzip、zip、sha256sum
set -e

here="$(cd "$(dirname "$0")" && pwd)"
repo="$(dirname "$here")"
out="${1:-$repo/build}"
UP=0.9.12
name="BananaPlayer-$UP-zh-aarch64.zip"
upstream_url="https://github.com/tonywei92/banana-player/releases/download/v$UP/BananaPlayer-$UP-aarch64.zip"

mkdir -p "$out"
cd "$out"

[ -f official.zip ] || {
	echo "== 下载上游运行时 $UP"
	curl -fL --retry 3 -o official.zip "$upstream_url"
}

zh="$repo/prebuilt/banana-player-aarch64-zh"
[ -f "$zh" ] || { echo "!! 缺少 $zh"; exit 1; }

rm -rf stage tree "$name" "$name.sha256"
mkdir -p stage tree
(cd stage && unzip -q ../official.zip)

echo "== 组装 bananaplayer/"
mkdir -p tree/bananaplayer
cp -a stage/BananaPlayer/. tree/bananaplayer/
rm -f tree/bananaplayer/bin/banana-player
install -m 0755 "$zh" tree/bananaplayer/bin/banana-player
install -m 0644 stage/BananaPlayer/bin/banana-player \
	tree/bananaplayer/bin/banana-player.orig-$UP
chmod 0755 tree/bananaplayer/launch.sh

install -m 0755 "$here/install.sh" tree/bananaplayer/install.sh
install -m 0644 "$here/中文说明.txt" tree/bananaplayer/中文说明.txt
mkdir -p tree/bananaplayer/assets
install -m 0644 "$here/icon.png" tree/bananaplayer/assets/icon.png

echo "== 打包 $name"
(cd tree && zip -r -X -q "../$name" bananaplayer)
sha256sum "$name" | tee "$name.sha256"

echo
echo "完成：$out/$name"
echo "中文二进制 MD5：$(md5sum tree/bananaplayer/bin/banana-player | cut -d' ' -f1)"
