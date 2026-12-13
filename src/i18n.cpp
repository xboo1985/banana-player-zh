// The Chinese table. Keys are drawn strings exactly as the pages write them; a page that builds its line at run
// time ("3 of 12") matches only its fixed parts, which is why the table holds labels, headings and the shorter
// sentences rather than every assembled line.
#include "i18n.h"

#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace
{
	struct Pair
	{
		const char* en;
		const char* zh;
	};

	// Kept short on purpose: the bottom panel is 640x480 units, and Chinese sets wider than the English it replaces.
	const Pair TABLE[] = {
		// ---- the shell, Home's tiles and the rail ----
		{"Home", "主页"},
		{"Music", "音乐"},
		{"MUSIC", "音乐"},
		{"Videos", "视频"},
		{"VIDEOS", "视频"},
		{"Photos", "照片"},
		{"PHOTO", "照片"},
		{"Books", "书籍"},
		{"BOOK", "书"},
		{"Manga", "漫画"},
		{"MANGA", "漫画"},
		{"Files", "文件"},
		{"Browse Files", "浏览文件"},
		{"Browser", "浏览器"},
		{"Playlists", "播放列表"},
		{"Playlist", "播放列表"},
		{"Recent", "最近"},
		{"All recent", "全部最近"},
		{"Settings", "设置"},
		{"Quick settings", "快捷设置"},
		{"Network", "网络"},
		{"Info", "信息"},
		{"More", "更多"},
		{"Sections", "分区"},
		{"Search", "搜索"},
		{"Library", "媒体库"},
		{"Nothing played yet", "还没有播放记录"},
		{"Not started", "未开始"},
		{"Continue", "继续"},
		{"Continue reading", "继续阅读"},
		{"Last played", "最近播放"},
		{"Now playing", "正在播放"},
		{"Now", "现在"},
		{"NOW", "正在播放"},
		{"Liked", "我喜欢"},
		{"Like", "喜欢"},
		{"Shuffle Liked", "随机播放我喜欢"},
		{"Nothing liked yet", "还没有喜欢的曲目"},
		{"All", "全部"},
		{"All videos", "全部视频"},
		{"Albums", "专辑"},
		{"Artists", "艺术家"},
		{"Songs", "歌曲"},
		{"Folders", "文件夹"},
		{"No folders", "没有文件夹"},
		{"No connections yet", "还没有连接"},

		// ---- the transport and the player ----
		{"Play", "播放"},
		{"Pause", "暂停"},
		{"Paused", "已暂停"},
		{"Playing", "播放中"},
		{"Stop", "停止"},
		{"Next", "下一个"},
		{"Previous", "上一个"},
		{"Resume", "继续"},
		{"Play from the start", "从头播放"},
		{"Shuffle", "随机播放"},
		{"Repeat", "循环"},
		{"Loop", "循环"},
		{"Volume", "音量"},
		{"Mute", "静音"},
		{"Audio", "音频"},
		{"Audio: ", "音频："},
		{"Subtitles", "字幕"},
		{"Subtitle", "字幕"},
		{"Tracks", "轨道"},
		{"Tracks: ", "轨道："},
		{"Track", "轨道"},
		{"Chapters", "章节"},
		{"Chapter", "章节"},
		{"Equalizer", "均衡器"},
		{"Buffering", "缓冲中"},
		{"Bitrate", "码率"},
		{"Duration", "时长"},
		{"Album", "专辑"},
		{"Album art", "专辑封面"},
		{"Artist", "艺术家"},
		{"Author", "作者"},
		{"Title", "标题"},
		{"Year", "年份"},
		{"Genre", "流派"},
		{"Photo", "照片"},
		{"Video", "视频"},
		{"Zoom", "缩放"},
		{"Fit", "适应"},
		{"Fill", "填充"},
		{"Stretch", "拉伸"},
		{"Rotate", "旋转"},
		{"Playing on both screens", "双屏播放"},
		{"Subtitles look like this", "字幕效果预览"},
		{"Size", "字号"},
		{"Color", "颜色"},
		{"Border", "描边"},
		{"Font", "字体"},
		{"Small", "小"},
		{"Medium", "中"},
		{"Large", "大"},
		{"Larger", "更大"},
		{"Largest", "最大"},

		// ---- the browser and Files ----
		{"Open", "打开"},
		{"Open with", "用…打开"},
		{"Back", "返回"},
		{"Up", "上一级"},
		{"Copy", "复制"},
		{"Move", "移动"},
		{"Rename", "重命名"},
		{"Delete", "删除"},
		{"New folder", "新建文件夹"},
		{"Select", "选择"},
		{"Done", "完成"},
		{"Cancel", "取消"},
		{"Save", "保存"},
		{"Apply", "应用"},
		{"Change", "更改"},
		{"Choose", "选择"},
		{"Clear", "清除"},
		{"Check", "检查"},
		{"Empty", "空"},
		{"Added", "已添加"},
		{"Add", "添加"},
		{"Remove", "移除"},
		{"Removed", "已移除"},
		{"Add folder", "添加文件夹"},
		{"Add this folder", "添加这个文件夹"},
		{"Add files", "添加文件"},
		{"Sort", "排序"},
		{"Name", "名称"},
		{"Date", "日期"},
		{"Type", "类型"},
		{"Size", "大小"},
		{"Biggest first", "从大到小"},
		{"Ascending", "升序"},
		{"Show hidden folders", "显示隐藏文件夹"},
		{"Show in folder", "在文件夹中显示"},
		{"Its folder", "所在文件夹"},
		{"Storage", "存储"},
		{"Capacity", "容量"},
		{"Free", "可用"},
		{"Used", "已用"},
		{"All / none", "全选/全不选"},
		{"Download", "下载"},
		{"Downloading", "下载中"},
		{"Upload", "上传"},

		// ---- settings ----
		{"Display", "显示"},
		{"Display & sound", "显示与声音"},
		{"Sound", "声音"},
		{"Sound effect", "音效"},
		{"Brightness", "亮度"},
		{"Top brightness", "上屏亮度"},
		{"Bottom brightness", "下屏亮度"},
		{"Brightness & filter", "亮度与滤镜"},
		{"Theme", "主题"},
		{"Themes", "主题"},
		{"Match theme", "跟随主题"},
		{"Dark", "深色"},
		{"Light", "浅色"},
		{"Black", "黑色"},
		{"Sepia", "棕褐"},
		{"Pixel", "像素"},
		{"CJK pixel", "中文像素"},
		{"Sans", "无衬线"},
		{"Serif", "衬线"},
		{"Mono", "等宽"},
		{"Animation", "动画"},
		{"Off", "关"},
		{"On", "开"},
		{"Always", "总是"},
		{"Never", "从不"},
		{"Auto", "自动"},
		{"Autoplay", "自动播放"},
		{"Autoplay on", "自动播放 开"},
		{"Autoplay off", "自动播放 关"},
		{"History on", "播放历史 开"},
		{"History off", "播放历史 关"},
		{"Clear play history", "清除播放历史"},
		{"Press again to clear", "再按一次清除"},
		{"Resume on", "继续播放 开"},
		{"Resume off", "继续播放 关"},
		{"Button hotkeys", "按键快捷键"},
		{"Check for updates", "检查更新"},
		{"Looks for a new version now.", "立即检查新版本。"},
		{"Restart now", "立即重启"},
		{"Restart", "重启"},
		{"Language", "语言"},
		{"About", "关于"},
		{"Version", "版本"},
		{"Built with", "构建依赖"},
		{"Try again", "重试"},
		{"Press again", "再按一次"},

		// ---- books, manga, catalogs ----
		{"Books › Catalogs", "书籍 › 目录"},
		{"Catalogs", "目录"},
		{"Sources", "来源"},
		{"Servers", "服务器"},
		{"Add server", "添加服务器"},
		{"Add a server", "添加服务器"},
		{"Add a catalog", "添加目录"},
		{"Add connection", "添加连接"},
		{"Address", "地址"},
		{"Password", "密码"},
		{"Username", "用户名"},
		{"User", "用户"},
		{"Connect", "连接"},
		{"Connected", "已连接"},
		{"Disconnect", "断开"},
		{"Bookmark", "书签"},
		{"Bookmarks", "书签"},
		{"Bookmark this page", "收藏本页"},
		{"Bookmark added", "已添加书签"},
		{"Bookmark removed", "已取消书签"},
		{"Page", "页"},
		{"Pages", "页"},
		{"Book mode", "翻页模式"},
		{"Strip mode", "条漫模式"},
		{"Reading", "阅读"},
		{"All unread", "全部未读"},
		{"Library", "书库"},
		{"Author", "作者"},
		{"Publisher", "出版社"},
		{"Description", "简介"},
		{"Summary", "简介"},

		// ---- Settings' ten sections, as the shell names them ----
		{"Playback", "播放"},
		{"Subtitles", "字幕"},
		{"Music & sound", "音乐与声音"},
		{"Photos", "照片"},
		{"Reading", "阅读"},
		{"Files & history", "文件与记录"},
		{"Power & screens", "电源与屏幕"},
		{"Web dashboard", "网页控制台"},
		{"Updates", "更新"},
		{"About", "关于"},
		{"Settings \xE2\x80\xBA Power & screens", "设置 › 电源与屏幕"},
		// ---- the search page and its keyboard ----
		{"Search library", "搜索资料库"},
		{"Music, Videos and Books", "音乐、视频和书籍"},
		{"Videos, Music and Books", "视频、音乐和书籍"},
		{"Recent searches", "最近的搜索"},
		{"Space", "空格"},
		{"Del", "删除"},
		{"Clear", "清除"},
		{"Done", "完成"},
		{"Shift", "Shift"},
		// ---- the pages' second language: what the lists' notes and the hint bars say ----
		{"Your folders", "你的文件夹"},
		{"Your Folders", "你的文件夹"},
		{"Play / open", "播放/打开"},
		{"Select", "选择"},
		{"Page", "翻页"},
		{"Shuffle", "随机播放"},
		{"Quit", "退出"},
		{"Results", "结果"},
		{"Artists", "艺人"},
		{"Albums, songs", "专辑、歌曲"},
		{"View", "视图"},
		{"Home", "主页"},
		{"Back", "返回"},
		{"Play", "播放"},
		{"Pause", "暂停"},
		{"Open", "打开"},
		{"Delete", "删除"},
		{"Rename", "重命名"},
		{"Copy", "复制"},
		{"Move", "移动"},
		{"Paste", "粘贴"},
		{"New folder", "新建文件夹"},
		{"Search", "搜索"},
		{"Sort", "排序"},
		{"Filter", "筛选"},
		{"Refresh", "刷新"},
		{"Retry", "重试"},
		{"Loading", "加载中"},
		{"Loading…", "加载中…"},
		{"More", "更多"},
		{"Quick", "快捷"},
		{"Group", "分组"},
		{"Tab", "页签"},
		{"Main menu", "主菜单"},
		{"Show hidden folders", "显示隐藏文件夹"},
		{"nearly full", "快满了"},
		{"nearly Full", "快满了"},
		{"Scanning", "扫描中"},
		{"Reading", "读取中"},
		// ---- the Shell's own words: the top panel's Preview pane and the tiles' counts ----
		{"Extensions", "扩展"},
		{"None on", "未开启"},
		{"Open Files", "打开文件"},
		{"START HERE", "从这里开始"},
		{"MAIN MENU", "主菜单"},
		{"No songs yet", "还没有歌曲"},
		{"No videos yet", "还没有视频"},
		{"No books yet", "还没有书籍"},
		{"Manga reader", "漫画阅读器"},
		{"Play history is off", "播放记录已关闭"},
		{"Copy videos, songs and books onto a card, or open the Web dashboard to send them from a computer.",
		 "把视频、歌曲和书拷到存储卡上，或者打开网页控制台从电脑发送。"},
		{"Your videos, songs and books are in Files.", "你的视频、歌曲和书都在“文件”里。"},
		{"Theme: ", "主题："},
		{"Card out", "卡已拔出"},
		{"SD card 1", "SD 卡 1"},
		{"SD card 2", "SD 卡 2"},
		{"Internal storage", "内置存储"},
		{"Everything you played, newest first: videos, songs and books.", "全部播放记录，最新在前：视频、歌曲和书籍。"},
		{"Your cards and your network shares, folder by folder.", "存储卡与网络共享，按文件夹浏览。"},
		{"Every song on your cards, by album and by artist, and your playlists.", "卡上的全部歌曲，按专辑、艺人分类，以及你的播放列表。"},
		{"Every video on your cards, the unfinished ones first.", "卡上的全部视频，未看完的排在前面。"},
		{"Books, comics and documents on your cards.", "卡上的书籍、漫画和文档。"},
		{"What you add to Banana Player. Nothing of one runs until you turn it on.", "你为 Banana Player 添加的扩展；不开启前不会运行。"},
		{"Playback, subtitles, the screens, the theme and the rest. About is its last tile.", "播放、字幕、屏幕、主题等设置；关于在最后一格。"},
		{"Find a song, an album, an artist, a video or a book on your cards by its name.", "按名称搜索卡上的歌曲、专辑、艺人、视频或书籍。"},
		{"No playlists yet", "还没有播放列表"},
		{"What fills it shows here once your library has been read.", "媒体库读取完成后，这里会显示内容。"},
		{"Stopped for Manga", "漫画阅读器已暂停"},
		{"Played", "已播放"},
		// ---- a second sweep: what the menus, the about page and the dialogs say ----
		{"Clear Recent", "清空最近"},
		{"Details", "详细信息"},
		{"Delete connection", "删除连接"},
		{"Delete playlist", "删除播放列表"},
		{"Add connection", "添加连接"},
		{"Can't play this file", "无法播放此文件"},
		{"Can't reach it", "无法连接"},
		{"Couldn't read", "读取失败"},
		{"Couldn't save Liked", "无法保存“我喜欢”"},
		{"Aspect: ", "画面比例："},
		{"Chapter ", "章节 "},
		{"Chapters ", "章节 "},
		{"Bottom", "下屏"},
		{"Down", "下"},
		{"Up", "上"},
		{"Contrast", "对比度"},
		{"Adjust", "调整"},
		{"Adjust:", "调整："},
		{"Presets", "预设"},
		{"All presets...", "全部预设…"},
		{"Ambient mode", "氛围模式"},
		{"A photo every 5 s", "每 5 秒一张照片"},
		{"Group", "分组"},
		{"Update", "更新"},
		{"Update to ", "更新到 "},
		{"Zoom kept", "缩放保持"},
		{"The lid pauses", "合盖暂停"},
		{"the lid keeps playing", "合盖继续播放"},
		{"Off in incognito", "无痕时关闭"},
		{"Each opens whole", "每个都整页打开"},
		{"Up to 150%", "最高 150%"},
		{"Empty", "空"},
		{"Yes", "是"},
		{"No", "否"},
		{"Hidden", "隐藏"},
		{"Shown", "显示"},
		{"Help", "帮助"},
		{"Support", "支持"},
		{"Web dashboard", "网页控制台"},
		{"Pin", "PIN 码"},
		{"Opened in a browser", "已在浏览器打开"},

		// ---- the answers the pages give ----
		{"Loading", "加载中"},
		{"Loading…", "加载中…"},
		{"Please wait", "请稍候"},
		{"Not available", "不可用"},
		{"Unavailable", "不可用"},
		{"Failed", "失败"},
		{"Error", "错误"},
		{"Retry", "重试"},
		{"Yes", "是"},
		{"No", "否"},
		{"OK", "确定"},
		{"Close", "关闭"},
		{"Quit", "退出"},
		{"Exit", "退出"},
		{"Banana Player closes.", "Banana Player 将关闭。"},
		{"Are you sure?", "确定吗？"},
		{"This can't be undone.", "此操作无法撤销。"},
		{"Press again to quit", "再按一次退出"},
		{"Nothing here yet", "这里还是空的"},
		{"No results", "没有结果"},
		{"Not found", "未找到"},
		{"Offline", "离线"},
		{"Online", "在线"},
		{"Battery", "电量"},
		{"Battery percentage", "电量百分比"},
		{"Clock", "时钟"},
		{"Wi-Fi", "无线网络"},
		{"Bluetooth", "蓝牙"},
		{"Sleep", "休眠"},
		{"Reboot", "重启"},
		{"Shut down", "关机"},

		// ---- first-launch setup (ui_setup) ----
		{"Welcome to Banana Player", "欢迎使用 Banana Player"},
		{"Console UI", "控制台界面"},
		{"Normal", "经典界面"},
		{"How should the app look?", "应用界面选哪种？"},
		{"When you close the lid", "合盖时做什么"},
		{"Keep playing", "继续播放"},
		{"New: Console UI", "新：控制台界面"},
		{"Recommended", "推荐"},
		{"The sections in a rail at the left.", "分区在左侧栏排列。"},
		{"Playback pauses and the handheld", "暂停播放，掌机"},
		{"sleeps, as usual.", "照常休眠。"},
		{"The sound goes on with the lid shut.", "合盖后声音继续。"},
		{"Then the power key pauses and", "之后电源键暂停，"},
		{"plays, and holding a volume key skips.", "长按音量键快进/快退。"},
		{"Next: what closing the lid does.", "下一步：合盖行为。"},
		{"Then the app opens as you chose.", "应用将按你的选择启动。"},
		{"START opens Settings.", "START 打开设置。"},
		{"A main menu of big tiles; every page", "大磁贴主菜单；每个页面"},
		{"uses the whole screen. START opens", "占满全屏。START 打开"},
		{"the menu from anywhere.", "在任意位置呼出菜单。"},

		// ---- picture / photo sheet and the player's own sheets ----
		{"Picture", "画面"},
		{"Gamma", "伽马"},
		{"Saturation", "饱和度"},
		{"Strength", "强度"},
		{"10% steps", "10% 步进"},
		{"Only this video", "仅此视频"},
		{"Pan area", "取景区"},
		{"D-PAD", "方向键"},
		{"D-pad", "方向键"},
		{"Photo settings", "照片设置"},
		{"Use for", "用于"},
		{"None for Off", "关时无"},
		{"Up next", "下一首"},
		{"Speed", "速度"},
		{"Effects", "效果"},
		{"Equalizer, effects, visualizer", "均衡器、效果、可视化"},
		{"Sound FX", "音效"},
		{"Sleep timer", "定时关闭"},
		{"Slideshow", "幻灯片"},
		{"Stop slideshow", "停止幻灯片"},
		{"Slideshow stopped", "幻灯片已停止"},
		{"Slideshow: a photo every 5 s", "幻灯片：每 5 秒一张照片"},
		{"Loop all", "列表循环"},
		{"Play from here", "从此处播放"},
		{"Play on", "播放到"},
		{"Play on...", "播放到…"},
		{"The next song plays", "下一首自动播放"},
		{"A new shuffled round", "重新随机一轮"},
		{"Picked by Autoplay", "自动播放推荐"},
		{"Match album art", "匹配专辑封面"},
		{"Hold: play it here", "长按：在此播放"},
		{"Keep holding...", "长按中…"},
		{"Lock touch", "锁定触摸"},
		{"Unlock touch", "解锁触摸"},
		{"Touch locked: hold the lock 1 s to unlock", "触摸已锁：长按锁 1 秒解锁"},
		{"Keep zoom", "保持缩放"},
		{"Reset to", "重置为"},
		{"Save as", "另存为"},
		{"Save to", "保存到"},
		{"Save as new preset...", "存为新预设…"},
		{"Preset", "预设"},
		{"Level", "级别"},
		{"Band", "频段"},
		{"Row", "行"},
		{"Left", "左"},
		{"Right", "右"},
		{"Prev", "上一个"},
		{"One", "单个"},
		{"This is the first one", "已是第一个"},
		{"This is the last one", "已是最后一个"},
		{"End of the list", "列表末尾"},
		{"Nothing after this", "后面没有了"},
		{"Deleted", "已删除"},
		{"Remove from list", "从列表移除"},
		{"The playlist itself is unchanged", "列表本身不变"},
		{"Songs it added stay in the list", "加入的歌曲保留在列表中"},
		{"No audio in this file", "此文件无音频"},
		{"None in this file", "此文件中无"},
		{"Lost the connection", "连接已断开"},
		{"Waiting for", "等待"},
		{"Waiting for a tap there", "等待此处点按"},
		{"Handheld", "本机"},
		{"Plays on the handheld only", "仅在本机播放"},
		{"Playing now", "正在播放"},
		{"Paused here", "暂停于此"},
		{"Paused there", "暂停于彼"},
		{"Paused in", "暂停于"},
		{"Screen off", "息屏"},
		{"Turn off", "关闭"},
		{"Turn on", "开启"},
		{"Web dashboard on", "网页控制台 开"},
		{"Web dashboard off", "网页控制台 关"},
		{"What's playing stops.", "正在播放的将停止。"},
		{"The Web dashboard turns off while incognito is on.", "无痕模式开启时网页控制台关闭。"},
		{"Lid or sleep in incognito:", "无痕下合盖/休眠："},
		{"Turn on incognito?", "开启无痕模式？"},
		{"Quit Banana Player?", "退出 Banana Player？"},
		{"Wrong user or password", "用户名或密码错误"},

		// ---- books › catalogs (OPDS) ----
		{"Catalog", "目录"},
		{"No catalogs yet", "还没有目录"},
		{"No Wi-Fi", "无 Wi-Fi"},
		{"Covers", "封面"},
		{"Read", "阅读"},
		{"Saved", "已保存"},
		{"Accept", "接受"},
		{"Authorization", "授权"},
		{"Test connection", "测试连接"},
		{"Search this catalog", "搜索此目录"},
		{"Download again", "重新下载"},
		{"Open the Shelf", "打开书架"},
		{"On card", "已存卡上"},
		{"None", "无"},
		{"Unknown author", "佚名"},
		{"No summary.", "暂无简介。"},
		{"Books from a catalog", "来自目录的书籍"},
		{"Project Gutenberg", "古腾堡计划"},
		{"Try Gutenberg", "试试古腾堡"},
		{"Found on this network", "在此网络找到"},
		{"No card to save it on", "没有可保存的卡"},
		{"No network in this build", "此版本无网络功能"},
		{"No network in this build.", "此版本无网络功能。"},
		{"No EPUB, PDF, TXT, CBZ or CBR of this book", "此书没有 EPUB/PDF/TXT/CBZ/CBR 文件"},
		{"This folder of the catalog is empty.", "此目录文件夹为空。"},
		{"Loading the next page…", "正在加载下一页…"},
		{"Searching", "搜索中"},
		{"Opening", "打开中"},
		{"Saved to Books", "已存入书籍"},
		{"Download books from your Calibre library, or from any OPDS", "从 Calibre 书库或任意 OPDS 下载书籍"},
		{"A password is sealed on Save and never shown again.", "密码保存后加密封存，不再显示。"},
		{"It asks for a sign-in", "需要登录"},
		{"The catalog asks for a sign-in.", "该目录要求登录。"},
		{"The sign-in was refused", "登录被拒绝"},
		{"The sign-in was refused.", "登录被拒绝。"},
		{"It leads nowhere", "链接无效"},
		{"It answers with something that is not a catalog", "返回内容不是目录"},
		{"Not a catalog: it answers with something else", "不是目录：返回了其他内容"},
		{"The catalog sent a web page, not a book.", "目录返回的是网页，不是书籍。"},
		{"Its search can't be read", "无法读取其搜索"},
		{"This catalog asks for a sign-in", "此目录要求登录"},
		{"The catalog's own search: what it matches is its choice.", "目录自带搜索，匹配结果由它决定。"},
		{"Couldn't save it", "保存失败"},
		{"It couldn't be written on the card.", "无法写入存储卡。"},
		{"Not enough room: it needs", "空间不足：需要"},
		{"That address can't be used", "该地址不可用"},
		{"Type the address first", "请先输入地址"},
		{"The test didn't work:", "测试未通过："},
		{"Try another", "换一个试试"},
		{"Search again", "重新搜索"},
		{"See all", "查看全部"},
		{"Download the", "下载"},
		{"EPUB", "EPUB"},

		// ---- home, shell, sources, extensions ----
		{"Back to Normal", "切回经典界面"},
		{"The rail at the left; START opens Settings", "左侧栏；START 打开设置"},
		{"Start here", "从这里开始"},
		{"Nothing yet", "还没有"},
		{"History is off", "历史记录已关闭"},
		{"Manage extensions", "管理扩展"},
		{"No extensions are on", "未开启任何扩展"},
		{"Open Manga", "打开漫画"},
		{"Manga reader is on", "漫画阅读器已开启"},
		{"More extensions come with later versions.", "更多扩展将在后续版本提供。"},
		{"Where music comes from", "音乐来源"},
		{"Where videos come from", "视频来源"},
		{"Where books come from", "书籍来源"},
		{"Where ... come from", "来源"},
		{"No folder yet", "还没有文件夹"},
		{"Clean style", "简洁样式"},
		{"Recent cleared", "已清除最近"},
		{"Remove from Recent", "从最近移除"},
		{"Removed from Recent", "已从最近移除"},
		{"Clear missing", "清除缺失项"},
		{"Go to it", "前往"},
		{"Its list is gone", "列表已清空"},
		{"Songs and videos", "歌曲和视频"},
		{"Songs, videos and books", "歌曲、视频和书籍"},
		{"What you play shows up here, so you can carry on.", "播放记录显示在这里，方便接着看。"},
		{"What you play shows here", "播放记录显示在这里"},
		{"A main menu; every page the whole width", "主菜单；每个页面占满宽度"},
		{"Comics and manga from files, servers and sources", "来自文件、服务器和来源的漫画"},
		{"Comics need the Manga reader", "漫画需要漫画阅读器"},
		{"Don't ask again", "不再询问"},
		{"Welcome", "欢迎"},
		{"Web", "网页"},
		{"Read only", "只读"},
		{"Your cards", "你的卡"},
		{"Find on the network", "在网络中查找"},
		{"Select files", "选择文件"},
		{"Edit connection", "编辑连接"},
		{"Add to", "添加到"},
		{"Add a folder to", "添加文件夹到"},
	};

	std::unordered_map<std::string, std::string> build()
	{
		std::unordered_map<std::string, std::string> m;
		m.reserve(sizeof TABLE / sizeof TABLE[0] * 2);
		for (auto& p : TABLE) m.emplace(p.en, p.zh);
		return m;
	}

	bool askedForChinese()
	{
		auto zh = [](const char* v) {
			if (!v) return false;
			while (*v)
			{
				if (!strncmp(v, "zh", 2) || !strncmp(v, "ZH", 2) || !strncmp(v, "Zh", 2)) return true;
				v++;
			}
			return false;
		};
		// BP_LANG wins (the launcher sets it); LANG and LC_ALL are what a shell gives. BP_LANG=en goes back to English.
		if (zh(getenv("BP_LANG"))) return true;
		if (const char* l = getenv("BP_LANG")) if (*l) return false;	// any other BP_LANG, "en" among them: English
		if (zh(getenv("LC_ALL")) || zh(getenv("LC_MESSAGES")) || zh(getenv("LANG"))) return true;
		// nothing said Chinese: a device whose locale is plain C still gets the Chinese this build was made for
		const char* loc[3] = {getenv("LC_ALL"), getenv("LC_MESSAGES"), getenv("LANG")};
		for (const char* v : loc)
		{
			if (!v || !*v) continue;
			if (!strncmp(v, "C", 1) || !strncmp(v, "POSIX", 5)) continue;
			return false;	// a real locale that is not Chinese: leave the pages English
		}
		return true;
	}
}

