<h1 align="center">MaliBridge（中文说明）</h1>

<p align="center"><b>在使用 Mali GPU 的安卓手机和平板上玩 Steam 和 PC 游戏</b><br>
天玑、Helio、Tensor、Exynos、玄戒、麒麟和紫光展锐。不需要 root，也不需要另外安装 GPU 驱动。</p>

<p align="center"><b>v0.5.8 让 DirectX 12 游戏能启动了。在 v0.5.9 里，你真的能玩了，配合 ZeroFG 和性能强的设备效果最好。</b><br>
其中许多大型游戏都运行在 MLD3D 上，这是我们自己为 Mali 做的 DirectX 12。</p>

<p align="center"><b>节日快乐！🎄 我把这次更新提前发布了，让你在假期里就能玩。</b></p>

<p align="center"><img src="docs/img/christmas-loading-and-start.webp" alt="MaliBridge 的圣诞加载画面，接着是启动影片：标志在飘雪中亮起" width="860"></p>

<p align="center">
  <img src="docs/img/malibridge-logo.png" alt="MaliBridge logo" height="44" align="middle">&nbsp;&nbsp;
  <b>基于 <a href="https://gitlab.com/droiddeck/DroidDeck">DroidDeck</a></b>&nbsp;&nbsp;
  <a href="https://gitlab.com/droiddeck/DroidDeck"><img src="docs/img/droiddeck-logo.png" alt="DroidDeck logo" height="44" align="middle"></a>
</p>

<p align="center">
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><img alt="下载" src="https://img.shields.io/badge/%E4%B8%8B%E8%BD%BD-v0.5.9.1-2ea44f?style=for-the-badge&logo=android&logoColor=white"></a>
  <a href="https://github.com/ASEbrahim/MaliBridge/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/ASEbrahim/MaliBridge/total?style=for-the-badge&label=downloads&color=blue"></a>
  <a href="https://discord.gg/9xC67qTjDq"><img alt="Discord" src="https://img.shields.io/badge/Discord-join-5865F2?style=for-the-badge&logo=discord&logoColor=white"></a>
  <a href="#交流与支持"><img alt="支持" src="https://img.shields.io/badge/Support-early%20access-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white"></a>
</p>

<p align="center">
  <a href="INSTALL.zh-CN.md"><b>安装指南</b></a> ·
  <a href="#我的设备能用吗"><b>我的设备能用吗？</b></a> ·
  <a href="#能运行的游戏"><b>游戏</b></a> ·
  <a href="https://malibridge.com/"><b>玩家结果</b></a> ·
  <a href="#获取帮助"><b>获取帮助</b></a> ·
  <a href="README.md"><b>English</b></a>
</p>

> 这是英文 README 的中文翻译。如有出入，以[英文版](README.md)为准，那里更新得最快。

<p align="center"><b>v0.5.9.1 新内容</b><br>
新手机又能完成设置了，应用应该也会自动装好 DroidDeck 的 Proton。更多游戏可以直接在应用里使用 Nexus Mods 上的模组，《只狼》的每个模组都可以单独开关。战网（Battle.net）又能打开了，部分从设备存储里添加的游戏可能会变快，《生化危机 2》和《生化危机 4》可能会稍微快一点。如果你的设置卡住了，直接覆盖安装，再点一次“游玩 Steam”。请叫它 MaliBridge 或 DroidDeck MaliBridge。<a href="https://github.com/ASEbrahim/MaliBridge/releases/tag/v0.5.9.1">全部新内容</a></p>

<p align="center"><a href="https://youtu.be/OGmHXUAus38"><img src="docs/img/update-059-video.jpg" alt="视频：MaliBridge v0.5.9 更新" width="800"></a></p>
<p align="center"><b>视频里用的全部设置：</b> <a href="https://malibridge.com/settings">malibridge.com/settings</a></p>
<table align="center">
<tr>
<td align="center" valign="top" width="50%"><a href="https://youtu.be/LQ5mBSlpeP0"><img src="docs/img/eldenring-runs-video.jpg" alt="视频：《艾尔登法环》" width="400"></a><br><i>《艾尔登法环》<br>在我的三星平板上</i></td>
<td align="center" valign="top" width="50%"><a href="https://youtu.be/GD2e6PFCIiY"><img src="docs/img/sekiro-mods-video.jpg" alt="视频：《只狼》模组" width="400"></a><br><i>《只狼》模组<br>在我的三星平板上</i></td>
</tr>
<tr>
<td align="center" valign="top" width="50%"><a href="https://youtu.be/JUoHC59XowE"><img src="docs/img/reddead2-video.jpg" alt="视频：《荒野大镖客：救赎 2》" width="400"></a><br><i>《荒野大镖客：救赎 2》<br>在我的三星平板上</i></td>
<td align="center" valign="top" width="50%"><a href="https://youtu.be/IFwgoIdgQW0"><img src="docs/img/requiem-12gb-video.jpg" alt="视频：《生化危机：安魂曲》，12 GB" width="400"></a><br><i>《生化危机：安魂曲》<br>12 GB 内存的三星平板</i></td>
</tr>
</table>

## [0.5.9 亮点](#v059-新内容)

- **《荒野大镖客：救赎 2》**：现在可玩，开 ZeroFG 后很流畅
- **《生化危机：安魂曲》**：用 MLD3D 可玩，需要 12 GB 或以上
- **《黑手党 II》（经典版）**：运行得很好
- **《零 ～红蝶～ REMAKE》**（Fatal Frame II）：能用 MLD3D 在高端设备上运行
- **《寂静岭 f》**：能启动
- **40 多款其他游戏**：玩家们跑起来了
- **ZeroFG** 帧生成：流畅了很多
- **很多游戏**现在应该不需要开发者选项就能运行

**提示：** FSR 和帧生成比低画质更有用。

<table align="center">
<tr>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/4jYCvr9dT1o"><img src="docs/img/cyberpunk-059-video.jpg" alt="视频：《赛博朋克 2077》" width="400"></a><br><i>《赛博朋克 2077》</i></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/xH6u9MKjixo"><img src="docs/img/requiem-059-video.jpg" alt="视频：《生化危机：安魂曲》" width="400"></a><br><i>《生化危机：安魂曲》</i></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/QfR6VRBNbZI"><img src="docs/img/re4-059-video.jpg" alt="视频：《生化危机 4》" width="400"></a><br><i>《生化危机 4》</i></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/W3yL-D3JH8U"><img src="docs/img/eldenring-059-video.jpg" alt="视频：《艾尔登法环》" width="400"></a><br><i>《艾尔登法环》</i></td>
</tr>
<tr>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/ZDUZUPgXY7Y"><img src="docs/img/re3-059-video.jpg" alt="视频：《生化危机 3》" width="400"></a><br><i>《生化危机 3》</i></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/VA-uAaDr2Is"><img src="docs/img/nier-059-video.jpg" alt="视频：《尼尔：机械纪元》" width="400"></a><br><i>《尼尔：机械纪元》</i></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/8Ib5GmSTJYg"><img src="docs/img/update-058-video.jpg" alt="视频：一个视频里的 10 款游戏，v0.5.8" width="400"></a><br><i>一个视频里的 10 款游戏，v0.5.8</i></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/j32-ADueh7g"><img src="docs/img/whatis-video.jpg" alt="视频：MaliBridge 是什么？" width="400"></a><br><i>MaliBridge 是什么？</i></td>
</tr>
</table>
<p align="center">都是在我的 Galaxy Tab S11 Ultra 和 Tab S10+ 上拍的。v0.5.9 的视频是用 v0.5.9 完成之前的测试版和抢先体验版拍的。<br>
更多视频：<a href="https://youtu.be/9x2eQnHzUZk">《光与影：33号远征队》（有剧透）</a> · <a href="https://youtu.be/_Ds2skRPqbs">《寂静岭 2》</a> · <a href="https://youtu.be/EeXuRGuZ9dI">《幽灵行者》</a> · <a href="https://youtu.be/XMgH4qHb-xc">《生化危机 村庄》</a> · <a href="https://youtu.be/mUKfpkeGiMo">《巫师 3》</a><br>
<a href="https://www.youtube.com/@malibridge">全部视频</a> · <a href="https://space.bilibili.com/3747573858831484">哔哩哔哩</a></p>

## 下载和安装

为 Mali GPU 制作。需要 Android 8 或更新版本、8 GB 内存，大型游戏要 12 GB。

Pixel 10 和 11（PowerVR）以及少数三星 Xclipse 设备也能运行游戏，但还处于早期。骁龙？请用官方 DroidDeck。