namespace i18n
{
	bool on()
	{
		static const bool yes = askedForChinese();
		return yes;
	}

	// Lines the pages build at run time: "<n> items", "3 of 12". Their words are translated, the numbers kept.
	const std::string& counted(const std::string& s)
	{
		static const struct { const char* tail; const char* zh; } UNITS[] = {
			{" cards", " 张卡片"}, {" card", " 张卡片"}, {" items", " 项"}, {" item", " 项"},
			{" songs", " 首"}, {" song", " 首"}, {" videos", " 个视频"}, {" video", " 个视频"},
			{" photos", " 张照片"}, {" photo", " 张照片"}, {" books", " 本"}, {" book", " 本"},
			{" folders", " 个文件夹"}, {" folder", " 个文件夹"}, {" albums", " 张专辑"}, {" album", " 张专辑"},
			{" artists", " 位艺人"}, {" artist", " 位艺人"}, {" playlists", " 个列表"}, {" playlist", " 个列表"},
			{" chapters", " 章"}, {" chapter", " 章"}, {" pages", " 页"}, {" page", " 页"},
			{" tracks", " 首"}, {" track", " 首"}, {" files", " 个文件"}, {" file", " 个文件"},
		};
		static std::vector<std::string> ring(16);
		static size_t next = 0;
		size_t i = 0;
		while (i < s.size() && s[i] >= '0' && s[i] <= '9') i++;
		if (i == 0 || i > 9) return s;	// no count in it
		const std::string num = s.substr(0, i), tail = s.substr(i);
		for (auto& u : UNITS)
			if (tail == u.tail)
			{
				std::string& out = ring[next++ % ring.size()];
				out = num + u.zh;
				return out;
			}
		return s;
	}

	// Sentences with a figure in them: "20 GB Free", "11 GB used of 31 GB", "Theme: Dark". The words change, the figures stay.
	const std::string& phrased(const std::string& s)
	{
		static std::vector<std::string> ring(16);
		static size_t next = 0;
		auto keep = [](const std::string& t) -> const std::string& {
			std::string& out = ring[next++ % ring.size()];
			out = t;
			return out;
		};
		if (s.size() > 5 && s.compare(s.size() - 5, 5, " Free") == 0 && s.find("B ") != std::string::npos)
			return keep(s.substr(0, s.size() - 5) + " 可用");
		if (size_t at = s.find(" used of "); at != std::string::npos)
			return keep("已用 " + s.substr(0, at) + "，共 " + s.substr(at + 9));
		// the search page's own line: "Music, Videos and Books · 12 names"
		if (s.find("Music, Videos and Books") != std::string::npos)
		{
			std::string o = s;
			size_t at = o.find("Music, Videos and Books");
			o.replace(at, 23, "音乐、视频和书籍");
			if (size_t n = o.rfind(" names"); n != std::string::npos)
			{
				size_t b = n;
				while (b > 0 && o[b - 1] >= '0' && o[b - 1] <= '9') b--;
				if (b < n) o = o.substr(0, b) + " " + o.substr(b, n - b) + " 个";
			}
			return keep(o);
		}
		if (s.rfind("Theme: ", 0) == 0) return keep("主题：" + s.substr(7));
		if (s.rfind("Aspect: ", 0) == 0) return keep("画面比例：" + s.substr(8));
		if (s.rfind("Audio: ", 0) == 0) return keep("音轨：" + s.substr(7));
		// storage labels embedded in a composed line ("Played · 3:32 · SD card 1")
		std::string o = s;
		{
			auto rep = [&](const char* from, const char* to) {
				size_t at = 0;
				while ((at = o.find(from, at)) != std::string::npos) { o.replace(at, std::strlen(from), to); at += std::strlen(to); }
			};
			rep("Internal storage", "内置存储");
			rep("SD card 2", "SD 卡 2");
			rep("SD card 1", "SD 卡 1");
		}
		if (s.rfind("Played · ", 0) == 0) return keep("已播放 · " + o.substr(10));
		if (s.rfind("Stopped at ", 0) == 0) return keep("已停在 " + o.substr(11));
		if (s.rfind("Folder on ", 0) == 0) return keep("位于 " + o.substr(10));
		if (o != s) return keep(o);
		// the Music tile's "<n> songs · <n> lists" summary
		{
			size_t dot = s.find(" · ");
			if (dot != std::string::npos)
			{
				auto numUnit = [](const std::string& t, std::string& num, std::string& unit) -> bool {
					size_t sp = t.find(' ');
					if (sp == std::string::npos) return false;
					num = t.substr(0, sp);
					unit = t.substr(sp + 1);
					for (char c : num) if (c < '0' || c > '9') return false;
					return true;
				};
				std::string n1, u1, n2, u2;
				if (numUnit(s.substr(0, dot), n1, u1) && numUnit(s.substr(dot + 3), n2, u2))
				{
					if ((u1 == "song" || u1 == "songs") && (u2 == "list" || u2 == "lists"))
						return keep(n1 + " 首 · " + n2 + " 个列表");
					if ((u1 == "video" || u1 == "videos") && (u2 == "list" || u2 == "lists"))
						return keep(n1 + " 个视频 · " + n2 + " 个列表");
				}
			}
		}
		return s;
	}

	const std::string& tr(const std::string& s)
	{
		if (!on() || s.empty()) return s;
		static const std::unordered_map<std::string, std::string> table = build();
		auto it = table.find(s);
		if (it != table.end()) return it->second;
		const std::string& c = counted(s);
		if (&c != &s) return c;
		return phrased(s);
	}
}