1. 从 [Releases](https://github.com/ASEbrahim/MaliBridge/releases/latest) 安装 APK。更新时先在游戏里存档，再直接覆盖安装，不要卸载。
2. 打开 **DroidDeck Mali**，启动 **Steam** 并登录。
3. 如果应用问要不要试试不用开发者选项，点**试试**。

> [!IMPORTANT]
> 请只从这个页面下载。其他网站上的可能是旧的，或者被改过。

## 它有多快？

**已在 250 多种手机和平板型号上测试过 1,000 多款游戏。** 测试过是指显示出了画面，不代表每一款都运行得好。在 [MaliBridge.com](https://malibridge.com/) 上查你的手机。

<details open>
<summary><b>运行得很好的游戏（图片）</b></summary>

<p align="center"><img src="docs/img/dx12-games-059-zh.webp" alt="用 MaliBridge 运行得很好的 DirectX 12 游戏" width="860"></p>

</details>

<details open>
<summary><b>我两台平板上的帧数</b></summary>

读自 v0.5.9 视频里的计数器。除《只狼》外都开着 ZeroFG。fps 是游戏自己的帧数，“开 ZeroFG 后”是你看到的帧数。每款游戏的设置：[malibridge.com/settings](https://malibridge.com/settings)

| 游戏 | 平板 | fps | 开 ZeroFG 后 | 场景 |
|---|---|---|---|---|
| 《生化危机 3》 | S11 Ultra | 36-51 | 72-103 |  |
| 《生化危机 2》 | S11 Ultra | 36-46 | 71-92 | 低画质 |
| 《生化危机 2》 | S11 Ultra | 24-29 | 48-58 | 最高画质 |
| 《黑手党 II》（试玩版） | S10+ | 39-46 | 79-91 |  |
| 《尼尔：机械纪元》 | S11 Ultra | 35-40 | 70-81 |  |
| GTA V | S11 Ultra | 29-48 | 58-95 |  |
| 《生化危机 4》 | S11 Ultra | 28-34 | 55-67 | 城堡 |
| 《生化危机 4》 | S11 Ultra | 25-29 | 50-58 | 村庄，开 FSR 2 |
| 《生化危机：安魂曲》 | S11 Ultra | 26-33 | 57-65 | 酒店 |
| 《生化危机：安魂曲》 | S10+ | 24-31 | 48-63 | 小巷，开 FSR 1 |
| 《生化危机：安魂曲》 | S10+ | 20-23 | 41-45 | 小巷，不开 FSR |
| 《荒野大镖客：救赎 2》 | S11 Ultra | 23-37 | 45-74 | 低画质，开 FSR 2 |
| 《荒野大镖客：救赎 2》 | S11 Ultra | 20-22 | 41-44 | 夜间战斗，贴图极高 |
| 《荒野大镖客：救赎 2》 | S11 Ultra | 25-43 | 49-86 | 谷仓战斗和骑马，贴图极高 |
| 《只狼》 | S11 Ultra | 27-35 |  |  |
| 《赛博朋克 2077》 | S11 Ultra | 24-28 | 48-56 |  |
| 《匹诺曹的谎言》 | S11 Ultra | 23-32 | 46-63 |  |
| 《巫师 3》（DX12） | S11 Ultra | 22-29 | 44-58 |  |
| 《艾尔登法环》 | S11 Ultra | 19-22 | 37-44 |  |

</details>

<details>
<summary><b>更多帧数，不开 ZeroFG</b></summary>

来自我自己用 v0.5.8 和 v0.5.9 版本的游玩，大多是和视频里不同的场景。平板发热时会慢很多。

| 游戏 | Tab S11 Ultra（Mali-G925，16 GB） | Tab S10+（Mali-G720，12 GB） |
|---|---|---|
| 《生化危机 2》 | 50-60 fps，警察局 |  |
| 《生化危机 3》 | 44-59 fps，市中心也一样 |  |
| 《生化危机 村庄》 | 40-60 fps，室内，雪地里 21-36 |  |
| 《尼尔：机械纪元》 | 36-48 fps，城市废墟，战斗 |  |
| 《黑手党 II》（试玩版） |  | 38-52 fps，在城里开车 |
| GTA V | 33-42 fps，警察追逐 |  |
| 《幽灵行者》 | 31-40 fps |  |
| 《只狼》 | 30-38 fps，Boss 战 |  |
| 《生化危机：安魂曲》 | 28-38 fps，酒店里，街上 20-24 | 约 30 fps，酒店里，街上约 19 |
| 《生化危机 4》 | 23-33 fps，城堡和射击场 | 约 15-22 fps |
| 《艾尔登法环》 | 18-27 fps，神授塔内约 35 | 15-20 fps |
| 《光与影：33号远征队》 | 20-26 fps，战斗 |  |
| 《赛博朋克 2077》 | 19-26 fps，战斗和开车 |  |

</details>

## v0.5.9.1 新内容

这是 v0.5.9 之后的一次较小的更新。这些游戏我只能在自己的设备上试，所以你的游戏运行得怎么样，请告诉我。每一项都在[发布页](https://github.com/ASEbrahim/MaliBridge/releases/tag/v0.5.9.1)上。

- **初次设置：** 新手机又能完成设置了，应用应该也会自动装好 DroidDeck 的 Proton
- **Nexus Mods：** 可以在应用里安装模组。使用模组时请只离线游玩。《只狼》、《艾尔登法环》和《黑暗之魂 III》的每个模组都有自己的开关
  - 《只狼》：我用一个模组玩过，使用的是存档的副本
  - 《艾尔登法环》：模组能加载，我还没有从应用里带模组玩过
  - 《黑暗之魂 III》：应该也是一样，我还没有试过
  - 《上古卷轴 5：天际》、《辐射 3》、《辐射：新维加斯》、《辐射 4》和《星露谷物语》：文件应该会放到正确的文件夹。很多模组还需要在同一页面安装加载器，例如 SKSE 或 SMAPI。这些我还没有试过
  - 其他游戏：模组可能会放错文件夹，或者需要目前还不能启动的加载器。Seamless Co-op 目前还不能用
- **自己添加的游戏：** 从设备存储里添加的《生化危机 4》应该会快很多。我在 Tab S10+ 上做测试时重现了这个问题，从约 4.5 fps 提高到约 27 fps。那次测试只把游戏的文件检查放到了设备存储上，并不是整个游戏。从那里添加的其他游戏如果之前被查找文件拖慢，也可能会变快
- **恢复正常：** 战网（Battle.net）、不通过 Steam 启动的 Steam 游戏、《星露谷物语》的 Linux 版、DirectX 9 和 .NET 等 Windows 组件，以及 GOG、Epic、育碧、Rockstar 和 Xbox 的附加组件（用它们登录我还没有试过）。Steam 在 Android 11 上又能打开了，我看到了登录页面

<details>
<summary><b>v0.5.9.1 对天玑 8000 系列的改进</b></summary>

这次更新里有很多内容是为天玑 8000 到 8500 准备的。我没有这些手机，也还没有看到 v0.5.9.1 在上面运行，所以请告诉我结果，并把日志发给我。

- **从设备存储里添加的《生化危机 4》。** 有几位玩家的日志显示它在天玑 8400 上最低只有 3 到 6 fps。在我的测试里有效的修复，在这些手机上应该也会有帮助
- 天玑 8400 和 8500 上的**《生化危机 4》**应该不再有图形错误。v0.5.9 在那里为它关闭了 Performance Plus，现在又打开了。在两台天玑 8400 手机上，玩家自己打开它后错误就消失了
- 天玑 8400 和 8500 上的**《生化危机 7》**第一次启动时应该也不再有图形错误
- **初次设置。** 新手机又能完成设置了
- 天玑 8300 上的**《往日不再》**可能不会再在几分钟后关闭
- 天玑 8400 和 8500 上的**《生化危机 3》、《生化危机 村庄》和《赛博朋克 2077》**缺少的画面可能会更少
- 天玑 8000、8100 和 8200 上的**《生化危机 2》、《生化危机 3》、《生化危机 4》和《生化危机：安魂曲》**可能不会再出现黑色世界
- **《匹诺曹的谎言》**在天玑 8000、8100、8200、8400 和 8500 上应该能完成加载
- **《歧路旅人 0》**读取存档时可能不会再关闭
- **《最终幻想 VII 重制版》**的图形错误可能会更少
- **《极限竞速：地平线4》和《瑞奇与叮当：时空跳转》**在天玑 8400 和 8500 上关闭的情况可能会更少。《极限竞速：地平线4》第一次启动会更久
- 使用较新驱动的天玑 8400 和 8500 上，**《丝之歌》和 Drunken Goddess Reflux** 应该能显示视频
- 天玑 8300 上的**《看门狗》、《神秘海域》和《漫威蜘蛛侠：重制版》**关闭或出错的情况可能会更少
- 通过 Proton 运行的**《战争雷霆》**从第二次启动起可能不再有黑色世界
- **《女神异闻录 3 Reload》**应该会稍微流畅一点
- **《生化危机 4》、《生化危机：安魂曲》和《生化危机 村庄》**在内存不到 13 GB 时占用更少，《生化危机 4》的处理器工作也更少
- 天玑 8000、8100、8200 和 8300 上，**《守望先锋》**的卡顿应该会更少，**《艾尔登法环》**应该会占用更少内存
- 天玑 8000、8100、8200 和 8300 上，内存 10 GB 或更多时，**GTA V** 应该不会再提示显存不足

</details>

<details>
<summary><b>v0.5.9.1 的更多内容</b></summary>

- **《生化危机 2》**（DirectX 12）：内存 14 GB 或更多的设备上更快，需要 DroidDeck 的 Proton
- **《生化危机 4》：** 内存不到 13 GB 时占用更少，如果阴影缓存之前是关的，也会更快
- **《生化危机：安魂曲》：** 在 Valve 的 Proton 上也能启动，内存不到 13 GB 时占用更少，还可以一键关掉它自带的帧生成
- **《生化危机 村庄》：** 试玩版里消失的墙壁回来了
- **《生化危机 3》：** 梯子那里不再闪光
- **《赛博朋克 2077》：** 夜里地面上不再有暗条
- **RPG Maker VX Ace** 游戏可以启动了，我试过一款
- **存储：** 启动游戏时会删除这款游戏的旧文件。可用空间不到 5 GB 时，一周没有玩过的游戏的临时文件应该也会清理。**存储**页面应该会有一个按钮，用来清理一个月没有玩过的游戏。你的存档会保留
- **GE-Proton 和 Proton-CachyOS** 应该只有在你点击时才会更新，不会占满存储空间
- **输入：** 符号和大写字母能正确输入到 Windows 游戏里
- **提示：** 缺少游戏文件时应用会告诉你，不通过 Steam 启动时，游戏自己的消息框也会显示
- **Infinix 和 Tecno**，Android 14 或更高版本：应用应该会请你打开让 Steam 不被关闭的手机设置
- **华为、Pixel 10 和 11** 应该会重新以 720p 启动，前提是你没有自己选过分辨率
- 从应用里打开的**模拟器**和其他程序应该不会再自己关闭
- 设备自带屏幕上的 1080p 会变成 720p，骁龙除外。电视和显示器保持不变
- **《生化危机 村庄》**的阴影缓存（Shadow Cache）如果是关的，应用也会打开一次，和《生化危机 4》《生化危机 2》一样
- **《艾尔登法环》**在天玑 9400 和 9400+ 上不再使用月蚀（Eclipse），因为它在那里会降低帧数。在内存 10 到 16 GB 的设备上，如果智能内存是关的，应用会把它打开一次，你可以在游戏页面上撤销
- **《女神异闻录 3 Reload》**可能会稍微流畅一点，我只试了试玩版
- **《巫师 3》**在 Mali-G925、G720 和 G615 上可能会稍微快一点
- **《只狼》**在天玑 9400 上应该会自动使用月蚀（Eclipse）
- **《守望先锋》、《传送门》、《半条命 2》、《求生之路 2》、《零 ～红蝶～ REMAKE》和《寂静岭 f》**的一些修复以前只用于少数芯片，现在更多 Mali GPU 应该也能用上
- **更多你自己添加的游戏**应该能用上和 Steam 版一样的修复，例如《看门狗》、《神秘海域》、《荒野大镖客：救赎 2》、《最终幻想 VII 重制版》和 Apollo Justice
- **更多内存优化。** 内存不足时，智能内存现在应该对每个游戏都有帮助
- 大的 Windows 组件下载时有停止按钮，使用移动数据时应该会等到连上 Wi-Fi
- 启动游戏前，如果内存快满了或设备很热，应用应该会告诉你
- Steam 获取 Proton 时，应用应该会告诉你正在等什么，以及什么时候点“安装”
- 如果 Steam 的帧率上限停在 60 fps 以下，游戏页面应该会显示出来，并可以让你取消
- 设置搜索能找到月蚀（Eclipse）、ZeroFG 和 Performance Plus
- 初次设置应该会更快。应用会一次下载完整的 Steam，所以 Steam 应该不需要中途自己更新和重启
- 第一次启动游戏时，应用应该会告诉你正在准备游戏
- 如果某个游戏让图形芯片一直很忙，它的页面可能会建议一次 ZeroFG。不会自动开启任何东西
- **《泰坦陨落 2》**和**《战地 4》**需要 Valve 的 Proton。如果 Steam 还没有下载它，应用应该会告诉你
- 应该也可以用手柄回答游戏自己的消息框
- 评分卡上的 fps 和悬浮窗里的 CPU % 应该会更准确
- 如果你手机的驱动无法运行《生化危机：安魂曲》，应用应该会告诉你
- 发送日志时不会包含你在 Steam 搜索里输入的文字，你输入的其他文字应该也不会包含
- 应该可以打开电池过热提示音。默认是关闭的
- 如果某个游戏不断让图形芯片停止工作，应用应该会关闭它并告诉你原因
- 如果你的某项设置和我为这款游戏选的不一样，游戏页面应该会显示出来，点一下就能改
- 如果《生化危机 2》的阴影设为最高，而你的设备内存不到 9 GB，游戏页面应该会提供调低的按钮
- 移动游戏文件夹后，它的设置和存档应该会保留
- 1 月 6 日之前，如果你没有自己选过启动影片，会播放圣诞影片来代替 Steam 自带的。应用会告诉你一次，点一下就能换回来
- 打开应用时会显示 MaliBridge 标志。节日过后，加载画面应该会保留，只是不再下雪

</details>

## v0.5.9 新内容

这些改动并不是每一项都在玩家的手机上确认过，如果有什么不对，请告诉我。

<details open>
<summary><b>从 v0.5.8 以来，玩家们又跑起来的游戏（43 款）</b></summary>

每款来自一位玩家的手机，至少玩了 5 分钟，在这之前没有任何人的日志里玩起来过。

<details open>
<summary><b>大型游戏</b> (8)</summary>

| 游戏 | GPU |
|---|---|
| Kingdom Come: Deliverance | Mali-G720 |
| Hi-Fi Rush | Mali-G925 |
| Assetto Corsa Competizione | Mali-G720 |
| Tiny Tina's Assault on Dragon Keep | Mali-G615 |
| LEGO MARVEL's Avengers | Mali-G925 |
| DiRT 3 | Mali-G720 |
| F1 2014 | Mali-G720 |
| Dead Island: Riptide Definitive Edition | Mali-G610 |

</details>

<details>
<summary><b>动作和格斗</b> (12)</summary>

| 游戏 | GPU |
|---|---|
| Demon Slayer -Kimetsu no Yaiba- The Hinokami Chronicles | Mali-G720 |
| NARUTO: Ultimate Ninja STORM | Mali-G610 |
| MARVEL Cosmic Invasion | Mali-G1-Ultra |
| Castlevania Advance Collection | Mali-G720 |
| Shovel Knight: Shovel of Hope | Mali-G925 |
| 热血少女2 | Mali-G1-Ultra |
| Indivisible | Mali-G925 |
| Azure Striker Gunvolt Trilogy Enhanced | Mali-G720 |
| Bō: Path of the Teal Lotus | Mali-G1-Ultra |
| Tribal Hunter | Mali-G925 |
| Bruisers 2D Boxing | Mali-G925 |
| 造梦西游：无双 | Mali-G610 |

</details>

<details>
<summary><b>剧情和角色扮演</b> (11)</summary>

| 游戏 | GPU |
|---|---|
| 《时空之轮》 | Mali-G610 |
| 《行尸走肉》 | Mali-G925 |
| 歧路旅人0 | Mali-G2-Ultra |
| Fable - The Lost Chapters | Mali-G615 |
| Risen | Mali-G715 |
| ENDER MAGNOLIA: Bloom in the Mist | Mali-G925 |
| 深空梦里人 | Mali-G925 |
| Crashlands 2 | Mali-G925 |
| Love Live! Nijigasaki High School Idol Club TOKIMEKI Roadmap to Future | Mali-G720 |
| The Roottrees are Dead | Mali-G925 |
| 墨魂 | Mali-G720 |

</details>

<details>
<summary><b>小型和独立游戏</b> (12)</summary>

| 游戏 | GPU |
|---|---|
| Freddy Fazbear's Pizzeria Simulator | Mali-G715 |
| Monument Valley 2 | Mali-G925 |
| Cave Story+ | Mali-G1-Ultra |
| Stormworks | Mali-G925 |
| PlateUp! | Mali-G1-Ultra |
| Mindustry | Mali-G925 |
| Space Channel 5: Part 2 | Mali-G925 |
| Beatblock | Mali-G57 |
| Dungeon Clawler | Mali-G57 |
| Sandustry | Mali-G925 |
| Whisper of the House | Mali-G710 |
| TANUKI: Pon's Summer | Mali-G925 |

</details>

<details>
<summary><b>这些也启动了，但只运行了很短的时间，或者运行得很慢</b> (43)</summary>

- **大型游戏：** 《漫威蜘蛛侠：重制版》、《荒野大镖客：救赎》、Battlefield 1、装甲核心VI 境界天火、《喋血复仇》、XCOM 2、Dead Island Definitive Edition、Teardown、The Darkness II、Project Wingman
- **动作和格斗：** Killer Instinct、ULTIMATE MARVEL VS. CAPCOM 3、GUILTY GEAR XX ACCENT CORE PLUS R、Demon Slayer -Kimetsu no Yaiba- The Hinokami Chronicles 2、Mega Man Zero/ZX Legacy Collection、The Messenger、Broforce、Rivals of Aether II、Prodeus、Tribes of Midgard、Fight'N Rage、Assault Spy、Magicraft、Madshot Demo、Gunmetal Gothic Demo、TouHou Makuka Sai ~ Fantastic Danmaku Festival Part III、BRAZILIAN DRUG DEALER 3
- **剧情和角色扮演：** Morrowind、Tactics Ogre: Reborn、Digimon Story Time Stranger、Dark Hours: Prologue、Labyrinth City: Pierre the Maze Detective、Mad Island
- **小型和独立游戏：** Among Us、Schedule I、Overcooked! All You Can Eat、Supermarket Simulator、Plants vs. Zombies: Replanted、Guitar Hero III、Super Monkey Ball Banana Mania、Idle Slayer、Unnamed Space Idle、Pigeon Agents

</details>

</details>

<details>
<summary><b>新功能</b></summary>

- **MLD3D** 是我们自己为 Mali 做的 DirectX 12，很多大型游戏都用它运行。《生化危机 村庄》现在在所有设备上都用它，叠加层里也会显示它的名字
- **DXVK MaliBridge** 是我们自己为 Mali 做的 DirectX 8 到 11：《尼尔：机械纪元》、《黑暗之魂 III》、《迷失》（Stray）、GTA V、《只狼》和《异星探险家》刚开始玩时的卡顿更少
- **着色器包**：更多设备上刚开始玩时的卡顿更少
- **月蚀（Eclipse）** 能在天玑 8400 上用了，在天玑 9400 上会为《生化危机 3》自动开启
- **Performance Plus** 会在不开它反而更好的游戏里自动关闭
- **智能内存（Smart memory）**：大型游戏有更多空间

</details>

<details>
<summary><b>无需开发者选项</b></summary>

- 现在很多游戏应该不需要它就能运行
- 应用会自己选择方式，并在某个游戏需要它时告诉你
- 可以在游戏页面为每个游戏单独设置：自动、开启或关闭（关闭需要 Android 12 并开启“不使用 proot 运行”）。它不会更改安卓自身的设置
- 如果应用问你要不要试试，点“试试”。如果某个游戏有问题，就在 配置 > 性能 > 高级兼容性 > 兼容性设置 里关掉“不使用 proot 运行”
- 启动失败时，应用能自己恢复
- 对于《黑手党 II》和另外几款游戏，应用可能会要求重启 Steam，请点“重启 Steam”

</details>

<details>
<summary><b>帧生成（ZeroFG）</b></summary>

- 流畅了很多，转动镜头或开车时也是
- 输入延迟很低，帧数低的时候也能用
- 游戏本身有 20 fps 以上时效果最好，它会占用一点你原本的帧数
- 在一些较旧的手机上也能用
- 叠加层里会同时显示你真实的帧数
- **DD-FG**：帧更均匀

ZeroFG 的作者是 hy300leosquizz 和 ZeroFG 贡献者，去 [GitHub](https://github.com/ZeroFGLabs/ZeroFG) 看看吧！

</details>

<details>
<summary><b>运行得更好的游戏</b></summary>

- 《生化危机 4》：在我的 Tab S11 Ultra 和 Tab S10+ 上，缺失的地面和闪烁的灌木都恢复正常了
- 《生化危机 4》：在我的 Tab S10+ 上，标题画面和菜单不再是黑的
- 《艾尔登法环》：修复了 Mali-G925 上神授塔的画面问题，可用内存也更多
- 《寂静岭 2》：在 Mali-G925 上，詹姆斯的外套不再有破洞，GPU 错误也更少
- 《生化危机 3》：卡顿更少，以前玩过也一样
- 《最终幻想 Resonance》、《光明记忆》和《异星探险家》：在 Mali-G720 上更快
- The Forest 和其他 Unity 游戏：开启“各向异性过滤”时不再有红色边缘
- 《生化危机 2》、《生化危机 3》和《生化危机 4》的试玩版会用和完整版相同的设置

</details>

<details>
<summary><b>更快、更省</b></summary>

- 更多内存优化
- 更好的 CPU 占用
- 更好的 Steam 优化
- 在内存 8 GB 及以下的手机上，文字和图标更清晰
- 在内存 8 GB 及以下的手机上，加载停顿更短
- 会清理旧缓存、装到一半的文件和旧的下载
- 启动器窗口更流畅

</details>

<details>
<summary><b>修复</b></summary>

- 关闭 Steam 时它会崩溃
- Steam 的画面崩溃后无法恢复
- Steam 在一些使用 Xclipse GPU 的 Exynos 手机上无法启动
- 暂停的游戏自己关闭
- 触摸屏幕时有程序结束，应用跟着关闭
- 玩到一半手机没电之后，游戏无法启动
- Proton 下载一直重试。现在也可以取消下载
- 损坏的 Proton 会自己修复
- 缺少的 Visual C++ 和 PhysX 文件会自动装好
- 你自己添加的 Steam 游戏副本，会用和 Steam 版相同的设置
- FEX 预设 Denuvo 卡死
- Steam 的帧数上限低于你选的数字
- 桌面模式的菜单里闪出旧画面

</details>

<details>
<summary><b>应用新功能</b></summary>

- **添加游戏**又回到“库”的“全部”里了
- **第一次启动**：会有简短提示说明可能需要更久
- **MaliBridge 页面**：显示我们自己的测试结果，并注明哪些游戏还没有测试过
- 会显示是谁关掉了你的游戏
- 在三星和联发科设备上，叠加层会显示 GPU 负载
- **发送日志**：更保护隐私，不带商店登录窗口的画面
- 你可以分享着色器数据，帮助其他人减少卡顿。在你同意之前它是关闭的
- 游戏需要登录 EA、需要 Steam 自己的版本，或者被 Rockstar 关掉时，会告诉你
- 驱动太旧、跑不了 DirectX 12 游戏时会告诉你，并为《生化危机 2》、《生化危机 3》和《生化危机 7》给出 DirectX 11 的办法
- 安卓的省电模式拖慢游戏时会告诉你
- 第一次设置时，如果存储太满，会在下载前告诉你
- 在内存 12 GB 及以下的设备上，GOG、Epic 和自己添加的游戏可以不开 Steam 直接启动。应用会问一次
- 在“组件”里，“自动”会放开旧的选择，更新之后你也能换回去
- 游戏页面会显示实际使用的贴图设置
- 无线调试配对失败时会说明原因
- 新的键盘权限用于键盘快捷键
- 完整支持韩文和三种中文。如果有读起来奇怪的地方，请告诉我
- 12 月 1 日到 1 月 6 日有圣诞启动页面、启动影片和加载画面。你可以关掉，也可以全年保留

</details>

<details>
<summary><b>这些我没法测试。有没有用请告诉我</b></summary>

- **更流畅：** 《赛博朋克 2077》（开启自带的 FSR 3 帧生成时）、《极品飞车：热度》、《女神异闻录 5 对决：幽灵先锋》
- **稳定性：** Drunken Goddess Reflux、《看门狗》、《幻兽帕鲁》、《往日不再》、《生化危机 7》
- **内存：** 两款《漫威蜘蛛侠》、《瑞奇与叮当：时空跳转》、《杀戮尖塔》
- **画面：** Mali-G615 上的《生化危机 2》、Mali-G720 上的《生化危机 3》、8 GB 手机上的《哈迪斯》、Mewgenics，以及使用自带 Vulkan 模式的 PEAK、Valheim 和 SCP: Secret Laboratory
- **启动：** 《底特律：化身为人》、《泰坦陨落 2》、《对马岛之魂》、Sniper Elite V2、Nazi Zombie Army 系列、Madballs
- **加载：** 较弱手机上的《军团要塞 2》、《传送门 2》和《欧洲卡车模拟 2》
- 卡死的游戏应该会关闭，而不是让手机也卡住
- 游戏里坏掉的特效应该不会一直坏着
- 《刺客信条：大革命》和另外三款育碧游戏应该能下载完了
- 游戏变慢一阵之后，帧生成应该会自动恢复
- Proton 11-11.11 应该配合得更好
- Mali-G925 上《生化危机：安魂曲》的发丝效果
- 在 Mali 上什么都不显示的 OpenGL 游戏
- 华为 Maleoon 手机上的 Steam 菜单。那里还没有游戏运行过

</details>

<details>
<summary><b>来自 DroidDeck（他们的成果，大部分我还没在 Mali 上试过）</b></summary>

- **Nexus Mods**：可以给游戏安装模组。SKSE、F4SE、NVSE 和 SMAPI 会随游戏一起启动。《只狼》和《艾尔登法环》的模组也可以随游戏一起启动，使用你存档的副本，你自己的存档保持不变，会多占用约 1 GB 存储空间（《只狼》），《艾尔登法环》加三个模组约 1.5 GB。《艾尔登法环》使用模组时请只离线游玩。也可以给《黑暗之魂 3》安装模组，但我还没有试过。请只离线使用，联网可能会导致账号被封禁。如果更新后游戏启动不了，就在那里移除加载器
- 新商店：**Battle.net**、**Humble Bundle**、**itch.io**。玩家们已经运行过《魔兽世界》、《守望先锋》和《星际争霸》
- **安卓游戏**和你的**非 Steam 游戏**都在库里
- **Epic** 游戏可以在应用里更新
- Epic、GOG、EA、育碧和 Rockstar 的很多安装修复
- **更多屏幕滤镜**：老电视和掌机的效果
- **显示器**：可以关掉手机屏幕玩
- **连发按键**和摇杆死区，每个游戏可以单独设置
- 更好的鼠标、触屏和键盘
- 通过蓝牙使用 **2015 年的 Steam 手柄**
- **《魔兽世界》**：可以在聊天里打字
- **压缩游戏**来节省空间
- **库**：随机选择游戏、评分、标志，搜索也不会再卡住
- “伴侣包”页面，为《星露谷物语》和《上古卷轴 V》等游戏准备
- **LSFG 4**，还可以选择放大在帧生成之前还是之后进行
- 锁屏后，首次下载会继续
- 帧数上限更平稳，启动器的焦点问题更少
- OpenGL 游戏长时间运行时占用的内存更少
- 针对 Helldivers 2、《杀戮尖塔 2》、《异星工厂》（Factorio）、Doom 3 以及使用 Denuvo 或 SecuROM 的游戏的改动
- 桌面模式：Firefox、Chromium、Flatpak 应用和安卓键盘更好用了
- 他们的 Mac 游戏和 NPU 放大目前还不能在 Mali 上使用

</details>

<details>
<summary><b>Recomps（移植版）</b></summary>

游戏的安卓移植版，在应用的 **Recomps** 页面里。新内容：可以看到哪些能在 Mali 上运行，还有玩家的评分。作者说这些能在 Mali 上运行：

- **射击和动作：** Call of Duty: Black Ops II、Gears of War、Gears of War 3、Metal Gear Rising (Zandatsu)、Metal Gear Solid 2 HD、Resident Evil 6、Prototype、God Hand、Ninja Gaiden Black、Mafia II
- **格斗和体育：** Dragon Ball Z: Budokai Tenkaichi 3、Dragon Ball Z: Burst Limit、Naruto Storm 2、3 和 4、J-Stars Victory Vs、Skate 3、Pro Evolution Soccer 2018
- **RPG 和其他：** Diablo 2、Darkest Dungeon、Factorio、Minecraft

它们由各自的作者制作，我没有测试过。你需要有自己的游戏正版。

</details>

<details>
<summary><b>你们问过的，其实已经有了</b></summary>

- **每个游戏单独的操作设置：** 快捷菜单 > 手柄 > 控制 > “更改应用于” > 你的游戏 > “配置”
- **不自动弹出键盘：** 配置 > 启动器 > 输入 > 关掉“聚焦文本框时自动显示键盘”
- **安卓键盘或 PC 键盘：** 配置 > 启动器 > 输入 > “默认键盘”
- **关闭触摸屏：** 配置 > 启动器 > 输入 > “触摸屏开关按钮”，会在屏幕上放一个小按钮
- **Windows 程序：** 在桌面模式里打开 .exe 或 .msi，或者在 库 > “添加游戏” 里添加 .exe

</details>

更早的版本：[v0.5.8 的新内容](https://github.com/ASEbrahim/MaliBridge/releases/tag/v0.5.8)和[所有版本](https://github.com/ASEbrahim/MaliBridge/releases)。这个版本基于 DroidDeck 0.9.0。

## 我的设备能用吗？

在 [MaliBridge.com](https://malibridge.com/) 上找你的手机，或者打开列表。

<details>
<summary><b>全部 GPU 和设备</b></summary>

设备需要使用 Arm Mali GPU（Immortalis 也属于 Mali）。Pixel 10、11 和部分使用 Xclipse GPU 的三星手机也能用。在下面找到你的 GPU。不确定自己的芯片？可以在“设置 → 关于手机”（或“关于平板”）里查看处理器，也可以用 CPU-Z 之类的应用查看 GPU。

**GPU 系列。** 来自玩家发来的日志（游戏以 15 fps 以上运行了至少一分钟），最新的是 2026 年 12 月：

| GPU | 芯片 | 跑过游戏的设备数 | 玩家的例子 |
|---|---|---|---|
| Mali-G2-Ultra | 玄戒 O3、最新的天玑 | 3 | 120 多款游戏；《杀戮尖塔 2》约 43 fps，《女神异闻录 4 黄金版》60 |
| Mali-G1-Ultra | 天玑 9500 | 25 | 190 款游戏；《丝之歌》约 80 fps，《空洞骑士》约 65，《女神异闻录 5 皇家版》约 55 |
| Mali-G925 / Immortalis | 天玑 9400、9400+、玄戒 O1 | 37 | 460 多款游戏；《丝之歌》约 70 fps，《求生之路 2》约 45 |
| Mali-G720 / Immortalis | 天玑 9300、8400、8500 | 40 | 300 多款游戏；《空洞骑士》约 57 fps，《守望先锋 2》约 40，《使命召唤：黑色行动 III》约 27 |
| Mali-G715 / Immortalis | 天玑 9200、Tensor G3 和 G4（Pixel 8、9、10a） | 16 | 80 多款游戏；Hades 约 80 fps，Portal 约 65，Portal 2 约 50 |
| Mali-G710 | 天玑 9000、Tensor G2（Pixel 7） | 6 | 13 款游戏；RimWorld 约 12-18 fps |
| Mali-G615 | 天玑 8300、8350、7300、7400 | 34 | 130 多款游戏；Portal 2 约 54 fps，《丝之歌》约 45，《生化危机 2》约 21 |
| Mali-G610 | 天玑 8000、8100、7200 | 17 | 48 款游戏；《军团要塞 2》约 49 fps，《空洞骑士》约 31 |
| Mali-G625 | 天玑 7500 级别 | 1 | Limbus Company 和《星露谷物语》约 30 fps |
| Mali-G68 | Exynos 1280 和 1380、天玑 1080 | 11 | 25 款游戏；《半条命》约 48 fps，Garry's Mod 约 25 |
| Mali-G78 | Exynos 2100、Tensor G1（Pixel 6）、麒麟 9000 | 6 | Momodora 约 52 fps，《神之亵渎 2》约 21 |
| Mali-G77 | 天玑 1200、1300、Exynos 990 | 7 | 25 款游戏；Hades 约 65 fps，FlatOut 2 约 49 |
| Mali-G76 | 麒麟 990 | 3 | 《星露谷物语》约 45 fps |
| Mali-G57 | Helio G99、天玑 6000 系列、紫光展锐 T820 | 24 | 50 多款游戏；《以撒的结合》约 59 fps，《辐射：新维加斯》约 36 |
| Mali-G52 | Helio G80 级别 | 2 | 《以撒的结合》约 54 fps，Downwell 约 57 |
| PowerVR D 系列 | Tensor G5（Pixel 10 系列） | 4 | 14 款游戏；《奥日与黑暗森林》约 58 fps |
| PowerVR C 系列 | Pixel 11 | 1 | 《正当防卫 2》约 35 fps |
| 三星 Xclipse 540 和 960 | Exynos 1580 和 2600 | 3 | 《杀戮尖塔 2》约 62 fps，《空洞骑士》约 56 |
| 华为 Maleoon 910 和 920 | 麒麟 9000S 及更新 | 还没有 | 目前还不能用。日志很有帮助 |

Mali-G71、G72 和 G51 的手机也有人试过，但我还没看到有游戏在上面跑得好。

<details>
<summary><b>逐个设备的说明</b></summary>

标签的含义：

- **可用**：Steam 能启动，游戏能运行。有玩家反馈，或者我自己测试过。
- **可用，有说明**：能运行，但有备注里写明的限制。

除两台平板和标有“我的测试”的行外，其余都来自玩家反馈，我没有亲自测试过这些设备。与下表中某设备 GPU 相同的设备，表现通常也相近；不过各厂商的驱动版本不同，所以依然欢迎反馈。

| GPU | 设备（芯片） | 驱动 | 状态 | 说明 |
|---|---|---|---|---|
| Mali-G57 | Redmi Note 12S（Helio G96） |  | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201)：Steam 一次就能用；较轻的游戏可以运行（DDNet、YOMI Hustle、Space Menace、Death Road to Canada） |
| Mali-G57 | 小米手机（联发科，G57 MC2） | r54p1 | **可用，有说明** | 《求生之路2》17-19 fps |
| Mali-G57 | 三星 Galaxy F15 | r38p1 | **可用** | Steam 可以打开，玩家已确认 |
| Mali-G68 | 三星 Galaxy A16 5G | r38p1 | **可用** | Steam 可以打开，玩家已确认 |
| Mali-G57 | 三星 Galaxy A07（Helio G99） |  | **可用** | 《Tap Ninja》约 59 fps |
| Mali-G57 | 三星 Galaxy A17 | r54p1 | **可用** | 我的测试：Steam 菜单约 20 fps；桌面模式可以运行 |
| Mali-G57 | 联想 Idea Tab |  | **可用** | 《Brotato》50-60 fps |
| Mali-G68 | 三星 Galaxy A54 | r38p1 | **可用，有说明** | Steam 可以打开；菜单较慢 |
| Mali-G68 | 三星 Galaxy A34 5G（天玑 1080） |  | **可用** | 《星球大战：共和国突击队》可玩，约 30 fps |
| Mali-G68 | 三星 Galaxy A35 | r38p1 | **可用** | 我的测试：Steam 能进入登录画面；桌面模式可以运行 |
| Mali-G76 | 三星 Galaxy S10+ 手机（Exynos 9820） | r38p1 beta | **可用，有说明** | Steam 可以打开，游戏能运行但比较慢 |
| Mali-G77 | Retroid Pocket 4 Pro（天玑 1100） | r32p1 | **可用，有说明** | Steam 和 Big Picture 可以运行；部分画面会闪烁 |
| Mali-G77 | 华为 Nova 7（麒麟 985） |  | **可用，有说明** | 《杀戮尖塔》1 和 2 可以运行；有一款游戏提示 “Direct3D isn't supported” |
| Mali-G78 | 三星 Galaxy S21 | r38p0 | **可用** | 《Muse Dash》约 53 fps |
| Mali-G610 | 小米 12T（天玑 8100-Ultra） | r32p1 | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/34#issuecomment-6570084449)：Steam 可以运行，《半条命》能玩 |
| Mali-G615 | POCO X6 Pro（天玑 8300-Ultra） |  | **可用，有说明** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838)：较轻的游戏可以运行（《侠盗猎魔：圣安地列斯》、《火爆狂飙：天堂》约 30 fps）；较重的游戏 12-14 fps |
| Mali-G615 | 天玑 8350 手机 |  | **可用** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6322050101)：《Rivals of Aether》约 55 fps |
| Mali-G615 | 小米手机（G615 MC2） | r44p1 | **可用** | 《最终幻想 Resonance》约 46 fps |
| Mali-G615 | Infinix 手机（G615 MC6，11.5 GB 内存） | r44p1 | **可用，有说明** | 《铁拳7》9-30 fps；手机的可用内存不足 |
| Mali-G710 | 一加 Ace 2V（天玑 9000） | r32p1 | **可用，有说明** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6335790759)：《RimWorld》玩了 1-2 小时后崩溃（10 月）；《半条命2》能启动。需要手动选择 DXVK 1.10.3 |
| Immortalis-G715 | 小米 13T Pro（天玑 9200+） | r38p1 | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669)：《死亡细胞》39-47 fps，《BALL x PIT》约 35 fps，《哈迪斯》约 17 fps；Steam 菜单 20-25 fps |
| Immortalis-G715 | vivo X90s（天玑 9200+） | r38p1 | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/51#issuecomment-6571868319)：从 v0.5.5 开始 Steam 不再黑屏；可以玩，但有点卡 |
| Immortalis-G715 | Pixel 8 / 8 Pro（Tensor G3） | r54 | **可用** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6306332804)：《茶杯头》60-100 fps，《哈迪斯》30-60 fps，《冤罪杀机》15-25 fps |
| Immortalis-G715 | Pixel 9（Tensor G4） | r54p3 | **可用，有说明** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/pull/517#issuecomment-6220985381)：Steam 可以启动；游戏尚未确认 |
| Immortalis-G720 | 三星 Galaxy Tab S10+（天玑 9300+） | r44p1 | **可用** | 深入测试 |
| Immortalis-G720 | vivo X100 Pro（天玑 9300） |  | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19193192)：《茶杯头》约 100 fps；Steam 菜单约 15 fps，打开时会白屏闪一下；《极限竞速：地平线4》进入游戏时关闭 |
| Immortalis-G720 | realme Neo7（天玑 9300+） | r44p1 | **可用** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/5)：《星露谷物语》约 59 fps，《Balatro》55-72 fps |
| Immortalis-G720 | 小米 14T Pro（天玑 9300+） | r44p1 | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19146763)：Steam、手柄和下载都正常；《心灵杀手》低画质 20-50 fps；偶尔有需要重启游戏的画面异常 |
| Mali-G720 | POCO X8 Pro（天玑 8500） | r49p1 | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/9#issuecomment-6328655497)：《印第安纳·琼斯与帝王之墓》约 30 fps；《Hob》会卡顿；从 v0.5.6 起《星球大战：旧共和国武士》（KOTOR）的文字和角色显示正常 |
| Mali-G720 | POCO X7 Pro（天玑 8400-Ultra） | | **可用** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/23)：较轻的游戏可以运行（Stardew Valley、Rain World、Tukoni: Forest Keepers 等）；[《暗黑血统：创世纪》低画质 23-27 fps](https://github.com/ASEbrahim/MaliBridge/issues/62) |
| Immortalis-G925 | 三星 Galaxy Tab S11 Ultra（天玑 9400+） | r49p1 | **可用** | 深入测试 |
| Immortalis-G925 | vivo X200（天玑 9400） |  | **可用** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6314012693)：《欧洲卡车模拟2》约 20 fps，《模拟山羊》约 35 fps |
| Mali-G925 | 小米平板 7S Pro（玄戒 O1） | r49p1 | **可用** | Steam 可以运行 |
| Immortalis-G925 | iQOO Z10 Turbo Plus |  | **可用，有说明** | 《上古卷轴5》约 61 fps；菜单里屏幕手柄没有反应 |
| Mali-G1-Ultra | 小米 17T Pro（天玑 9500） | r54p1 | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991)：20 多款游戏可以运行（《空洞骑士》《哈迪斯》《死亡细胞》《蔚蓝》）；部分游戏有绿色方块贴图问题 |
| Mali-G1-Ultra | OPPO Find X9 Pro（天玑 9500） | r54p1 | **可用，有说明** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336)：《Balatro》《杀戮尖塔》；部分游戏有绿色方块贴图问题 |
| Mali-G1-Ultra | Redmi K90 Max（天玑 9500） | r54p1 | **可用，有说明** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6330586020)：《小小梦魇》和《小小梦魇2》约 10 fps（玩家后来更正）；Reshaping Creatures 5-9 fps |
| Mali-G1-Ultra | vivo X300（天玑 9500） | r54p1 | **可用，有说明** | 《疯狂的麦克斯》稳定 60 fps，《空洞骑士》约 60 fps；Steam 菜单较慢 |
| Mali-G1-Ultra | 三星 Galaxy Tab S12+ | r54p1 | **可用，有说明** | 《蝙蝠侠：阿卡姆疯人院》可以运行；有一段过场动画里灯光会穿墙显示 |
| Mali-G2-Ultra-NX | 小米 18 Fold（玄戒 O3） | r56p0 | **可用** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/7)：自检 13/13，Steam 可用，《Brotato》约 77 fps |
| Mali-G2-Ultra-NX | 小米平板 9 Pro Max（玄戒 O3） |  | **可用** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19136786)：《人类一败涂地》可玩，《传送门2》1080p 40-50 fps；《泰坦陨落2》暂时无法启动 |
| Xclipse 530 | 三星 Galaxy A55 |  | **可用，有说明** | [玩家反馈](https://github.com/ASEbrahim/MaliBridge/issues/27)：Steam 可以启动；游戏还没有确认 |
| PowerVR DXT-48-1536 | Google Pixel 10 Pro XL（Tensor G5） |  | **可用，有说明** | 我的测试：Steam 可以运行；《生化危机 3》在我的 v0.5.6 测试里画面正常，但现在可能黑屏 |

</details>

设备不在表里，或者有什么不能用？在应用里点 **将日志发送给 MaliBridge**，把代码贴到 [Discord](https://discord.gg/9xC67qTjDq)。

所有设备和玩家的结果见 [MaliBridge.com](https://malibridge.com/)。那里还没有的设备，反馈最有帮助。

**非 Mali 芯片：** 骁龙使用 Adreno GPU，请直接使用官方 DroidDeck。三星较新的 Exynos 芯片使用 Xclipse GPU，其中一些手机可以用（表里有 Galaxy A55）。升级到 Android 17（One UI 9）的三星手机上，Steam 以前会一直停在加载画面；从 v0.5.5.3 起，我测试时 Steam 在 Galaxy S26 FE（Android 17）和 Galaxy A56 上都能进入登录界面。

不在表里的设备，运行得怎么样取决于 GPU 及其驱动。欢迎发送日志（见[获取帮助](#获取帮助)）。

</details>

## 能运行的游戏

来自我两台平板的评级和帧数。

**提示：** FSR 和帧生成比低画质更有用。

<details>
<summary><b>全部游戏和评级</b></summary>

这些是我在两台平板上玩过的游戏：Galaxy Tab S10+（Mali-G720）和 Galaxy Tab S11 Ultra（Mali-G925），使用[安装指南](INSTALL.zh-CN.md#要检查的设置)里的设置。同一款游戏在 S11 Ultra 上大约快 1.4-2 倍。在其他设备上，表现大致取决于 GPU 的强弱。

**评级**，从差到好：勉强运行、勉强可玩、可玩、很流畅、极佳。我亲自玩过的游戏按实际体验评级，其他的按帧率评级：约 18 fps 起勉强可玩，25 起可玩，33 起很流畅，55 起极佳。

### 大型游戏

| 游戏 | Mali-G720（Tab S10+） | Mali-G925（Tab S11 Ultra） |
|---|---|---|
| Red Dead Redemption 2（《荒野大镖客：救赎 2》） | 未测试 | **可玩**，低画质约 27-30 fps |
| Silent Hill f（《寂静岭 f》） | 未测试 | **尚未评级**，能启动，还很慢 |
| Resident Evil 4 (2023) | **尚未评级**，约 15-22 fps | **勉强可玩**，23-33 fps，城堡和射击场 |
| Resident Evil Requiem | **可玩**，需要 12 GB 或以上：室内约 30 fps，街上约 19 | **可玩**，需要 12 GB 或以上：室内 28-38 fps，街上 20-24 |
| Fatal Frame II（《零 ～红蝶～ REMAKE》） | 没有完整测试 | **尚未评级**，低画质能运行，发热后会慢很多 |
| Mafia II (Classic) | **极佳**，高画质约 60 fps；试玩版里在城里开车 38-52 | 未测试 |
| GTA V Legacy (DX11) | **尚未评级** | **很流畅**，33-42 fps，警察追逐 |
| GTA V Enhanced (DX12) | **可玩**，用我的设置，故事模式约 31-32 fps；很吃内存 | **很流畅**，但只适合内存大的设备；比传承版差不了多少；在一台手机上，启动时关闭了两次 |
| Cyberpunk 2077 | **尚未评级** | **勉强可玩**，19-26 fps，战斗和开车；开 ZeroFG 后 48-56 |
| Clair Obscur: Expedition 33 | **尚未评级** | **勉强可玩**，20-26 fps，战斗 |
| Silent Hill 2 (2024) | **尚未评级** | **勉强运行**，15-28 fps，看地点 |
| Resident Evil 2 | **很流畅**，游戏中中位数 50 fps，最慢的 10% 约 29 | **极佳**，50-60 fps，警察局 |
| Resident Evil 3 | **很流畅**，开 Eclipse 约 36 fps，在这台平板上会自动打开（不开约 18，v0.5.8） | **极佳**，44-59 fps，市中心也一样；开 ZeroFG 后 72-103 |
| Resident Evil Village | **可玩**，城堡花园里约 20-23 fps；从 v0.5.7 起不再闪烁 | **很流畅**，40-60 fps，室内，雪地里 21-36 |
| Resident Evil 7 | 未测试 | **极佳**，玩了 9 分钟，中位数 57 fps（最慢的 10% 约 47） |
| NieR:Automata | **很流畅**，Eclipse Max 下约 35 fps（不开约 19，v0.5.8）；平板会变热 | **极佳**，36-48 fps，城市废墟，战斗 |
| Elden Ring（DX12，离线） | **勉强运行**，15-20 fps | **勉强可玩**，18-27 fps，神授塔内约 35；开 ZeroFG 后 37-44 |
| Sekiro: Shadows Die Twice | **勉强可玩**，开 Eclipse 约 28 fps，在这台平板上会自动打开（不开约 20，v0.5.8） | **很流畅**，30-38 fps，Boss 战 |
| Dark Souls III | **勉强运行**，站立不动 20-21 fps，移动时更低，并有短暂卡顿（正在处理） | **可玩**，从 v0.5.8 起约 27-31 fps；移动时短暂卡顿（已知问题） |
| The Witcher 3 (DX12) | **勉强运行**，加载时 GPU 长时间卡住 | **可玩**，约 28-30 fps（用我的设置在白果园约 29）；从 v0.5.6 起不会再在进入菜单前的过场动画里卡死，从 v0.5.8 起不再有灰色的水和 40 秒的卡死 |
| Lies of P | 未测试 | **很流畅**，约 28 到 34 fps（720p）；DirectX 12 下加载时的黑屏从 v0.5.7 起应该不会再出现；从 v0.5.8 起少用约 1.2 GB 内存 |
| Overwatch 2 | **很流畅**，约 40-60 fps，有时更高（FSR 1.1，锐度 100%）（见已知问题） | 未测试 |
| Forza Horizon 4 | **尚未评级**：能启动，驾驶时的帧率还没有测过 | **尚未评级**：能启动，驾驶时的帧率还没有测过；仍可能闪退 |
| Call of Duty: Black Ops III | **很流畅**，玩家日志里约 27 fps；从 v0.5.8 起能直接启动 | 未测试 |
| Devil May Cry 5 | 未测试 | **很流畅**，玩了 7 分钟，中位数 45 fps；v0.5.6 修好了闪烁的建筑 |
| Monster Hunter Rise | 未测试 | **可玩**，玩家日志里约 30 fps |
| No Man's Sky | **很流畅**，星球上 25-35 fps，太空 40-60；从 v0.5.8 起能进游戏 | **尚未评级** |
| Dyson Sphere Program | **可玩**，18-37 fps，看工厂有多大；从 v0.5.8 起能运行 | 未测试 |
| The Elder Scrolls V: Skyrim Special Edition | **极佳**，Medium 下约 60 fps（上限）；第三人称流畅，首次加载时有些卡顿 | **可玩**，游戏中中位数稳定在 30 fps |
| Ghostrunner | **尚未评级**（仅菜单）：标题画面约 13 fps；开始几分钟内不再丢失 GPU（v0.5.7） | **很流畅**，31-40 fps |
| Stray | **勉强可玩**，游戏中约 20-23 fps（受 CPU 限制） | **很流畅**，35-60 fps，看地点；颜色较平淡（见已知问题） |
| Deep Rock Galactic | **勉强可玩**，较慢 | **很流畅**，720p 下任务中约 60 到 95 fps（DirectX 12），Space Rig 里低一些 |
| Resident Evil 5 | **极佳**，720p 高画质下第 1-1 章 55-61 fps（中位数 58.4），村子人群里接近 60 | **极佳**，第 1-1 章 51-72 fps |
| Tekken 7 | 未测试 | **很流畅**，游戏中中位数 34 fps，最慢的 10% 约 29（我自己的评级） |
| Sleeping Dogs: Definitive Edition | 未测试 | **很流畅**，玩家日志里约 43 fps |
| Just Cause 2 | **很流畅**，一位玩家的日志里约 55 fps，但部分海面是黑的 | 未测试 |

<details>
<summary><b>我测试过的更多游戏</b>（43 款）</summary>

| 游戏 | Mali-G720（Tab S10+） | Mali-G925（Tab S11 Ultra） |
|---|---|---|
| Cuphead | **极佳** | **极佳**，Inkwell Isle Two 地图上约 120 fps |
| GRIS | **极佳**，继续游戏后约 105 fps | **极佳**，约 119 fps |
| Phoenix Wright: Ace Attorney Trilogy | **极佳**，第一章中 110-160 fps（按 120 Hz 屏幕刷新率显示） | **极佳**，约 118 fps（120 Hz 屏幕刷新率） |
| Doki Doki Literature Club | **极佳**，标题画面 91-92 fps | **极佳**，剧情中 112-114 fps |
| Balatro | **极佳**，游戏中中位数 91 fps | **极佳**，一局游戏中约 112 fps |
| ULTRAKILL | **极佳**，55-57 fps | **极佳**，0-1 开头 111-116 fps |
| Hades | **极佳** | **极佳**，House of Hades 里 110-128 fps |
| Hollow Knight | **极佳**，游戏中约 50-70 fps | **极佳**，110+ fps（玩家反馈） |
| Dead Cells | **极佳** | **极佳**，Prisoners' Quarters 里 110-120 fps |
| A Dance of Fire and Ice | **尚未评级**（仅菜单）：标题场景 45-52 fps | **极佳**，约 106-113 fps；用蓝牙 PS5 手柄没有感觉到输入延迟 |
| Garry's Mod | **很流畅**，gm_construct 地图 49-54 fps（菜单 59） | **极佳**，简单地图中位数 104 fps；Golden City Sandbox 地图中位数 82 fps，最低 34 |
| Half-Life 2 | **极佳**，开场章节 59-74 fps | **极佳**，开场章节 94-103 fps；Water Hazard 约 110 fps |
| Portal | **极佳**，游戏中中位数 65 fps | **极佳**，游戏中中位数 106 fps（透过传送门看时约 65）；第一个传送门打开时短暂停顿一次 |
| Hollow Knight: Silksong | **极佳**，游戏中稳定 62-66 fps | **极佳**，72-96 fps |
| Celeste | **极佳**，57-59 fps | **极佳**，游戏中 60 fps（上限） |
| Don't Starve Together | **极佳**，新世界里 60 fps（上限） | **极佳**，60 fps |
| ENDER LILIES | **很流畅**，42-44 fps | **极佳**，第一个区域 59-61 fps（上限）；颜色较平淡，和 Stray 一样 |
| Helltaker | **极佳**，游戏中 60 fps（上限） | **极佳**，约 59 fps，运行完美 |
| Stick Fight: The Game | **可玩**，本地大厅稳定 30 fps | **极佳**，59-60 fps（上限） |
| Risk of Rain Returns | **极佳**，游戏中包括 Boss 战 59-60 fps | **极佳**，标题画面和游戏中 59-60 fps |
| Stardew Valley | **极佳**，在农场里游玩时 60 fps（上限） | **极佳**，57-62 fps |
| Inscryption | **极佳**，68-83 fps | **极佳**，第一张牌桌 55-57 fps，偶尔掉到 20 左右 |
| Dark Souls Remastered | **尚未评级**（仅菜单）：标题和主菜单 60 fps（上限） | **很流畅**，玩了 10 分钟，中位数 53.7 fps，最低 43.9，平板不热时 60 fps（上限）；过场动画正常 |
| Dark Souls II: Scholar of the First Sin | 未测试 | **尚未评级**（仅菜单）：标题画面约 60 fps；应用会自动为它选好 Proton Experimental |
| SOMA | 未测试 | **很流畅**，游戏中中位数 49 fps |
| Mirror's Edge | 未测试 | **极佳**，游戏中中位数 60 fps，最慢的 10% 约 35 |
| Call of Duty: World at War | 未测试 | **很流畅**，游戏中中位数稳定在 51 fps |
| Amnesia: The Bunker | 未测试 | **很流畅**，玩了 24 分钟，中位数稳定在 51 fps |
| Portal 2 | **很流畅**，游戏中约 45-50 fps，偶尔掉到 30 左右 | **尚未评级**（仅菜单）：菜单 115 fps |
| Muck | **很流畅**，在岛上行走时 49-57 fps | **很流畅**，岛上 45-48 fps |
| Neon White | 未测试 | **很流畅**，游戏中中位数稳定在 42 fps |
| R.E.P.O. | **尚未评级**（仅菜单）：预热 50 秒后主菜单约 42 fps | **很流畅**，单人模式约 40 fps |
| Outlast | **很流畅**，在疯人院门口行走时 29-44 fps（中位数 38） | **可玩**，游戏中中位数 31 fps |
| Resident Evil (HD Remaster) | 未测试 | **可玩**，游戏中稳定 30 fps |
| Outer Wilds | **勉强运行**，旧版本上游戏中约 10 fps（标题 73） | **可玩**，起始星球 35-45 fps，太空中约 75-80，Brittle Hollow 二十多 fps，看向黑洞时约 17（GPU 一半空闲）；受 CPU 限制 |
| Risk of Rain 2 | **勉强可玩**，半分辨率下，人多、特效多的 Boss 战 18-30 fps（1280x720 下 15-23 fps） | **很流畅**，1280x720 下 30-43 fps；拥挤的 Boss 战 20-28 fps（录屏时测量） |
| The Forest | **勉强可玩**，中画质下走出飞机时 21-25 fps；Steam 离线模式下有一次启动崩溃，在线启动正常 | **很流畅**，四分之一、一半和全分辨率下都是 30-45 fps；受 CPU 限制，所以分辨率没有影响。第一次启动时崩溃过一次，之后没有再出现 |
| Subnautica | **勉强可玩**，细节设为 High 时 20-24 fps | **很流畅**，游戏中 28-40 fps（温控降频时），菜单 81 fps |
| Poppy Playtime (Chapter 1) | **尚未评级**（仅菜单）：第一章主菜单 62-64 fps | **可玩**，工厂大厅 28-32 fps；颜色较平淡，和 Stray 一样 |
| Lethal Company | **很流畅**，43-45 fps | **勉强可玩**，飞船上约 25 fps，有掉帧（比 S10+ 低，正在复查） |
| Deadlock | 未测试 | **勉强可玩**，游戏中中位数 23 fps |
| Bright Memory: Infinite | **可玩**，DirectX 11 下约 25-29 fps；DirectX 12 模式在关卡加载时关闭 | **可玩**，游戏中中位数 32 fps；DirectX 12 也能运行，第一场战斗 30-40 fps（开 FSR 也能用） |
| ASTRONEER | **很流畅**，在一台 11 GB 平板上开 Eclipse 约 38 fps（不开约 30，v0.5.8） | **勉强可玩**，画面正常（没有白屏）；全低画质约 20 fps，Ultra 约 17；受 CPU 限制；颜色较平淡 |

</details>

游戏的成绩和设置会在 [Discord](https://discord.gg/9xC67qTjDq) 和 [MaliBridge.com](https://malibridge.com/) 上分享。

<details>
<summary>这些数字是怎么测的</summary>

写着“游戏中中位数”的行，来自我自己在 2026 年 11 月用 v0.5.5 到 v0.5.7 的版本的游玩记录：整段游玩的中位数，不算菜单和加载，和 [MaliBridge Library](https://malibridge.com/) 上的算法一样。G925 上的 Resident Evil 5、G925 上的 Stray 和 The Witcher 3 来自我自己用 v0.5.6 的版本的游玩。其他行是 2026 年 10 月用 v0.4 到 v0.5.5 测的较早数据（游戏自己的帧数统计或屏幕的帧时间），我还没有重新测。《生化危机 村庄》、Deep Rock Galactic、Overwatch 2、G720 上的 Ghostrunner 和 Stray，以及 Bright Memory 在 G720 和 DirectX 12 下的数字，来自我 2026 年 11 月下旬用 v0.5.7 的版本自己的游玩和测试。G720 上的 Elden Ring 和 G925 上的 Ghostrunner 来自 v0.5.8 的版本，Lies of P、Cyberpunk 2077、G925 上的 Elden Ring 和 Resident Evil 3 来自 v0.5.9 的版本，都是 2026 年 12 月测的。写着 v0.5.8 的内容来自我 2026 年 12 月用 v0.5.8 的版本的测试，720p、不开超分辨率，除非这一行另外说明，用的都是新安装时的默认设置。“我的 v0.5.8 视频里”的数字是视频里平板自己的帧数计数器读到的，设置以视频里显示的为准。

</details>

**玩家反馈。** 其他玩家在自己设备上跑起来的游戏。fps 是他们自己读到的数字。按 GPU 分组，性能强的在前：点开一组即可看到其中的游戏。玩家还发来了《巫师》、《巫师 3》和《守墓人》（Graveyard Keeper）的日志。

<details>
<summary><b>Mali-G1-Ultra（天玑 9500）：小米 17T Pro、Redmi K90 Max 等</b>（33 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Hades | 小米 17T Pro（天玑 9500） | [DirectX 模式 100-120 fps，Vulkan 模式 45-55；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Cuphead | 小米 17T Pro（天玑 9500） | [80+ fps；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Dead Cells | 小米 17T Pro（天玑 9500） | [80+ fps，画面没有问题](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Hades II | 小米 17T Pro（天玑 9500） | [80-110 fps；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| 20 Minutes Till Dawn | 小米 17T Pro（天玑 9500） | [60+ fps，敌人多时掉帧](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Celeste | 小米 17T Pro（天玑 9500） | [稳定 60 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Hollow Knight | 小米 17T Pro（天玑 9500） | [60-80 fps；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Hollow Knight: Silksong | 小米 17T Pro（天玑 9500） | [游戏中 60-75 fps，菜单 100；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| 《女神异闻录4 黄金版》 | 天玑 9500 手机（G1-Ultra） | 约 50 fps |
| 《孤岛惊魂 3》 | OPPO 手机（天玑 9500） | 约 39 fps |
| Naruto Storm Connections | Mali-G1-Ultra 平板 | 关掉 30 fps 上限后约 40 fps |
| Little Nightmares | Redmi K90 Max（天玑 9500） | [约 10 fps（玩家起初说 60，后来更正）](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6330586020) |
| Little Nightmares II | Redmi K90 Max（天玑 9500） | [约 10 fps（玩家起初说 60，后来更正）](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6330586020) |
| Mad Max | vivo X300（天玑 9500） | 稳定 60 fps |
| Slay the Spire | 天玑 9500 手机（G1-Ultra） | [60-70 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Balatro | 天玑 9500 手机（G1-Ultra） | [约 55 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Megabonk | 小米 17T Pro（天玑 9500） | [开始 50-60 fps，敌人变多后下降](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Portal | 小米 17T Pro（天玑 9500） | [50-115 fps，有波动](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Chants of Sennaar | 小米 17T Pro（天玑 9500） | [40+ fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Constance | 小米 17T Pro（天玑 9500） | [稳定 40 fps；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| ENDER LILIES | 小米 17T Pro（天玑 9500） | [40-60 fps，攻击时偶有波动](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Have a Nice Death | 小米 17T Pro（天玑 9500） | [30-50 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Lobotomy Corporation | 天玑 9500 手机（G1-Ultra） | [约 30 fps；部分背景有绿色像素](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Firewatch | 小米 17T Pro（天玑 9500） | [20-30 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Metro 2033 Redux | 小米 17T Pro（天玑 9500） | 20-30 fps；加载需要几分钟 |
| Ori and the Will of the Wisps | 小米 17T Pro（天玑 9500） | [最低预设 20-30 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Death's Door | 小米 17T Pro（天玑 9500） | [15-20 fps；有绿色方块贴图问题（正在处理）](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Library of Ruina | 天玑 9500 手机（G1-Ultra） | [15-35 fps；部分背景有绿色像素](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Cult of the Lamb | 小米 17T Pro（天玑 9500） | [能启动，最低预设 800x600 约 10 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Cairn | 小米 17T Pro（天玑 9500） | [最低画质 8-12 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Sable | 小米 17T Pro（天玑 9500） | [游戏中 8-24 fps，菜单 60](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Reshaping Creatures | Redmi K90 Max（天玑 9500） | [能启动；5-9 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6307692808) |
| Batman: Arkham Asylum GOTY | Galaxy Tab S12+（G1-Ultra） | 可以运行；小丑坐在椅子上的过场动画里灯光会穿墙显示（正在处理） |

在小米 17T Pro 上还不能运行：Blasphemous 和 Dishonored 停在加载画面，SOMA 在第一次加载结束时关闭。

</details>

<details>
<summary><b>Mali-G2-Ultra（玄戒 O3）：小米 18 Fold、小米平板 9 Pro Max</b>（5 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Brotato | 小米 18 Fold（玄戒 O3） | [约 77 fps](https://github.com/ASEbrahim/MaliBridge/issues/7) |
| Portal 2 | 小米平板 9 Pro Max（玄戒 O3） | [1080p 40-50 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19137389) |
| 《坎巴拉太空计划》 | 小米手机（玄戒 O3） | 约 42 fps |
| Human Fall Flat | 小米平板 9 Pro Max（玄戒 O3） | [可以运行](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19136786) |
| Titanfall 2 | 小米 M367FC（玄戒 O3） | [**勉强运行**：57-83 fps，但在较旧的版本上 3-5 分钟后关闭了。还没有在 v0.5.6 上确认](https://github.com/ASEbrahim/MaliBridge/issues/18) |

</details>

<details>
<summary><b>Immortalis-G925（天玑 9400、9400+、玄戒 O1）：vivo X200、iQOO Z10 Turbo Plus、Poco X8 Pro Max 等</b>（14 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Skyrim | iQOO Z10 Turbo Plus（G925） | 约 61 fps |
| 《辐射：新维加斯》 | Mali-G925 平板 | 约 58 fps |
| 《消逝的光芒》 | 小米玄戒 O1 手机（G925） | 约 48 fps |
| 《镜之边缘》 | 小米手机（G925） | 约 38 fps |
| Goat Simulator | vivo X200（G925） | 约 35 fps |
| 《魔兽世界》 | Mali-G925 平板 | 34-70 fps |
| 《刺客信条 IV 黑旗》 | Poco X8 Pro Max（G925） | 约 33 fps |
| 《最终幻想 X》 | Mali-G925 平板 | 约 29 fps |
| 《女神异闻录5 皇家版》 | Mali-G925 平板 | 约 28 fps |
| 《尼尔：机械纪元》 | Poco X8 Pro Max（G925） | 约 28 fps |
| Euro Truck Simulator 2 | vivo X200（G925） | [游戏中约 20 fps（中画质，1600x720），菜单流畅](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6314012693) |
| 《古墓丽影》（2013） | TECNO 手机（G925） | 约 20 fps |
| CarX Drift Racing Online | vivo X200（G925） | [最低画质游戏中 9-20 fps，有卡顿](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6314012693) |
| 《热血无赖》 | Mali-G925 平板 | 可以运行 |

</details>

<details>
<summary><b>Immortalis-G720（天玑 9300）：realme Neo7、vivo X100 Pro、小米 14T Pro</b>（6 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Cuphead | vivo X100 Pro（G720） | [游戏中约 100 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19193192) |
| Stardew Valley | realme Neo7（G720） | [约 59 fps](https://github.com/ASEbrahim/MaliBridge/issues/5) |
| Balatro | realme Neo7（G720） | [55-72 fps；之前缺失的文字已修复](https://github.com/ASEbrahim/MaliBridge/issues/5) |
| 《杀戮尖塔 2》 | Mali-G720 平板 | 约 55 fps |
| 《四海兄弟 II 最终版》 | Mali-G720 平板 | 约 29 fps |
| Alan Wake | 小米 14T Pro（G720） | [低画质 20-50 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19146763) |

</details>

<details>
<summary><b>Mali-G720 MC7/MC8（天玑 8400/8500）：POCO X7 Pro、POCO X8 Pro</b>（10 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Indiana Jones and the Emperor's Tomb | POCO X8 Pro（G720 MC8） | [使用 Stability FEX 预设时游戏中约 30 fps；Performance 预设会因 “invalid camera matrix” 错误停止](https://github.com/ASEbrahim/MaliBridge/issues/9#issuecomment-6328655497) |
| Darksiders Genesis | POCO X7 Pro（G720 MC7） | [1600x720 低画质 23-27 fps，打过一场特效很多的 Boss 战](https://github.com/ASEbrahim/MaliBridge/issues/62) |
| 《蝙蝠侠：阿卡姆起源》 | 天玑 8400 手机（G720） | 约 29-37 fps |
| Good Company | POCO X7 Pro (G720 MC7) | [可以运行；需要用 PC 键盘操作](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Hob | POCO X8 Pro（G720 MC8） | [可玩，有些卡顿，正在处理](https://github.com/ASEbrahim/MaliBridge/issues/14) |
| Japanese Rural Life Adventure | POCO X7 Pro (G720 MC7) | [可以玩](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Rain World | POCO X7 Pro (G720 MC7) | [可以玩](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Stardew Valley | POCO X7 Pro (G720 MC7) | [可以玩](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Tukoni: Forest Keepers | POCO X7 Pro (G720 MC7) | [可以玩](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| 《辐射：新维加斯》 | POCO X7 Pro（G720） | 可以运行 |

</details>

<details>
<summary><b>Immortalis-G715（天玑 9200+）：小米 13T Pro</b>（3 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Dead Cells | 小米 13T Pro（G715） | [39-47 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669) |
| BALL x PIT | 小米 13T Pro（G715） | [约 35 fps，可玩](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669) |
| Hades | 小米 13T Pro（G715） | [约 17 fps，有卡顿](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669) |

</details>

<details>
<summary><b>Mali-G715（Tensor G3）：Pixel 8、Pixel 8 Pro</b>（5 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Cuphead | Pixel 8（G715） | [60-100 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6306332804) |
| Hades | Pixel 8（G715） | [30-60 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6306332804) |
| The Elder Scrolls V: Skyrim | Pixel 8 Pro（G715） | [低画质 17-20 fps，战斗时掉帧](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19098757) |
| Balatro | Pixel 8 Pro（G715） | [35-50 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19076725) |
| Dishonored | Pixel 8 Pro（G715） | [菜单 30 fps，序章 15-25，移动时掉帧](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19088953) |

</details>

<details>
<summary><b>Mali-G710（天玑 9000）：一加 Ace 2V</b>（2 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Half-Life 2 | 一加，天玑 9000（G710） | [手动选择 DXVK 1.10.3 后可以启动](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6307774367) |
| RimWorld | 一加 Ace 2V（G710） | [用 DXVK 1.10.3 玩了 1-2 小时后崩溃（10 月）](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6335790759) |

</details>

<details>
<summary><b>Mali-G78（Exynos 2100）：Galaxy S21</b>（1 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Muse Dash | Galaxy S21（G78） | 约 53 fps |

</details>

<details>
<summary><b>Mali-G77（麒麟 985）：华为 Nova 7</b>（1 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Slay the Spire | 华为 Nova 7（G77） | 可以运行 |

</details>

<details>
<summary><b>Mali-G610（天玑 8100）：小米 12T</b>（1 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Half-Life | 小米 12T（G610） | [能玩](https://github.com/ASEbrahim/MaliBridge/issues/34#issuecomment-6570084449) |

</details>

<details>
<summary><b>Mali-G615（天玑 8300/8350）：POCO X6 Pro 等</b>（7 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Rivals of Aether | 天玑 8350 手机（G615） | [约 55 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6322050101) |
| Final Fantasy Resonance | 小米手机（G615 MC2） | 约 46 fps |
| GTA San Andreas | POCO X6 Pro（G615） | [约 30 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |
| Prince of Persia: Warrior Within | POCO X6 Pro（G615） | [约 30 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |
| Burnout Paradise | POCO X6 Pro（G615） | [20-30 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |
| Tekken 7 | Infinix 手机（G615 MC6） | 9-30 fps；手机可用内存很少 |
| Palia | POCO X6 Pro（G615） | [4-10 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |

</details>

<details>
<summary><b>Mali-G68（天玑 1080）：Galaxy A34 5G</b>（1 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Star Wars Republic Commando | Galaxy A34 5G（G68） | 可玩，约 30 fps |

</details>

<details>
<summary><b>Mali-G57（Helio G96/G99）：Redmi Note 12S、Galaxy A07 和一款小米手机</b>（8 款游戏）</summary>

| 游戏 | 设备（GPU） | 结果 |
|---|---|---|
| Tap Ninja | Galaxy A07（G57） | 约 59 fps |
| Space Menace | Redmi Note 12S（G57） | [60 fps，偶有小卡顿](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19166394) |
| Death Road to Canada | Redmi Note 12S（G57） | [30-60 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201) |
| Zombie Blocks 2 | Redmi Note 12S（G57） | [低画质约 30 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201) |
| Left 4 Dead 2 | 小米手机（G57 MC2） | 800x450 下 17-19 fps |
| Left 4 Dead | Redmi Note 12S（G57） | [15-40 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201) |
| YOMI Hustle | Redmi Note 12S（G57） | [10-60 fps，带模组](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19166394) |
| DDNet | Redmi Note 12S（G57） | [OpenGL 模式可用，目前只能离线](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19166394) |

</details>

更多玩家结果（按设备和游戏）见 [MaliBridge Library](https://malibridge.com/)。

</details>

## 最佳设置与性能建议

- 先打开 FSR 和帧生成
- 在 **MaliBridge** 页面打开游戏，点**应用设置**
- 保持设备凉爽，关掉其他应用
- 游戏第一次启动会更久，请等几分钟

<details>
<summary><b>全部设置和建议</b></summary>

- **一键最佳设置：** 在 **MaliBridge** 页面打开游戏，点 **应用设置**，就会用上和你相近的设备上跑得最好的设置，随时都能撤销。其他玩家分享的设置只能改图形选项。
- **Proton：** 不需要手动切换，应用会自己选一个。如果你还没有 DroidDeck 的 Proton，应用应该会自动下载它（约 630 MB）。如果下载不成功，应用会使用 Valve 的。如果你已经有 DroidDeck 的，请保留它。如果要手动选，请选带“(兼容)”标记的条目。同时有 Linux 版本的游戏（《传送门2》《半条命2》等）需要手动选一个带这个标记的 Proton。
- **先用安全模式（默认）。** 它的兼容性最好。**性能模式**（安全模式：关）在 Mali 桥接按钮下面；在我的平板上差别不大。等游戏已经能正常运行后再试，如果出问题，先切回安全模式再反馈。
- **性能开关**（默认开启）在**性能**页面，单个游戏在该游戏的 **组件** 页面。它能让一些游戏玩起来更快。如果某个游戏开启后变差，就为那个游戏关掉，并发送日志。
- **DXVK：自动**（默认）会为你的手机选择合适的版本。
- **Steam 菜单：自动**（默认）可以避免较旧的 Mali GPU 上 Steam 菜单黑屏。如果 Steam 还是黑屏，改成 **Steam 菜单：软件**，游戏仍然使用 GPU。
- **不使用 proot 运行** 在 **配置 > 性能 > 高级兼容性 > 兼容性设置**（点**打开**）里。开启后，很多游戏应该不需要开发者选项就能运行。在 Android 12 和更新版本上会自动开启，或者应用会问你一次。如果某个游戏有问题，就关掉它。有自己启动器的游戏（EA、Rockstar、育碧）和一些带防拷贝保护的游戏可能还需要开发者选项。
- **MaliBridge 会自动设置的游戏：** 《生化危机5》、《黑暗之魂2》、《饥荒联机版》（Don't Starve Together）、较旧手机上的《半条命2》和《环世界》、Indiana Jones and the Emperor's Tomb，以及 Stray、SOMA 和两款 Amnesia。这些游戏不需要设置启动选项。

安全模式、DXVK 和 Steam 菜单都在 **配置 > 概览** 里，在 **Mali 桥接** 按钮下面。圣诞主题在 **配置 > 启动器** 里。[安装指南](INSTALL.zh-CN.md#每个游戏有多吃配置)按负载高低给游戏分了组。

**建议**

- **游戏卡的话，降低分辨率。** 可以用游戏自己的分辨率或渲染比例，也可以用 DroidDeck 的 Steam 分辨率设置（默认 720p）。当 GPU 是瓶颈时（较弱的芯片上大多数游戏都是）这很有用；对受 CPU 限制的游戏（The Forest、ASTRONEER、Outer Wilds）没有作用。
- **设置帧率上限。** 在 Steam 的性能设置里选 30 或 60（或者能整除屏幕刷新率的数字）。稳定的 30 比忽高忽低的 40 感觉更好，机身也更凉。
- **给设备降温。** 手机发热后会自己降频；我在两台平板上都看到过玩一阵后帧率下降。取下保护壳，不要边快充边玩，长时间游玩时把帧率上限调低一些。
- **先关掉其他应用。** 内存不足时安卓会关闭游戏，较重的游戏需要更多内存：较轻的游戏 8 GB 够用，大型游戏需要 12 GB 或以上。可用内存很少的手机，同一款游戏会慢很多。
- **第一次启动会比较慢。** 第一次打开 Steam，以及第一次启动每个游戏时，都会编译着色器，画面会卡顿。Steam 显示 “Processing Vulkan shaders” 时，等它处理完。之后会流畅很多。
- **留够存储空间。** 游戏之外需要 8-10 GB，再加上每个游戏本身的大小，以及随游玩增长的几百 MB 缓存。**存储**页面可以清理 Proton 日志和每个游戏的着色器缓存，应该还会有一个按钮，用来清理一个月没有玩过的游戏的临时文件。
- **如果 Steam 一直要求登录，或者停在加载画面，** 先登录一次，然后把 Steam 切到离线模式（Steam 菜单里的 Go Offline）。已安装的游戏仍然可以启动；下载和更新需要联网。
- **如果游戏关闭或画面不对，** 先停止会话，然后点 **将日志发送给 MaliBridge**（见下）。每次会话只启动一次游戏，这样日志里只会有一次尝试。
- **游戏跑得不好，就到 [Discord](https://discord.gg/9xC67qTjDq) 问一下**；其他玩家会在那里分享自己的设置。

### 查看帧数

- **Steam 性能叠加层**（Steam 会话中）：按 **⋯** 键打开 Steam 快捷菜单，进入 **Performance**（⚡ 页），调整
  **Performance Overlay Level**：1 只显示帧数，4 显示全部信息（CPU、内存、电池、帧时间曲线）。只有打开时才运行。
  所有设备都能用；隐藏温度传感器的三星平板也能用。手机不让应用读取的数值（常见的是 CPU 温度或 GPU 功耗）显示为 0。
- **性能 HUD**（DroidDeck Mali 自带）：侧边菜单 → **显示** → **性能 HUD**。显示帧数，以及电量、电池温度、功耗（瓦）和
  安卓的温控状态，数据来自安卓本身，所以所有设备都能用。功耗只在会报告电池电流的手机上显示，温控状态需要安卓 10 或更新版本。
  Steam 会话中默认关闭，因为已有 Steam 的叠加层。想只在游戏运行时显示，可以打开 **仅在游戏期间显示 HUD**。

</details>

## 获取帮助

关闭游戏，点**将日志发送给 MaliBridge**，把代码发到 [Discord](https://discord.gg/9xC67qTjDq) 的 **#help**。

<details>
<summary><b>日志会发送什么，怎样反馈</b></summary>

> [!TIP]
> 最快的帮助在 [Discord](https://discord.gg/9xC67qTjDq)（中国大陆可能无法直接访问）：其他玩家和我都会在那里回答。

**将日志发送给 MaliBridge（Send logs to MaliBridge）。**

1. 让游戏关闭，然后在侧边菜单点 **停止**（Stop）。
2. 点 **将日志发送给 MaliBridge**（在 **配置 > 概览**、会话结束画面或侧边菜单里）。它会给你一个短代码，例如 `ML-XXXX`。
3. 把代码贴到 Discord 的 **#help** 频道或 [GitHub Issues](https://github.com/ASEbrahim/MaliBridge/issues) 里。

上传的内容（同意前应用会这样说明）：你的设备型号、你运行过的游戏名称，以及这次会话的日志。账户名、密码和令牌会先被移除。日志保存 90 天，只有开发者能看到。

**新建 issue：** 打开 [Issues](https://github.com/ASEbrahim/MaliBridge/issues)，写上手机型号、MaliBridge 版本、你做了什么、发生了什么（比如“Steam 一直没出现”或“游戏一启动就关闭”），以及日志代码。用中文或英文写都可以，机器翻译也没问题。

**最有帮助的反馈：** 表格里没有的 Mali 设备、黑屏，以及一启动就关闭的游戏。每次会话只启动一次游戏，这样日志里只会有一次尝试。

**游戏一启动就关闭，没有画面？** 再启动一次，然后发送日志。游戏这样关闭后，下一次启动会保存额外的日志，日志代码就能看出原因。

[安装指南](INSTALL.zh-CN.md#出现问题时)里有更详细的说明。

</details>

<a id="已知问题"></a>

## 还没修好的问题

- 在 Valve 的 Proton 上，《对马岛之魂》（DirectX 12）和《生化危机 5》很可能还无法启动
- EA、Rockstar 和育碧的游戏可能需要开发者选项
- 设备发热时，大型游戏会变慢
- 《艾尔登法环》可能会在启动时关闭，再启动一次
- 《寂静岭 f》玩一阵后可能会关闭
- 《女神异闻录 3 Reload》在某些地方，画面上仍可能有一瞬间闪过一团彩色
- 开启“不使用 proot 运行”时，Steam 打开更慢

<details>
<summary><b>全部已知问题</b></summary>

**使用 v0.5.9.1 的新手机：**

- 如果你还没有 DroidDeck 的 Proton，应用现在应该又能自动装好它。DroidDeck 自己的页面上目前没有 11-11.10，所以会从我的发布页下载。这是 DroidDeck 的原版文件，没有改动。如果下载不成功，应用会使用 Valve 的 Proton。如果你已经有 DroidDeck 的 Proton，什么都不会变
- 在 Valve 的 Proton 上，《对马岛之魂》（DirectX 12）和《生化危机 5》很可能还无法启动
- 有些大型 DirectX 12 游戏在那里暂时还缺少我的几项修复
- 在 Valve 的 Proton 上，有些游戏里的视频无法播放。《废墟图书馆》可能会一直是灰色画面

**v0.5.9.1 起应该会更好，但我还没亲眼看到问题消失：**

- 天玑 8400 上的**《生化危机 4》**，图形错误应该没有了
- **《歧路旅人 0》**读取存档时关闭
- 有些 DirectX 11 游戏缺少文字或贴图，例如 **F1 Manager 24**
- 使用较新驱动的天玑 8400 和 8500 上变黑或变绿的视频，例如**《丝之歌》**和 **Drunken Goddess Reflux**
- 使用会关闭 TSO 的 FEX 预设（例如 Extreme-gn）时，**《只狼》**在标题画面后关闭
- **《往日不再》**在 Mali-G615 上运行几分钟后关闭，以及 Steam 版**《战地 4》**无法启动
- 使用最新驱动的 Mali-G52 上的 DirectX 9 到 11 游戏
- **《战争雷霆》**里的黑色世界，以及**《皇家骑士团：重生》**里的黑色背景
- 部分较新的华为手机上 **Steam** 一打开就关闭
- 天玑 8400 上的**《生化危机 7》**，第一次启动时的图形错误应该没有了
- 天玑 9500 上**《Warframe》**大约一分钟后关闭
- Mali-G57 上**《FIFA 19》**无法启动
- **《刺客信条》Black Flag Resynced** 无法完成启动
- **《匹诺曹的谎言》**在天玑 8400、8500 和 9500 上加载时卡住
- **《最终幻想 VII 重制版》**在天玑 9400 上世界变黑
- **《极限竞速：地平线4》**在天玑 8400 和 8500 上编译着色器时关闭
- **《荒野大镖客：救赎 2》**在我的平板以外的 Mali GPU 上关闭
- **《瑞奇与叮当：时空跳转》**在 Mali-G720 上显示标志时关闭
- **BeamNG.drive** 无法启动
- **《对马岛之魂》**的图形错误
- Mali-G615 上**《神秘海域》**和**《看门狗》**的图形错误或关闭
- Mali-G57 上 **He is Coming** 没有地图
- 使用 FEX 预设 Performance 时，**《生化危机》系列**玩几分钟后卡死
- 退出 **tModLoader** 时卡住
- 选了旧版 DXVK 后，DirectX 12 游戏一直黑屏
- Pixel 10 上 Steam 关闭，以及华为手机上 Steam 登录页面闪烁
- 画面和平板屏幕一样大时，点击按钮没有反应
- 桌面模式有一半仍然是英文
- 自己添加、不通过 Steam 启动的**《古墓丽影：暗影》**、**《古墓丽影：崛起》**和**《刺客信条 III》**在显示画面前关闭。第二次启动会换一种方式
- 部分手机上**《漫威蜘蛛侠：重制版》**、**《对马岛之魂》**和 **Tetris Effect** 第一次启动时缺少部分画面
- **《鬼泣 4：特别版》**比应有的速度慢
- 内存不到 14 GB 的设备上，DirectX 12 的 **Apollo Justice** 和**《生化危机 3》**占用太多内存
- **GTA V**（Legacy）和**《黑暗之魂 III》**在游玩时占用的内存越来越多
- 在我的平板以外的 Mali GPU 上，内存 10 GB 或更多的设备运行 **GTA V** 时提示显存不足
- 在我的平板以外的 Mali GPU 上，**《艾尔登法环》**和**《寂静岭 2》**占用很多内存
- 带模组的**《艾尔登法环》**启动时一直黑屏
- Mali-G610 上 DirectX 11 的**《生化危机 2》**非常慢。应用要在启动过一次之后才会做出改变
- 更多 Mali GPU（例如 G610 和 G1-Ultra）上**《生化危机 3》、《生化危机 4》、《生化危机 村庄》和《生化危机：安魂曲》**的图形错误
- **Haydee 2** 看不到游戏世界
- **KOTOR II** 的 Windows 版在最初几个画面后关闭
- 从桌面打开 **Bannerlord** 时找不到自己的文件
- 无法从战网打开**《魔兽世界》**
- 游戏随着自己的启动器一起关闭
- 在较慢的 GPU（例如 Mali-G68）上，游戏在编译着色器时停止
- 使用 Extreme 类 FEX 预设时游戏一直黑屏。下一次启动会换一种方式
- 在有四个快核心和四个慢核心的手机上，游戏被处理器拖慢。应用可以在下一次启动时试用全部八个核心
- 部分较旧的手机上，贴图设置在 DirectX 9 到 11 游戏里不起作用
- 部分从 Android 11 升级到 12 的手机上 Steam 打不开
- Steam 自己的页面占用游戏需要的内存
- 在 Windows 游戏里输入中文

**v0.5.9 新增：**

- 有自己启动器的游戏（EA、Rockstar、育碧）和一些带防拷贝保护的游戏可能还需要开发者选项
- 快速挥剑时，开着 ZeroFG 的话，细的剑可能会短暂出现重影
- 有些游戏在帧数低时会变成慢动作（比如《零 ～红蝶～ REMAKE》），ZeroFG 在那里帮不上忙
- 《生化危机：安魂曲》在天玑 9200 和 9200+（Mali-G715）的手机上无法启动
- 《荒野大镖客：救赎 2》：在 16 GB 内存上测试过。12 GB 也许可以，我还没试过。它需要开发者选项（应用会告诉你怎么开启）和约 130 GB 可用存储空间
- 不支持《荒野大镖客》线上模式
- 《荒野大镖客：救赎 2》加载时可能会关闭。再启动一次就好
- 按下“停止”约 10 秒后，《荒野大镖客：救赎 2》会关闭，所以请先存档
- 在我的平板上，《荒野大镖客：救赎 2》把纹理、阴影和光照设为“极高”，其他都设为“低”，并关闭 FSR 2 时效果最好
- 《黑手党 II》（经典版）需要开发者选项，应用会告诉你怎么开启
- 即时存档（Save state）目前还不能在 Mali 上使用，请在游戏里存档
- 《生化危机 3》在 PowerVR（Pixel 10）上可能黑屏。修复应该会在之后的版本里推出
- 《生化危机：安魂曲》、《寂静岭 f》、《零 ～红蝶～ REMAKE》和《寂静岭 2》还是很吃配置，设备发热后会慢很多
- 《寂静岭 f》玩一阵后仍可能关闭，树看起来也很简单
- 《光与影：33号远征队》在一些地方可能出现黑色方块和扁平的树叶（在 Lumiere 见过）
- 《寂静岭 2》有时会一直加载不完
- 《艾尔登法环》可能会在启动时关闭。再启动一次就好
- 一些 EA 游戏在启动时仍可能关闭（《星球大战 绝地：陨落的武士团》、《战地 4》、Lost in Random）
- 《怪物猎人：崛起》在 Mali-G925 上可能黑屏，大多在任务开始时
- 《零 ～红蝶～ REMAKE》的开场可能过亮
- x86-64 Steam 客户端可能无法完成设置，之后 Steam 就打不开。请把 Steam 设置 > Steam 客户端 改回默认的 ARM64
- 游玩时如果看不到 Steam 的菜单，按 Steam 按钮
- GPU 出错后，游戏可能一直显示旧画面。关掉再启动一次
- 《生化危机》系列在 FEX 预设“性能（TSO 关，最快）”下可能卡死。请用默认预设或“性能（TSO 开，更稳）”
- 很多从旧版本更新的玩家暂时无法在游戏页面把“开发者选项”设为“关闭”，直到在 配置 > 性能 > 高级兼容性 > 兼容性设置 里开启“不使用 proot 运行”
- 开启“不使用 proot 运行”时，Steam 打开可能会多花几秒。全新安装时、在一些从旧版本更新的手机上它会自动开启，或者在你点“试试”之后开启
- 内存少的手机上，安卓仍可能关掉大型游戏
- 更新后的第一次启动可能要几分钟。每个游戏的第一次启动也会更久。它可能正在构建着色器，请等几分钟

<details>
<summary><b>较早的、仍未解决的问题</b></summary>

- **《守望先锋 2》** 进出英雄自定义后，菜单可能闪烁或出现粉色色块。
- **Mali-G925 上的《艾尔登法环》** 在少数几个地方可能出现重复画面或画面错乱。如果你遇到了，请点“将日志发送给 MaliBridge”，并说明是在游戏里的哪个地方。
- **安装后的第一次启动**可能要好几分钟 Steam 才会出现。让它完成一次，之后的启动会快很多。游戏第一次启动时准备着色器会更卡。
- **《寂静岭 2》、《光与影：33号远征队》和《赛博朋克 2077》** 即使在 Mali-G925 上也还是很吃配置。GTA V 启动可能要很久，《寂静岭 2》玩一段时间后可能会闪退。
- **Mali-G925 上的《生化危机 村庄》** 仍可能出现黑斑和画面卡住。正在处理。
- **《生化危机4》**：到新地方编译着色器时卡顿很多，第一次启动黑屏时间很长，最高画质可能会内存不足。在 Galaxy Tab S11 Ultra 上玩一段时间后可能会闪退。
- **《生化危机 4》** 以前在一些手机上可能出现破碎的灰色方块（有玩家在 Mali-G615 和 Mali-G720 上反馈过）。这个版本应该能改善，但我没法在那些手机上测试，所以日志很有帮助。
- **《生化危机 2》** 用 DirectX 12 时，以前在 Mali-G615 上可能出现同样的方块，在 Mali-G720 上也有可能。这个版本应该也能改善。如果你还是遇到了，请用它的 DirectX 11 版本。
- **月蚀**（Eclipse）会让手机更热，有些游戏（比如 G925 上的《艾尔登法环》）关掉反而帧数更高。在天玑 9400 和 9400+ 上玩《艾尔登法环》时，应用现在会自动不使用它。
- **《生化危机5》** 需要 DroidDeck-Proton 11-11.10。应用应该会自动安装它并帮它选好；如果你在 Steam 里给它选了别的 Proton，会保留你的选择，结束画面会提示你换过来。如果开场动画卡住，按 Back 或 Select 可以跳过。
- 部分手机上 **《极限竞速：地平线6》** 启动时仍然会关闭。
- 部分手机上**从 Epic 添加的《无主之地2》** 可能在启动时关闭。
- **《半条命》** 打开手电筒后可能会明显变慢。
- **Galaxy Tab S10+ 上的《小缇娜的奇幻之地》** 第一次准备着色器时可能会崩溃。
- **Project DIVA AFT** 的角色模型可能仍有显示问题。
- 在应用自带的编辑器里**编辑很长的文本文件**（约 1 万行）时可能会丢字。
- 一些边走边加载贴图的游戏（《黑暗之魂3》、Hob、《生化危机 村庄》）在**移动时会短暂卡顿**。卡顿的游戏的日志会有帮助。
- 天玑 9500 手机（Mali-G1-Ultra）的部分游戏有**绿色方块贴图问题**。正在处理。
- **Galaxy Tab S9 FE（Mali-G68）上的 OpenGL 游戏**可能出现贴图错误，例如 OpenGL 模式下的《欧洲卡车模拟2》。
- 部分小米、POCO 和 vivo 手机上 **Steam 菜单反复关闭**，以及 POCO X8 Pro 上游戏回到 Steam（[#55](https://github.com/ASEbrahim/MaliBridge/issues/55)）。v0.5.8 应该修好了菜单的问题，如果还会出现，出现后马上发送日志就行。
- 在**部分 vivo 和 iQOO 手机**上，Steam 的菜单可能比较慢，打开菜单时会白屏闪一下。日志会有帮助。
- **手机内存不足时游戏被关闭。** 先关掉其他应用，每次会话只启动一个游戏。
- **Android 10 的较旧华为手机**（P30、P40 Pro）登录 Steam 后可能一直黑屏。还没有修好，日志会有帮助。
- **《Bright Memory: Infinite》** 在 Mali-G720 上用 DirectX 12 时，关卡加载时可能会关闭，请改用 DirectX 11。在 Mali-G720 上用 DirectX 11 时，部分表面可能不显示。
- **Mali-G925 上的 Stray、ENDER LILIES、Poppy Playtime 和 ASTRONEER** 颜色较平淡，没有游戏自己的调色效果。**Stray 加 `-dx12` 启动**时，在那上面大约 60 秒后关闭；默认的 DX11 没有问题。
- **《生化危机2》** 菜单上可能出现 “Failed to send play data to RE NET”。按 OK 即可，游戏正常运行。
- **《黑暗之魂3》在较慢的设备上**可能提示 “Frame rate unsuitable for online play” 并回到标题画面。这是游戏自己的规则（低于约 20 fps），在这些设备上请离线游玩。
- **Outer Wilds、ASTRONEER 和 The Forest** 在 G925 上受 CPU 限制，降低分辨率或画质帮助不大。

</details>

</details>

## 接下来

- 更多 DirectX 12 游戏
- 大型游戏更高的帧率
- 更省内存，照顾 8 GB 手机
- 更多设备

## 常见问题

<details>
<summary><b>常见问题</b></summary>

**需要多少存储空间？**
游戏之外约 **8-10 GB**：Linux 运行环境、Steam 客户端和 Proton。每个游戏另外需要它本身的大小，再加几百 MB。

**可以保留官方 DroidDeck 吗？**
可以。DroidDeck Mali 是独立的应用，有自己的 Steam 登录、游戏和设置。

**带反作弊的网络游戏能玩吗？**
我没有测试过。很多反作弊系统在 Proton 下根本无法运行，所以基本无法游玩。

**免费吗？是官方的吗？**
免费。它不是官方 DroidDeck 的一部分：DroidDeck Mali 是一个可以配合 DroidDeck 使用的版本，由一个单独的项目制作。

更多问题见[安装指南的常见问题](INSTALL.zh-CN.md#常见问题)。所有版本：[发布历史](https://github.com/ASEbrahim/MaliBridge/releases)。

</details>

## 交流与支持

所有测试、发送日志和支持 MaliBridge 的朋友都在 [致谢名单](CREDITS.zh-CN.md) 里。谢谢大家！

- Discord：[加入服务器](https://discord.gg/9xC67qTjDq)，获取帮助和新消息（中国大陆可能无法直接访问）
- 在 [Ko-fi](https://ko-fi.com/asebrahim) 上支持我
- 抢先体验：通过 [Patreon](https://www.patreon.com/c/ASEbrahim) 或 [支付宝 / 微信](https://buy.polar.sh/polar_cl_7KGimwrfMBmxTPXqSxih9HSe4IPfx3iVsjqaf0TJ47x)（一次性 1 个月通行证）在正式发布前拿到支持者版本
- 视频：[哔哩哔哩](https://space.bilibili.com/3747573858831484) · [YouTube](https://www.youtube.com/@malibridge)
- 反馈问题和设备报告：[GitHub Issues](https://github.com/ASEbrahim/MaliBridge/issues)

## 致谢与许可

MaliBridge 采用 GPL-3.0-or-later 许可，并在第 7 节附加了两条条款（见 [NOTICE](NOTICE)）：发布 MaliBridge 或基于它的作品时，需要保留明显的 “MaliBridge by ASEbrahim” 署名和指向本页的链接；修改过的版本不能自称 MaliBridge。详见 [LICENSE](LICENSE)。源文件都带有 SPDX 许可声明头和版权行。

<details>
<summary>名称、DroidDeck 与致谢</summary>

**致谢：** 感谢 Mondyro 找到天玑 9500 的贴图问题（[#24](https://github.com/ASEbrahim/MaliBridge/issues/24)）。

**关于名称。** 欢迎在许可范围内 fork，但 “MaliBridge” 这个名字只指本项目；请给你的 fork 起一个自己的名字。

DroidDeck Mali 基于 [DroidDeck](https://gitlab.com/droiddeck/DroidDeck)（GPL-3.0），但不是官方 DroidDeck 的一部分。帧生成是 [ZeroFG](https://github.com/ZeroFGLabs/ZeroFG)，作者 hy300leosquizz 和 ZeroFG 贡献者，以 Apache-2.0 许可使用，带有我的一些小改动，应用的声明里写明了。它还带有 MLD3D，也就是我构建的 [vkd3d-proton](https://github.com/HansKristian-Work/vkd3d-proton)（LGPL-2.1），和 [dxil-spirv](https://github.com/HansKristian-Work/dxil-spirv)（MIT），从 v0.5.7 起还带有给《守望先锋 2》用、从 v0.5.8 起也给更多游戏用的 [DXVK](https://github.com/doitsujin/dxvk)（zlib）和 [dxbc-spirv](https://github.com/doitsujin/dxbc-spirv)（MIT）。

第三方代码和致谢名单见[英文 README](README.md#credits-and-licence)。

</details>

<details>
<summary><b>许可与源代码</b></summary>

许可声明在应用里。

带我的改动的源代码在 [Releases 页面](https://github.com/ASEbrahim/MaliBridge/releases)：应用和 MaliBridge 的 v0.5.8 源代码随 v0.5.9 一起发布。

v0.5.9.1 的应用和图形服务器的源代码可以索取。新建一个 [issue](https://github.com/ASEbrahim/MaliBridge/issues)，写上应用的版本。

v0.5.9 的应用和图形服务器的源代码可以索取。新建一个 [issue](https://github.com/ASEbrahim/MaliBridge/issues)，写上应用的版本。

v0.5.8 的 MaliBridge 源代码不包含 `layer/`、测试和开发笔记；应用里没有任何部分由它们构建。如有需要，请联系我。

DroidDeck 的 Proton 11-11.10 由自由软件组成，主要是 Wine（LGPL-2.1）以及使用各自许可证的其他项目。它的源代码在同一发布页的 `DroidDeck-Proton-11-11.10-source.tar` 里，其中的 SOURCES.txt 列出了每个部分。

v0.5.8、v0.5.9 和 v0.5.9.1 的 MLD3D、Wine 和 PRoot 的源代码可以索取：新建一个 [issue](https://github.com/ASEbrahim/MaliBridge/issues)，写上应用的版本。

</details>

