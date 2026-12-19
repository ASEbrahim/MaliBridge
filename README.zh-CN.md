<h1 align="center">MaliBridge（中文说明）</h1>

<p align="center"><a href="README.md">English</a> | 中文</p>

<p align="center"><b>在使用 Mali GPU 的安卓手机和平板上玩 Steam PC 游戏</b><br>
联发科天玑和 Helio、Google Tensor、小米玄戒、三星 Exynos、华为麒麟和紫光展锐芯片。<br>
从 G52 到 G1-Ultra、G2-Ultra 的 Mali 和 Immortalis GPU，还有 Pixel 10 的 PowerVR 和部分 Xclipse GPU。<br>
直接使用设备自带的驱动，不需要另外安装 GPU 驱动。</p>

<p align="center">
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><img alt="%E4%B8%8B%E8%BD%BD" src="https://img.shields.io/badge/%E4%B8%8B%E8%BD%BD-%E6%9C%80%E6%96%B0%E7%89%88%E6%9C%AC-2ea44f?style=for-the-badge&logo=android&logoColor=white"></a>
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><img alt="Latest version" src="https://img.shields.io/github/v/release/ASEbrahim/MaliBridge?style=for-the-badge&label=version&color=orange"></a>
  <a href="https://github.com/ASEbrahim/MaliBridge/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/ASEbrahim/MaliBridge/total?style=for-the-badge&label=downloads&color=blue"></a>
  <a href="https://discord.gg/9xC67qTjDq"><img alt="Discord" src="https://img.shields.io/badge/Discord-join-5865F2?style=for-the-badge&logo=discord&logoColor=white"></a>
  <a href="https://ko-fi.com/asebrahim"><img alt="Ko-fi" src="https://img.shields.io/badge/Ko--fi-support-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white"></a>
  <a href="https://www.patreon.com/c/ASEbrahim"><img alt="Patreon" src="https://img.shields.io/badge/Patreon-early%20access-F96854?style=for-the-badge&logo=patreon&logoColor=white"></a>
  <a href="https://buy.polar.sh/polar_cl_7KGimwrfMBmxTPXqSxih9HSe4IPfx3iVsjqaf0TJ47x"><img alt="Alipay / WeChat" src="https://img.shields.io/badge/Alipay%20%2F%20WeChat-early%20access-1677FF?style=for-the-badge&logo=alipay&logoColor=white"></a>
</p>

<p align="center">
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><b>下载</b></a> ·
  <a href="INSTALL.md"><b>安装指南（英文）</b></a> ·
  <a href="#我的设备能用吗"><b>我的设备能用吗？</b></a> ·
  <a href="#能运行的游戏"><b>能运行的游戏</b></a> ·
  <a href="https://malibridge.com/"><b>玩家结果（MaliBridge Library）</b></a> ·
  <a href="#最佳设置与性能建议"><b>最佳设置</b></a> ·
  <a href="#获取帮助"><b>获取帮助</b></a> ·
  <a href="#常见问题"><b>常见问题</b></a>
</p>

<table align="center">
<tr>
<td align="center" valign="top" colspan="4"><a href="https://youtu.be/8Ib5GmSTJYg"><img src="docs/img/update-058-video.jpg" alt="视频：MaliBridge v0.5.8! Cyberpunk 2077, Resident Evil 4, GTA V and more" width="800"></a><br>
<i>MaliBridge v0.5.8! Cyberpunk 2077, Resident Evil 4, GTA V and more</i><br>
<a href="https://youtu.be/8Ib5GmSTJYg">YouTube</a></td>
</tr>
<tr>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/lYsYFBfKz04"><img src="docs/img/cyberpunk-058-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《赛博朋克 2077》" width="400"></a><br>
<i>《赛博朋克 2077》白天和夜晚，Galaxy Tab S11 Ultra，720p，关闭光线追踪，v0.5.8。</i><br>
<a href="https://youtu.be/lYsYFBfKz04">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/NxD13iFS3lw"><img src="docs/img/re4-058-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《生化危机4》" width="400"></a><br>
<i>《生化危机4》，Galaxy Tab S11 Ultra，720p，关闭光线追踪和 FSR，v0.5.8。</i><br>
<a href="https://youtu.be/NxD13iFS3lw">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/9x2eQnHzUZk"><img src="docs/img/clair-058-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《光与影：33号远征队》" width="400"></a><br>
<i>《光与影：33号远征队》（有剧透），Galaxy Tab S11 Ultra，v0.5.8。</i><br>
<a href="https://youtu.be/9x2eQnHzUZk">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/lU4PvMjWr5k"><img src="docs/img/gta-058-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩 GTA V" width="400"></a><br>
<i>GTA V（传承版）警察追逐，Galaxy Tab S11 Ultra，v0.5.8。</i><br>
<a href="https://youtu.be/lU4PvMjWr5k">YouTube</a></td>
</tr>
<tr>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/XMgH4qHb-xc"><img src="docs/img/re8-057-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《生化危机 村庄》" width="400"></a><br>
<i>《生化危机 村庄》，Galaxy Tab S11 Ultra，720p，视频中途会改设置，v0.5.7。</i><br>
<a href="https://youtu.be/XMgH4qHb-xc">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/UC-PQ5cu5PA"><img src="docs/img/eldenring-057-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《艾尔登法环》" width="400"></a><br>
<i>《艾尔登法环》打 Margit，Galaxy Tab S11 Ultra，720p 高画质，v0.5.7。</i><br>
<a href="https://youtu.be/UC-PQ5cu5PA">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/mUKfpkeGiMo"><img src="docs/img/witcher3-057-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《巫师 3》" width="400"></a><br>
<i>《巫师 3》（DX12），Galaxy Tab S11 Ultra，低和高混合设置，v0.5.7。</i><br>
<a href="https://youtu.be/mUKfpkeGiMo">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/VB7nx8X08ZI"><img src="docs/img/liesofp-057-video.jpg" alt="视频：在 Galaxy Tab S11 Ultra 上玩《匹诺曹的谎言》" width="400"></a><br>
<i>《匹诺曹的谎言》打 Laxasia，Galaxy Tab S11 Ultra，720p 低画质 + FSR 3，v0.5.7。</i><br>
<a href="https://youtu.be/VB7nx8X08ZI">YouTube</a></td>
</tr>
</table>

<p align="center">更多 v0.5.8 视频：<a href="https://youtu.be/lIT5KjCVMcU">《匹诺曹的谎言》</a> · <a href="https://youtu.be/7CCO-5GQ0p8">《只狼》</a> · <a href="https://youtu.be/G36MhxyYHv0">《尼尔：机械纪元》</a> · <a href="https://youtu.be/ohic-ftMyeg">《生化危机3》</a> · <a href="https://youtu.be/_Ds2skRPqbs">《寂静岭 2》</a> · <a href="https://youtu.be/EeXuRGuZ9dI">《幽灵行者》</a><br>
更早的视频：<a href="https://youtu.be/DtwWIQ4TWkI">v0.5.7 更新说明</a> · <a href="https://youtu.be/j32-ADueh7g">MaliBridge 是什么？(v0.5.6)</a> · <a href="https://youtu.be/5uNwzfRtVfM">《生化危机2》</a> · <a href="https://youtu.be/RAQajpT91L8">《生化危机3》</a> · <a href="https://youtu.be/G6H-xtBnkLE">《鬼泣5》</a> · <a href="https://youtu.be/ByL7c7jNg3M">Stray</a> · <a href="https://www.youtube.com/watch?v=xTerCRrXkIU">《铁拳7》</a> · <a href="https://youtu.be/nikeajHpf5s">《黑暗之魂3》</a> · <a href="https://youtube.com/shorts/jAMXM8XYq8Y">ULTRAKILL</a> · <a href="https://youtu.be/rdEQbt02dK4">《只狼》</a><br>
<a href="https://www.youtube.com/@malibridge">更多视频</a> · <a href="https://space.bilibili.com/3747573858831484">哔哩哔哩</a></p>

<p align="center"><img src="docs/img/ingame-v058.jpg" alt="《生化危机 3》、《尼尔：机械纪元》和《幽灵行者》通过 MaliBridge 运行" width="900"><br>
<i>《生化危机 3》、《尼尔：机械纪元》和《幽灵行者》，用 v0.5.8 在我的 Galaxy Tab S11 Ultra 上拍摄。</i></p>

<p align="center"><img src="docs/img/app-v056.jpg" alt="应用里的 MaliBridge 页面和一键最佳设置" width="900"><br>
<i>应用里的 MaliBridge 页面和一键最佳设置，Galaxy Tab S10+。</i></p>

> [!IMPORTANT]
> 请从本页的 [Releases](https://github.com/ASEbrahim/MaliBridge/releases) 下载 DroidDeck Mali。其他网站上的副本可能是旧版本或被改动过。
> 官方 [DroidDeck](https://github.com/Droid-Deck/DroidDeck) 没有包含 MaliBridge。

> 这是英文 README 的中文翻译。如有出入，以[英文版](README.md)为准，那里更新得最快。

**[加入 Discord](https://discord.gg/9xC67qTjDq)**：帮助、新消息和更多额外内容（中国大陆可能无法直接访问）。

**当前版本：v0.5.8**，基于 DroidDeck 0.8.0085 和他们更新的修复。更早的版本见 [Releases 页面](https://github.com/ASEbrahim/MaliBridge/releases)。

<!-- readme2 -->
MaliBridge 运行在 **DroidDeck Mali** 里，这是我制作的 DroidDeck 版本（DroidDeck 是在安卓上运行 Steam 客户端和 PC 游戏的应用）。它是免费的。

**玩家已经在 230 多种不同的手机、平板和掌机上用它运行过 1000 多款游戏。**
这是根据玩家发来的日志统计的：游戏以 15 fps 以上运行了至少一分钟。

我的两台平板上的一些例子，大多是 720p、不开超分辨率：

| 游戏 | Tab S11 Ultra（Mali-G925） | Tab S10+（Mali-G720） |
|---|---|---|
| 《生化危机 2》 | 50-60 fps | 约 50 fps |
| 《生化危机 3》 | 30-65 fps | 约 36 fps |
| GTA V | 30-55 fps | |
| 《尼尔：机械纪元》 | 36-58 fps | 约 35 fps |
| 《生化危机 村庄》 | 30-65 fps | 20-23 fps |
| 《生化危机 4》 | 城堡里 23-39 fps | |
| 《赛博朋克 2077》 | 18-24 fps | |

在 [MaliBridge.com](https://malibridge.com/) 或应用的 **MaliBridge** 页面里，可以查看你的手机表现如何，以及和你类似的手机上跑得最好的设置。

## v0.5.8 新内容

到目前为止最大的一次更新。帧数来自我的 Galaxy Tab S11 Ultra（Mali-G925）和 Tab S10+（Mali-G720），大多是 720p、不开超分辨率。

**在 v0.5.7 上不能运行、现在能运行的游戏**
- 《生化危机 4 重制版》（城堡里 23-39 fps）、GTA V 传承版（30-55 fps）和增强版（内存大的设备）
- 《赛博朋克 2077》（18-24 fps）、《光与影：33号远征队》（战斗 20-26 fps）、《寂静岭 2》（15-28 fps）
- 《无人深空》（星球 25-35 fps，太空 40-60）、《戴森球计划》（18-37 fps）和《正当防卫 2》

**MLD3D，我们自己为 Mali 做的 DirectX 12**（还在开发中）
- 让《生化危机 4》、《寂静岭 2》、《P的谎言》和《光明记忆：无限》能运行，没有它会在 Mali 上黑屏、崩溃或关闭
- 《艾尔登法环》、《赛博朋克 2077》、《巫师 3》、《生化危机 3》和《符文工房》也会自动使用它，14 GB 以下的手机上还有《生化危机 2》和《生化危机 村庄》
- 更少的内存：《P的谎言》少用 1.2 GB，《生化危机 2》少用 0.8 GB，每个游戏还能设置 DX12 内存上限

**DXVK MaliBridge，我们自己为 Mali 做的 DirectX 8 到 11**
- 《守望先锋 2》、GTA V 传承版、《只狼》、《尼尔：机械纪元》、《黑暗之魂 III》、《迷失》（Stray）、《异星探险家》、《生化危机 5》和 Portal 会自动使用它，其他游戏也可以选它
- 提前编译着色器，应用更新后保留着色器缓存，也为 32 位 DX9 游戏保存缓存（《生化危机 5》的卡顿从 6-7 次降到 1 次）
- GTA V 传承版少用约 400 MB 内存

**速度**
- **Eclipse**，适合吃 CPU 的游戏：《生化危机 3》18 → 36 fps，《尼尔：机械纪元》19 → 35，《只狼》20 → 28，《异星探险家》30 → 38。有些游戏开了反而更慢，所以每个游戏单独开关
- **Performance Plus**，现在对所有游戏开启：《生化危机 2》30-35 → 50-60 fps，《尼尔：机械纪元》+23%，《生化危机 3》+15-20%
- 《黑暗之魂 III》快约 23%，《使命召唤：黑色行动 III》快 8%，《艾尔登法环》在 Mali-G925 上更快

**更少卡顿**
- 应用自带 **19 个游戏的着色器包**：《生化危机 3》和《生化危机 4》、《赛博朋克 2077》、《寂静岭 2》、《巫师 3》、《光与影：33号远征队》、GTA V、《艾尔登法环》、《黑暗之魂 III》、《只狼》、《尼尔：机械纪元》、《迷失》（Stray）、《上古卷轴 5 特别版》、《守望先锋 2》、《空洞骑士》、《丝之歌》、《戴森球计划》、《异星探险家》和 Portal
- 《艾尔登法环》第一次启动的编译少约 98%，《生化危机 3》从 17 次卡顿降到 0
- **录制着色器**：玩的时候为任何 DX9 到 DX12 游戏生成自己的着色器包

**更少内存**
- 内存低于 12.5 GB 时自动使用更轻的贴图，Steam 的浏览器和 Rockstar 的 Social Club 不再占着好几 GB
- 在 11-12 GB 的平板上，安卓不会再在 2 分钟后关掉《艾尔登法环》

**应用、Steam 和操作**
- 把手机存储里的游戏复制到应用里，在 **Components** 里为每个游戏选我们的 DXVK、MLD3D 和 FEX，还有实验性的 UE5 解锁
- 组合键、按住拖动开火、按游戏的操作布局（可导入导出）、L3 和 R3、DualSense 振动强度
- 华为 Maleoon 和较旧的麒麟手机现在能显示 Steam，Steam 离线模式，下载到存储卡，120 Hz 屏幕上平稳的 30/40/60 fps 上限
- 基于 DroidDeck 0.8.0085，包含他们的 200 多项改动

**修复：** 可能让任何游戏卡在启动的问题、DirectX 12 的《生化危机 2》和《生化危机 3》黑屏、《巫师 3》的灰色水面、《生化危机 村庄》花园的闪烁、GTA 的 "Rockstar Service failed to start"、《极限竞速：地平线 4》的闪退少了很多，还有大约 60 项。全部都在下面的列表里。

<!-- whats-new-058 -->
<details>
<summary><b>v0.5.8 的全部新内容</b></summary>

这些都是新改动，并不是每一项都在玩家的手机上确认过。

帧数来自我的 Galaxy Tab S11 Ultra（Mali-G925，16 GB）和 Tab S10+（Mali-G720，12 GB），大多是 720p、不开超分辨率。你的结果可能不一样。

**在 0.5.7 上完全不能运行的游戏**
- 《生化危机 4 重制版》· 在 Mali-G925 上城堡里 23-39 fps。室外更吃配置。
- GTA V · 在 G925 上 30-55 fps，看地点，很稳定。
- GTA V 增强版（DX12）· 差不了多少，但只适合内存大的设备。
- 《赛博朋克 2077》· 在 G925 上 18-24 fps。
- 《光与影：33号远征队》· 在 G925 上战斗 20-26 fps。还是很吃配置。
- 《寂静岭 2》· 在 G925 上 15-28 fps，看地点。
- 《无人深空》· 在 G720 上星球 25-35 fps，太空 40-60 fps。
- 《戴森球计划》· 在 G720 上 18-37 fps。
- 《正当防卫 2》· 能过 "Updating executable" 这一步，可以玩了。

**重大改进**
- 一个可能让任何游戏在启动时卡住的问题修好了：游戏一直停在黑屏上（"仍在启动"）。你们上传的日志里有 21 份是这个问题，MaliBridge 自带的每个 FEX 都修好了。
- **Eclipse** 是每个游戏页面上新的选项，适合吃 CPU 的游戏。在 Tab S10+ 上，《生化危机 3》从约 18 fps 提高到 36，《只狼》从约 20 到 28，《尼尔：机械纪元》开 Eclipse Max 从 19 到 35，《异星探险家》（Astroneer）在一台 11 GB 的 Mali-G720 平板上快了 24%。它不是对每个游戏都有用，有些游戏开了更快，有些反而更慢，所以请每个游戏单独试。它也会让手机更热（Max 会热很多）。在天玑 9300 和 8400 手机上，《生化危机 3》、《只狼》和《异星探险家》会自动打开它，在天玑 9400 这一级别上，《尼尔：机械纪元》和《黑暗之魂 III》也会自动打开。
- **《黑暗之魂 III》**在 G925 上快了约 23%，来自 FEX 的修复和 Eclipse，两个在那里都会自动打开。
- **Performance Plus** 从第一次启动起就对所有游戏开启，遇到有问题的游戏会自动关掉。《生化危机 2》在 G925 上从约 30-35 提高到 50-60 fps，《生化危机 3》在 G720 上快了 15-20%，《尼尔》快了 23%，《生化危机 村庄》不再重复画面（G925 上约 31 fps）。
- **《艾尔登法环》**在 G925 上更快了。在 11-12 GB 的 Mali-G720 平板上，安卓不会再在约 2 分钟时把它关掉，传送几次后也不会闪退，加载和传送后更流畅（游玩时会多用一点存储空间）。它的着色器录制不会再停在固定的上限，上限会根据你的剩余存储空间调整。
- **第一次启动时的着色器卡顿少了很多**，来自应用自带的 19 个游戏的着色器包：
  - Mali-G925：《生化危机 4》、《赛博朋克 2077》、《寂静岭 2》、《巫师 3》（DX12）、《黑暗之魂 III》、《尼尔：机械纪元》和《迷失》（Stray）。
  - Mali-G720：《艾尔登法环》、《上古卷轴 5 特别版》、《戴森球计划》、《空洞骑士》和《丝之歌》。
  - 两者都有：《生化危机 3》和《光与影：33号远征队》。
  - 更多 Mali GPU：GTA V、《守望先锋 2》、《只狼》、《异星探险家》和 Portal。
  - G720 上的《艾尔登法环》编译少了约 98%，《上古卷轴 5 特别版》第一分钟的编译从 5.3 秒降到 0.5 秒，《生化危机 3》（DX11，G720）从 17 次卡顿降到 0，Portal 从 3 次降到 0。
  - 即使 Steam 已经在运行，《戴森球计划》和《异星探险家》也会拿到自己的包，只要空间够，着色器包就会安装（以前要有 2 GB 空闲）。
- **录制着色器**（实验性，每个游戏页面，DX9 到 DX12）会在你玩的时候生成着色器包，下次启动卡顿更少。
- **DX9**：MaliBridge 的 DXVK 现在也会为 32 位 DX9 游戏保存着色器缓存（在 **Components** 里选它）。《生化危机 5》从第二次启动起卡顿从 6-7 次降到 1 次。
- **内存**：《P的谎言》用 MLD3D 时少用约 1.2 GB。内存低于 12.5 GB 的手机会自动把很重的贴图换成轻一点的（8 GB 手机上少用约 1.2 GB，可能会稍微模糊一点），内存低于 12.5 GB 的手机上 DX12 游戏运行时会归还内存，《空洞骑士》和《丝之歌》在 9 GB 以下的手机上贴图内存少用约 75%，《生化危机 2》（DX12）在 14 GB 以下少用约 0.8 GB，省内存功能也恢复正常了。
- Steam 自带的浏览器在内存较少的手机上应该不会再吃掉好几 GB 内存。
- GTA V：游玩时 Rockstar 的 Social Club 不会占着好几 GB 内存，传承版和增强版都一样。启动器关闭后，它用过的内存会还回来。
- 30 fps 上限又变平稳了（0.5.7 让一些游戏不平稳）。
- Steam 的帧数上限（30/40/60）在 120 Hz 屏幕上不再抖动。
- 《巫师 3》在 G925 上白果园约 29 fps（用我自己的画质设置）。《幽灵行者》加了针对 Mali 的修复，在 G925 上更快了。
- 《生化危机 3》从第二次启动起启动更快，在 Mali-G720 上会自动用在我的 Tab S10+ 上跑得最好的设置。《生化危机 村庄》在 14 GB 以下的手机上贴图加载更流畅。
- 《使命召唤：黑色行动 III》快了约 8%，Mali-G68 手机（比如 Galaxy A35）在吃 GPU 的游戏里应该会更快。

**MLD3D，我们自己的 DirectX 12**
- MLD3D 现在发布了，还在开发中。它专门为 Mali 做。
- 它让一些游戏能运行：没有它，《生化危机 4》、《寂静岭 2》、《P的谎言》和《光明记忆：无限》在 Mali 上会黑屏、崩溃或直接关闭。
- 这些游戏会自动使用它：上面四个，加上《艾尔登法环》、《赛博朋克 2077》、《巫师 3》、《生化危机 3》和《符文工房》，在 14 GB 以下的手机上还有《生化危机 2》和《生化危机 村庄》。
- 有了它，Performance Plus 在 DX12 游戏里也能起作用。
- 占用更少的内存：《P的谎言》少用约 1.2 GB，《生化危机 2》少用约 0.8 GB，在 12.5 GB 以下的手机上游戏运行时会归还内存。每个游戏还可以单独设置 DX12 内存上限。
- 《艾尔登法环》和《赛博朋克 2077》的 CPU 负担更小，《生化危机 村庄》在 14 GB 以下的手机上贴图加载更流畅。
- 我只在我的两台平板上测试过。其他 DX12 游戏请在 **Components** 里选它试试，然后发日志。MaliBridge 的 DXVK 和 FEX 也可以在那里给任何游戏选。

**DXVK MaliBridge，我们自己的 DirectX 8 到 11**
- 我们自己的 DXVK 3.2 版本，专门为 Mali 做。在 v0.5.7 里只有《守望先锋 2》使用它。
- 现在这些游戏会自动使用它：《守望先锋 2》、GTA V 传承版、《只狼》、《尼尔：机械纪元》、《黑暗之魂 III》、《迷失》（Stray）、《异星探险家》、《生化危机 5》和 Portal。
- 它会提前编译游戏的着色器，第一次到新地方时卡顿更少，也能加载我们给这些游戏做的着色器包。
- 它的着色器缓存在应用更新后仍然有效，不用每次更新后都从头开始。
- 它也会为 32 位 DX9 游戏保存缓存。《生化危机 5》从第二次启动起卡顿从 6-7 次降到 1 次。
- GTA V 传承版用它时少用约 400 MB 内存。
- 《寂静岭 2》靠它的一部分保留光照和阴影，没有它画面会发白、发平。
- 帧数和 Proton 自带的 DXVK 差不多，好处是卡顿更少、内存占用更小。
- 任何 DirectX 8 到 11 的游戏都可以在 **Components** 里选它。欢迎和其他 DXVK 版本对比，把结果发出来。

**修复**
- Mali-G925 上 DX12 的《生化危机 3》和《生化危机 2》不再黑屏。《生化危机 3》站在安全屋里约 53 fps。
- 《巫师 3》：G925 上不再有灰色的水和 40 秒的卡死。《迷失》（Stray）：不再有深蓝色画面。
- 《生化危机 村庄》花园里的闪烁在所有 Mali 上都没了。
- 《守望先锋 2》之后的启动不会再卡住，启动之间会保留着色器缓存，还带了一个根据你们日志做的更大的着色器包。
- 《极限竞速：地平线 4》在 G925 手机上应该闪退少很多，一个让驱动崩溃的着色器也不会再让整个游戏关掉。
- 《使命召唤：黑色行动 III》能直接启动了（它会问一次是否下载 DroidDeck-Proton 11-14.1，只有这个版本能显示画面），Steam 的后台游戏录制对它关闭。如果你的 Wine 同步设成了 wineserver，游戏页面会提示你，一键改回来。
- 《蝙蝠侠：阿卡姆疯人院》和《蝙蝠侠：阿卡姆起源》：Steam 的后台录制也对它们关闭了。
- GTA IV、GTA V 和其他 Rockstar 游戏不会再报 "Rockstar Service failed to start"。
- 《正当防卫 2》能过 "Updating executable" 这一步了，《黑手党 II》应该也可以。
- 《星露谷物语》和其他 .NET 游戏在某些 FEX 预设下不会再卡在 Steam 标志上。
- 《生化危机 2》的爆音应该没了，游戏在前台时声音会优先处理。
- 《生化危机 2》和《生化危机 村庄》在 Mali-G615 手机上应该不会再闪退。
- 《巫师 3》：手柄应该不会再一直震动。《星球大战：旧共和国武士》1 和 2：不碰摇杆时镜头应该不会自己转。GTA V 触屏操作：应该不会再卡在一直开枪。
- 《火炬之光 II》和其他从 GOG 安装的游戏应该会更快，以前它们一直用着安装程序的慢设置。
- 使用旧版 OpenSSL 的老游戏应该不会再一启动就闪退。
- Drunken Goddess Reflux 和其他一些虚幻 5 游戏应该不会再一启动就闪退。
- Islands and Trains 和其他会创建大量图形对象的游戏应该能撑得更久。
- Pixel 10（PowerVR）上 Steam 的菜单应该不会再闪退。
- 正常关闭的游戏不会再显示 Wine 崩溃。
- 会查找 NVIDIA 库的游戏应该不会在启动时关闭了，把游戏换到另一个 Proton 也应该不会再出问题。
- 着色器缓存很大的游戏不会每次重启都重新编译，着色器包也不会每次启动都重建。
- 在某些手机上看不到网络的游戏现在应该能联网了。
- 游戏应该能看到你真实的时区，会话暂停时游戏声音也会暂停。
- 画中画不会再把游戏限制在 30 fps。
- 《火焰纹章：风花雪月》（recomp）和 Ryujinx 启动时应该能走得更远。
- 育碧、Rockstar、Epic 和 DiRT 的附加包又能下载了。
- 在 Steam 上买的 EA 游戏（比如《极品飞车：热度》）：先在应用的 **游戏商店**里登录一次 EA 账号，之后应该就能不经过 EA 启动器直接启动。
- 如果 Steam 被手机关掉，正在运行的游戏可以继续；Steam 在等一个你看不到的云存档问题时，你会收到提示，而不是卡在启动。
- Steam 菜单应该不会再一直闪退重启，在部分 Mali-G625 手机上也不再闪退。Proton Experimental 列表会保留上一次正常的列表，并有重试按钮。
- 下载 Steam 游戏到存储卡应该能用了，你选的 Steam 帧数上限也会保留。
- 较旧的 Mali 手机（安卓 10，比如华为麒麟）和华为 Maleoon 手机现在应该能显示 Steam 了。
- 安卓 9 手机在会话结束时应该不会再闪退，GPU 驱动太旧时会显示清楚的提示。
- 如果手机在后台关掉了应用，MaliBridge 会告诉你，并带你去能阻止它的设置。

**Components**
- 选择 MaliBridge 的版本现在能正常使用了，每次启动都会说明用了哪个 DXVK、VKD3D 和 FEX，页面会写出 MaliBridge 的 FEX，而不是 "Changed outside Components"。
- 你的选择不是推荐的那个时，会有提示和一键修复按钮。删除一个包时会告诉你哪些游戏失去了选择，名字奇怪的 .wcp 文件也能显示，旧的 MaliBridge VKD3D 选择会换到新的，对你的 GPU 来说太新的 DXVK 应该会告诉你游戏为什么关闭。游戏自己的选择会在它退出时恢复，不会影响其他游戏。

**应用和操作**
- 可以把手机存储里的游戏复制到应用里，有进度、取消和继续。
- 每个游戏的新设置：Eclipse、DX12 内存上限、贴图压缩、贴图在第一次显示时才加载、Rockstar 游戏的 Social Club 离线（默认关闭，会关掉 Rockstar 的在线功能）、录制着色器和 DualSense 振动强度。
- 触屏按键：组合键（一个触屏按键最多按 4 个键）和按住拖动开火，可以按游戏设置。
- 设置 > 性能 里新增实验性部分，里面的 UE5 解锁应该能让一些虚幻 5 游戏越过 "DirectX 12 is not supported"。
- FEX 预设只问一次，每个预设都会说明代价；第一次运行的界面会说明下载为什么在等（有"立即下载"）；图形提示只显示一次，并带有游戏名。
- 屏幕分辨率旁边加了提示：在 Mali 上 720p 或 1080p 会快很多。
- 性能 HUD 占用的 CPU 更少，内存不足时会有提示。
- 可以把安卓里的文字粘贴到游戏或启动器窗口里（比如登录框）；在文件管理器里打开很长的文本文件（比如游戏日志）不会再让应用闪退。
- 桌面模式不再是半英文半中文，MaliBridge 页面可以单独隐藏或移动。
- DualSense 振动时不再有"机器人"一样的嗡嗡声，部分小米平板的手写笔也不会再被当成手柄。
- Send logs 会分段发送、自动重试，上传失败时会在手机上保留一份。
- 启动界面会显示 Proton 下载有多大，约 300 条还是英文的文字现在有了中文和韩文。
- 安卓可能会显示几个新权限，只有在你用到这些功能时才会询问。

**来自 DroidDeck**
- 基于 DroidDeck 0.8.0085 和他们更新的修复：退出游戏后不再黑屏、按游戏的操作设置并可以导入/导出布局、Steam 离线模式 自动/开/关、设置搜索、按游戏的缩放滤镜、在安卓文件里打开已安装的游戏，安卓和 Steam 键盘上的中文输入也回来了。

</details>
<!-- /whats-new-058 -->

## 我的设备能用吗？

设备需要使用 Arm Mali GPU（Immortalis 也属于 Mali）。Pixel 10 系列和部分使用 Xclipse GPU 的三星手机也能用。在下面找到你的 GPU。不确定自己的芯片？可以在“设置 → 关于手机”（或“关于平板”）里查看处理器，也可以用 CPU-Z 之类的应用查看 GPU。

**GPU 系列。** 来自玩家发来的日志（游戏以 15 fps 以上运行了至少一分钟），最新的是 2026 年 12 月：

| GPU | 芯片 | 跑过游戏的设备数 | 玩家的例子 |
|---|---|---|---|
| Mali-G2-Ultra | 玄戒 O3、最新的天玑 | 3 | 120 多款游戏；《杀戮尖塔 2》约 43 fps，《女神异闻录 4 黄金版》60 |
| Mali-G1-Ultra | 天玑 9500 | 25 | 190 款游戏；《丝之歌》约 80 fps，《空洞骑士》约 65，《女神异闻录 5 皇家版》约 55 |
| Mali-G925 / Immortalis | 天玑 9400、玄戒 O1 | 37 | 460 多款游戏；《极限竞速：地平线 4》约 70 fps，《丝之歌》约 70，《求生之路 2》约 45 |
| Mali-G720 / Immortalis | 天玑 9300、8400、8500 | 40 | 300 多款游戏；《空洞骑士》约 57 fps，《守望先锋 2》约 40，《使命召唤：黑色行动 III》约 27 |
| Mali-G715 / Immortalis | 天玑 9200、Tensor G3 和 G4（Pixel 8、9、10a） | 16 | 80 多款游戏；Hades 约 80 fps，Portal 约 65，Portal 2 约 50 |
| Mali-G710 | 天玑 9000、Tensor G2（Pixel 7） | 6 | 13 款游戏；RimWorld 约 58 fps |
| Mali-G615 | 天玑 8300、8350、7300、7400 | 34 | 130 多款游戏；Portal 2 约 54 fps，《丝之歌》约 45，《生化危机 2》约 30 |
| Mali-G610 | 天玑 8000、8100、7200 | 17 | 48 款游戏；《军团要塞 2》约 49 fps，《空洞骑士》约 31 |
| Mali-G625 | 天玑 7500 级别 | 1 | Limbus Company 和《星露谷物语》约 30 fps |
| Mali-G68 | Exynos 1280 和 1380、天玑 1080 | 11 | 25 款游戏；《半条命》约 48 fps，Garry's Mod 约 25 |
| Mali-G78 | Exynos 2100、Tensor G1（Pixel 6）、麒麟 9000 | 6 | Momodora 约 52 fps，《神之亵渎 2》约 21 |
| Mali-G77 | 天玑 1200、1300、Exynos 990 | 7 | 25 款游戏；Hades 约 65 fps，FlatOut 2 约 49 |
| Mali-G76 | 麒麟 990 | 3 | 《星露谷物语》约 45 fps |
| Mali-G57 | Helio G99、天玑 6000 系列、紫光展锐 T820 | 24 | 50 多款游戏；《以撒的结合》约 59 fps，《辐射：新维加斯》约 36 |
| Mali-G52 | Helio G80 级别 | 2 | 《以撒的结合》约 54 fps，Downwell 约 57 |
| PowerVR D 系列 | Tensor G5（Pixel 10 系列） | 4 | 14 款游戏；《奥日与黑暗森林》约 58 fps，《生化危机 3》约 33 |
| 三星 Xclipse 540 和 960 | Exynos 1580 和 2600 | 3 | 《杀戮尖塔 2》约 62 fps，《空洞骑士》约 56 |
| 华为 Maleoon 910 和 920 | 麒麟 9000S 及更新 | 还没有 | v0.5.8 应该能在上面显示 Steam 了。日志很有帮助 |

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
| Mali-G710 | 一加 Ace 2V（天玑 9000） | r32p1 | **可用，有说明** | [玩家反馈](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6335790759)：《RimWorld》能玩 1-2 小时；《半条命2》能启动。需要手动选择 DXVK 1.10.3 |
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
| Immortalis-G925 | 三星 Galaxy Tab S11 Ultra（天玑 9400） | r49p1 | **可用** | 深入测试 |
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
| PowerVR DXT-48-1536 | Google Pixel 10 Pro XL（Tensor G5） |  | **可用，有说明** | 我的测试：Steam 可以运行；从 v0.5.6 起《生化危机3》画面正常，但还有点卡顿 |

</details>

设备不在表里，或者有什么不能用？在应用里点 **Send logs to MaliBridge**（发送日志给 MaliBridge），把代码贴到 [Discord](https://discord.gg/9xC67qTjDq)。

所有设备和玩家的结果见 [MaliBridge.com](https://malibridge.com/)。那里还没有的设备，反馈最有帮助。

**非 Mali 芯片：** 骁龙使用 Adreno GPU，请直接使用官方 DroidDeck。三星较新的 Exynos 芯片使用 Xclipse GPU，其中一些手机可以用（表里有 Galaxy A55）。升级到 Android 17（One UI 9）的三星手机上，Steam 以前会一直停在加载画面；从 v0.5.5.3 起，我测试时 Steam 在 Galaxy S26 FE（Android 17）和 Galaxy A56 上都能进入登录界面。

不在表里的设备，运行得怎么样取决于 GPU 及其驱动。欢迎发送日志（见[获取帮助](#获取帮助)）。

## 快速开始

1. 先在上面的表格里查一下你的芯片。
2. 从[最新版本](https://github.com/ASEbrahim/MaliBridge/releases/latest)下载 `DroidDeck-MaliBridge-....apk` 并安装。安装后的应用名是 **DroidDeck Mali**，可以和官方 DroidDeck 同时存在。
3. 打开 DroidDeck Mali（**Mali bridge** 默认开启，不确定的话到 **配置**（Setup）页面的“概览”里看一下），启动 **Steam** 会话并登录。
4. 直接启动游戏。应用会自己选一个能用的 DroidDeck-Proton，不需要手动切换。
5. 想用和你相近的设备上跑得最好的设置？在 **MaliBridge** 页面打开这个游戏，点 **Apply settings**（套用设置），随时都能撤销。

**需要：** 64 位 Android 8.0 或更新；8 GB 内存以上（较大的游戏建议 12 GB 以上）；游戏之外约 8-10 GB 空闲空间。

**更新：** 应用的 **更新** 页面会提示新版本，点一下就能安装。从旧版本升级时，直接把新的 APK 安装在旧版本上即可，游戏、设置和 Steam 登录都会保留。

[安装指南（英文）](INSTALL.md)里有每一步的详细说明。

**在 [Ko-fi](https://ko-fi.com/asebrahim) 上支持我，或者通过 [Patreon](https://www.patreon.com/c/ASEbrahim) 或 [支付宝 / 微信](https://buy.polar.sh/polar_cl_7KGimwrfMBmxTPXqSxih9HSe4IPfx3iVsjqaf0TJ47x) 获取抢先体验（正式发布前的支持者版本）。**欢迎来 [Discord](https://discord.gg/9xC67qTjDq) 打个招呼，也可以在 [YouTube](https://www.youtube.com/@malibridge) 和 [哔哩哔哩](https://space.bilibili.com/3747573858831484) 上看它的运行效果。

## 能运行的游戏

这些是我在两台平板上玩过的游戏：Galaxy Tab S10+（Mali-G720）和 Galaxy Tab S11 Ultra（Mali-G925），使用[安装指南](INSTALL.md#settings-to-check)里的设置。同一款游戏在 S11 Ultra 上大约快 1.4-2 倍。在其他设备上，表现大致取决于 GPU 的强弱。

**评级**，从差到好：勉强运行、勉强可玩、可玩、很流畅、极佳。我亲自玩过的游戏按实际体验评级，其他的按帧率评级：约 18 fps 起勉强可玩，25 起可玩，33 起很流畅，55 起极佳。

### 大型游戏

| 游戏 | Mali-G720（Tab S10+） | Mali-G925（Tab S11 Ultra） |
|---|---|---|
| Resident Evil 4 (2023) | **尚未评级** | **勉强可玩**，城堡 23-39 fps，射击场 33；室外更吃配置（见已知问题） |
| GTA V Legacy (DX11) | **尚未评级** | **很流畅**，30-55 fps，看地点，很稳定 |
| GTA V Enhanced (DX12) | **可玩**，用我的设置，故事模式约 31-32 fps；很吃内存 | **很流畅**，但只适合内存大的设备；比传承版差不了多少 |
| Cyberpunk 2077 | **尚未评级** | **勉强可玩**，我的 v0.5.8 视频里白天约 18-24 fps，夜晚 18-21（720p，动态分辨率，关闭光线追踪） |
| Clair Obscur: Expedition 33 | **尚未评级** | **勉强可玩**，战斗约 20-26 fps；还是很吃配置 |
| Silent Hill 2 (2024) | **尚未评级** | **勉强运行**，15-28 fps，看地点 |
| Resident Evil 2 | **很流畅**，游戏中中位数 50 fps，最慢的 10% 约 29 | **极佳**，游戏中中位数 62 fps（最慢的 10% 约 53）；从 v0.5.8 起自动打开的 Performance Plus 让警察局里从约 30-35 提高到 50-60 fps，DirectX 12 画面也正常了 |
| Resident Evil 3 | **很流畅**，开 Eclipse 约 36 fps，在这台平板上会自动打开（不开约 18，v0.5.8） | **极佳**，原生 720p 下 30-60 fps，没有锁帧；v0.5.6 修好了方块闪烁。从 v0.5.8 起 DirectX 12 画面正常了，站在安全屋里约 53 fps |
| Resident Evil Village | **可玩**，城堡花园里约 20-23 fps；从 v0.5.7 起不再闪烁 | **很流畅**，30-65 fps，看地点，城堡花园里约 33-35 fps；仍可能出现黑斑（见已知问题） |
| Resident Evil 7 | 未测试 | **极佳**，玩了 9 分钟，中位数 57 fps（最慢的 10% 约 47） |
| NieR:Automata | **很流畅**，Eclipse Max 下约 35 fps（不开约 19，v0.5.8）；平板会变热 | **极佳**，玩了 11 分钟，中位数 58 fps，会掉到二十多 fps |
| Elden Ring（DX12，离线） | **勉强运行**，Limgrave 约 13-15 fps；从 v0.5.8 起安卓不会再在约 2 分钟时把它关掉，传送几次后也不会闪退 | **勉强可玩**，打 Margit 时约 25 fps；v0.5.7 之前的闪烁、卡死和重复画面都没有了（少数几个地方还会出现，见已知问题），从 v0.5.8 起更快了 |
| Sekiro: Shadows Die Twice | **勉强可玩**，开 Eclipse 约 28 fps，在这台平板上会自动打开（不开约 20，v0.5.8） | **很流畅**，我的 v0.5.8 视频里 30-38 fps |
| Dark Souls III | **勉强运行**，站立不动 20-21 fps，移动时更低，并有短暂卡顿（正在处理） | **可玩**，从 v0.5.8 起约 27-31 fps（FEX 修复和 Eclipse 都会自动打开）；移动时短暂卡顿（已知问题） |
| The Witcher 3 (DX12) | **勉强运行**，加载时 GPU 长时间卡住 | **可玩**，约 28-30 fps（用我的设置在白果园约 29）；从 v0.5.6 起不会再在进入菜单前的过场动画里卡死，从 v0.5.8 起不再有灰色的水和 40 秒的卡死 |
| Lies of P | 未测试 | **勉强可玩**，平均约 24 fps（720p；开超分辨率区别不大）；DirectX 12 下加载时的黑屏从 v0.5.7 起应该不会再出现；用 MLD3D 时少用约 1.2 GB 内存（v0.5.8） |
| Overwatch 2 | **很流畅**，约 40-60 fps，有时更高（FSR 1.1，锐度 100%）（见已知问题） | 未测试 |
| Forza Horizon 4 | **极佳**，玩家日志里约 60 fps | **极佳**，玩家日志里约 70 fps；仍可能闪退 |
| Call of Duty: Black Ops III | **可玩**，玩家日志里约 27 fps；从 v0.5.8 起能直接启动 | 未测试 |
| Devil May Cry 5 | 未测试 | **很流畅**，玩了 7 分钟，中位数 45 fps；v0.5.6 修好了闪烁的建筑 |
| Monster Hunter Rise | 未测试 | **可玩**，玩家日志里约 30 fps |
| No Man's Sky | **可玩**，星球上 25-35 fps，太空 40-60；从 v0.5.8 起能进游戏 | **尚未评级** |
| Dyson Sphere Program | **可玩**，18-37 fps，看工厂有多大；从 v0.5.8 起能运行 | 未测试 |
| The Elder Scrolls V: Skyrim Special Edition | **极佳**，Medium 下约 60 fps（上限）；第三人称流畅，首次加载时有些卡顿 | **可玩**，游戏中中位数稳定在 30 fps |
| Ghostrunner | **尚未评级**（仅菜单）：标题画面约 13 fps；开始几分钟内不再丢失 GPU（v0.5.7） | **很流畅**，我的 v0.5.8 视频里大多 31-40 fps |
| Stray | **勉强可玩**，游戏中约 20-23 fps（受 CPU 限制） | **很流畅**，35-60 fps，看地点；颜色较平淡（见已知问题） |
| Deep Rock Galactic | **勉强可玩**，较慢 | **很流畅**，720p 下任务中约 60 到 95 fps（DirectX 12），Space Rig 里低一些 |
| Resident Evil 5 | **极佳**，720p 高画质下第 1-1 章 55-61 fps（中位数 58.4），村子人群里接近 60 | **极佳**，第 1-1 章 51-72 fps |
| Tekken 7 | 未测试 | **很流畅**，游戏中中位数 34 fps，最慢的 10% 约 29（我自己的评级） |
| Sleeping Dogs: Definitive Edition | 未测试 | **很流畅**，玩家日志里约 43 fps |
| Just Cause 2 | **尚未评级**：从 v0.5.8 起能过 "Updating executable" 这一步 | 未测试 |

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
| Outer Wilds | **勉强运行**，游戏中约 10 fps（标题 73）：平板内存不足（12 GB，大量交换） | **可玩**，起始星球 35-45 fps，太空中约 75-80，Brittle Hollow 二十多 fps，看向黑洞时约 17（GPU 一半空闲）；受 CPU 限制 |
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

写着“游戏中中位数”的行，来自我自己在 2026 年 11 月用 v0.5.5 到 v0.5.7 的版本的游玩记录：整段游玩的中位数，不算菜单和加载，和 [MaliBridge Library](https://malibridge.com/) 上的算法一样。G925 上的 Resident Evil 5、Resident Evil 3、G925 上的 Stray 和 The Witcher 3 来自我自己用 v0.5.6 的版本的游玩。其他行是 2026 年 10 月用 v0.4 到 v0.5.5 测的较早数据（游戏自己的帧数统计或屏幕的帧时间），我还没有重新测。《生化危机 村庄》、Deep Rock Galactic、Lies of P、Elden Ring、Overwatch 2、G720 上的 Ghostrunner 和 Stray，以及 Bright Memory 在 G720 和 DirectX 12 下的数字，来自我 2026 年 11 月下旬用 v0.5.7 的版本自己的游玩和测试。写着 v0.5.8 的内容来自我 2026 年 12 月用 v0.5.8 的版本的测试，720p、不开超分辨率，除非这一行另外说明，用的都是新安装时的默认设置。“我的 v0.5.8 视频里”的数字是视频里平板自己的帧数计数器读到的，设置以视频里显示的为准。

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
| Titanfall 2 | 小米 M367FC（玄戒 O3，12 GB） | [**勉强能运行**：57-83 fps，但在较旧的版本上 3-5 分钟后安卓因内存不足将其关闭。还没有在 v0.5.6 上确认](https://github.com/ASEbrahim/MaliBridge/issues/18) |

</details>

<details>
<summary><b>Immortalis-G925（天玑 9400、玄戒 O1）：vivo X200、iQOO Z10 Turbo Plus、Poco X8 Pro Max 等</b>（14 款游戏）</summary>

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
| RimWorld | 一加 Ace 2V（G710） | [用 DXVK 1.10.3 玩了 1-2 小时](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6335790759) |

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

## 最佳设置与性能建议

- **一键最佳设置：** 在 **MaliBridge** 页面打开游戏，点 **Apply settings**（套用设置），就会用上和你相近的设备上跑得最好的设置（Proton、MaliBridge 模式、图形层和启动选项），随时都能撤销。其他玩家分享的设置只能改图形选项。
- **Proton：** 不需要手动切换。应用会自己选一个能用的 DroidDeck-Proton（默认是 DroidDeck-Proton 11-11.10），也不会自己把你的游戏换到更新的版本。列表中 Valve 官方的 “Proton (ARM64)” 和 “Steam Linux Runtime” 在 DroidDeck 里无法启动。同时有 Linux 版本的游戏（《传送门2》《半条命2》等）需要手动选一个 DroidDeck-Proton。
- **先用安全模式（默认）。** 它的兼容性最好。**性能模式**（Safe mode 关闭）在 Mali bridge 按钮下面；在我的平板上差别不大。等游戏已经能正常运行后再试，如果出问题，先切回安全模式再反馈。
- **性能开关**（默认开启）在**性能**页面，单个游戏在该游戏的 **Components** 页面。它应该能降低部分受 GPU 限制的游戏的输入延迟，并让 Steam 性能叠加层占用更少。如果某个游戏开启后变差，就为那个游戏关掉，并发送日志。
- **DXVK: automatic**（默认）会在 GPU 太旧、跑不了 Proton 自带 DXVK 的手机上换用较旧的 DXVK。
- **Steam menus: automatic**（默认）可以避免较旧的 Mali GPU 上 Steam 菜单黑屏。如果 Steam 还是黑屏，改成 **Steam menus: software**，游戏仍然使用 GPU。
- **不使用 proot 运行（实验性）** 在 **配置**（Setup）的**性能**页面里。默认关闭，也还没有在 Mali 桥接上测试过。打开后如果游戏出现问题，请重新关闭。
- **MaliBridge 会自动设置的游戏：** 《生化危机5》、《黑暗之魂2》、《饥荒联机版》（Don't Starve Together）、较旧手机上的《半条命2》和《环世界》、Indiana Jones and the Emperor's Tomb，以及 Stray、SOMA 和两款 Amnesia。这些游戏不需要设置启动选项。

Safe mode、DXVK 和 Steam menus 都在 **配置**（Setup）页面的 **Mali bridge** 按钮下面。[安装指南（英文）](INSTALL.md#how-demanding-each-game-is)按负载高低给游戏分了组。

**建议**

- **游戏卡的话，降低分辨率。** 可以用游戏自己的分辨率或渲染比例，也可以用 DroidDeck 的 Steam 分辨率设置（默认 720p）。当 GPU 是瓶颈时（较弱的芯片上大多数游戏都是）这很有用；对受 CPU 限制的游戏（The Forest、ASTRONEER、Outer Wilds）没有作用。
- **设置帧率上限。** 在 Steam 的性能设置里选 30 或 60（或者能整除屏幕刷新率的数字）。稳定的 30 比忽高忽低的 40 感觉更好，机身也更凉。
- **给设备降温。** 手机发热后会自己降频；我在两台平板上都看到过玩一阵后帧率下降。取下保护壳，不要边快充边玩，长时间游玩时把帧率上限调低一些。
- **先关掉其他应用。** 内存不足时安卓会关闭游戏，较重的游戏需要更多内存：较轻的游戏 8 GB 够用，大型游戏需要 12 GB 以上。可用内存很少的手机，同一款游戏会慢很多。
- **第一次启动会比较慢。** 第一次打开 Steam，以及第一次启动每个游戏时，都会编译着色器，画面会卡顿。Steam 显示 “Processing Vulkan shaders” 时，等它处理完。之后会流畅很多。
- **留够存储空间。** 游戏之外需要 8-10 GB，再加上每个游戏本身的大小，以及随游玩增长的几百 MB 缓存。**存储**页面可以清理 Proton 日志和每个游戏的着色器缓存。
- **如果 Steam 一直要求登录，或者停在加载画面，** 先登录一次，然后把 Steam 切到离线模式（Steam 菜单里的 Go Offline）。已安装的游戏仍然可以启动；下载和更新需要联网。
- **如果游戏关闭或画面不对，** 先停止会话，然后点 **Send logs to MaliBridge**（见下）。每次会话只启动一次游戏，这样日志里只会有一次尝试。
- **游戏跑得不好，就到 [Discord](https://discord.gg/9xC67qTjDq) 问一下**；其他玩家会在那里分享自己的设置。

### 查看帧数

- **Steam 性能叠加层**（Steam 会话中）：按 **⋯** 键打开 Steam 快捷菜单，进入 **Performance**（⚡ 页），调整
  **Performance Overlay Level**：1 只显示帧数，4 显示全部信息（CPU、内存、电池、帧时间曲线）。只有打开时才运行。
  所有设备都能用；隐藏温度传感器的三星平板也能用。手机不让应用读取的数值（常见的是 CPU 温度或 GPU 功耗）显示为 0。
- **性能 HUD**（DroidDeck Mali 自带）：侧边菜单 → **显示** → **性能 HUD**。显示帧数，以及电量、电池温度、功耗（瓦）和
  安卓的温控状态，数据来自安卓本身，所以所有设备都能用。功耗只在会报告电池电流的手机上显示，温控状态需要安卓 10 或更新版本。
  Steam 会话中默认关闭，因为已有 Steam 的叠加层。想只在游戏运行时显示，可以打开 **仅在游戏期间显示 HUD**。

## 获取帮助

> [!TIP]
> 最快的帮助在 [Discord](https://discord.gg/9xC67qTjDq)（中国大陆可能无法直接访问）：其他玩家和我都会在那里回答。

**Send logs to MaliBridge。**

1. 让游戏关闭，然后在侧边菜单点 **停止**（Stop）。
2. 点 **Send logs to MaliBridge**（在 **配置 > Diagnostics**、会话结束画面或侧边菜单里）。它会给你一个短代码，例如 `ML-7F3K`。
3. 把代码贴到 Discord 的 **#help** 频道或 [GitHub Issues](https://github.com/ASEbrahim/MaliBridge/issues) 里。

上传的内容（同意前应用会这样说明）：你的设备型号、你运行过的游戏名称，以及这次会话的日志。账户名、密码和令牌会先被移除。日志保存 90 天，只有开发者能看到。

**新建 issue：** 打开 [Issues](https://github.com/ASEbrahim/MaliBridge/issues)，写上手机型号、MaliBridge 版本、你做了什么、发生了什么（比如“Steam 一直没出现”或“游戏一启动就关闭”），以及日志代码。用中文或英文写都可以，机器翻译也没问题。

**最有帮助的反馈：** 表格里没有的 Mali 设备、黑屏，以及一启动就关闭的游戏。每次会话只启动一次游戏，这样日志里只会有一次尝试。

**游戏一启动就关闭，没有画面？** 再启动一次，然后发送日志。游戏这样关闭后，下一次启动会保存额外的日志，日志代码就能看出原因。

[安装指南（英文）](INSTALL.md#if-something-goes-wrong)里有更详细的说明。

## 已知问题

**v0.5.8 已解决：** 可能让任何游戏卡在启动的问题、Mali-G925 上 DirectX 12 的《生化危机 2》和《生化危机 3》黑屏、《巫师 3》的灰色水面、《生化危机 村庄》花园里的闪烁、Stray 的深蓝色画面、《艾尔登法环》在 11-12 GB 平板上约 2 分钟后关闭、《正当防卫 2》卡在 "Updating executable"，以及 GTA 的 "Rockstar Service failed to start"。Space Marine 也有同样的 "Updating executable" 问题，应该也修好了（[#27](https://github.com/ASEbrahim/MaliBridge/issues/27)），如果没有请告诉我。

**仍未解决：**

- **《守望先锋 2》**进出英雄自定义后，菜单可能闪烁或出现粉色色块。
- **Mali-G925 上的《艾尔登法环》**在少数几个地方可能出现重复画面或画面错乱。如果你遇到了，请点 Send logs，并说明是在游戏里的哪个地方。
- **《艾尔登法环》**第一次离线启动时，大约每 5 次有 1 次会闪退。再启动一次就好。
- **安装后的第一次启动**可能要好几分钟 Steam 才会出现。让它完成一次，之后的启动会快很多。游戏第一次启动时准备着色器会更卡。
- **《寂静岭 2》、《光与影：33号远征队》和《赛博朋克 2077》** 即使在 Mali-G925 上也还是很吃配置。GTA V 启动可能要很久，《寂静岭 2》玩一段时间后可能会闪退。
- **Mali-G925 上的《生化危机 村庄》**仍可能出现黑斑和画面卡住。正在处理。
- **《生化危机4》**：树和草会闪烁，到新地方编译着色器时卡顿很多，第一次启动黑屏时间很长，最高画质即使在 16 GB 上也可能内存不足。在 Galaxy Tab S11 Ultra 上玩一段时间后可能会闪退。
- **Eclipse** 会让手机更热，有些游戏（比如 G925 上的《艾尔登法环》）关掉反而帧数更高。
- **《生化危机5》**需要 DroidDeck-Proton 11-11.10，应用会自动帮它选好；如果你在 Steam 里给它选了别的 Proton，会保留你的选择，结束画面会提示你换过来。如果开场动画卡住，按 Back 或 Select 可以跳过。
- 部分手机上**《极限竞速：地平线6》**启动时仍然会关闭。
- 部分手机上**从 Epic 添加的《无主之地2》**可能在启动时关闭。
- **《半条命》**打开手电筒后可能会明显变慢。
- **Galaxy Tab S10+ 上的《小缇娜的奇幻之地》**第一次准备着色器时可能会崩溃。
- **Project DIVA AFT** 的角色模型可能仍有显示问题。
- 在应用自带的编辑器里**编辑很长的文本文件**（约 1 万行）时可能会丢字。
- 一些边走边加载贴图的游戏（《黑暗之魂3》、Hob、《生化危机 村庄》）在**移动时会短暂卡顿**。卡顿的游戏的日志会有帮助。
- 天玑 9500 手机（Mali-G1-Ultra）的部分游戏有**绿色方块贴图问题**。正在处理。
- **Galaxy Tab S9 FE（Mali-G68）上的 OpenGL 游戏**可能出现贴图错误，例如 OpenGL 模式下的《欧洲卡车模拟2》。
- 部分小米、POCO 和 vivo 手机上 **Steam 菜单反复关闭**，以及 POCO X8 Pro 上游戏回到 Steam（[#55](https://github.com/ASEbrahim/MaliBridge/issues/55)）。v0.5.8 应该修好了菜单的问题，如果还会出现，出现后马上发送日志就行。
- 在**部分 vivo 和 iQOO 手机**上，Steam 的菜单可能比较慢，打开菜单时会白屏闪一下。日志会有帮助。
- **手机内存不足时游戏被关闭。** 先关掉其他应用，每次会话只启动一个游戏。
- **部分 Android 10 的华为手机**（P30、P40 Pro）可能卡在 Steam 安装步骤。v0.5.8 应该已经修复，如果还会出现，日志会有帮助。
- **《Bright Memory: Infinite》**在 12 GB 的 Mali-G720 上用 DirectX 12 时，关卡加载时会内存不足。在 Mali-G720 上用 DirectX 11 时，驱动在某个表面效果上崩溃过一次之后，部分表面可能不显示。
- **Mali-G925 上的 Stray、ENDER LILIES、Poppy Playtime 和 ASTRONEER** 颜色较平淡，没有游戏自己的调色效果。**Stray 加 `-dx12` 启动**时，在那上面大约 60 秒后关闭；默认的 DX11 没有问题。
- **《生化危机2》**菜单上可能出现 “Failed to send play data to RE NET”。按 OK 即可，游戏正常运行。
- **《黑暗之魂3》在较慢的设备上**可能提示 “Frame rate unsuitable for online play” 并回到标题画面。这是游戏自己的规则（低于约 20 fps），在这些设备上请离线游玩。
- **Outer Wilds、ASTRONEER 和 The Forest** 在 G925 上受 CPU 限制，降低分辨率或画质帮助不大。

## 接下来

- **MLD3D：** 让更多 DirectX 12 游戏自动使用它，并提高大型游戏的帧率。
- **《生化危机 4》：** 闪烁的树和草，以及一些地方缺失的部分。
- **更高的帧率：** 《寂静岭 2》、《光与影：33号远征队》、《赛博朋克 2077》、《艾尔登法环》和《黑暗之魂 III》。
- **更少的内存占用**，让 8 到 12 GB 的手机也能跑较大的游戏。
- **更多着色器包**，覆盖更多游戏和更多 GPU。
- **更新的 DroidDeck-Proton 版本**，在 Mali 上测试过之后。
- **更多设备：** 华为 Maleoon 手机，以及 Steam 菜单仍会关闭或黑屏的手机。

## 常见问题

**需要多少存储空间？**
游戏之外约 **8-10 GB**：Linux 运行环境、Steam 客户端和 Proton。每个游戏另外需要它本身的大小，再加几百 MB。

**可以保留官方 DroidDeck 吗？**
可以。DroidDeck Mali 是独立的应用，有自己的 Steam 登录、游戏和设置。

**带反作弊的网络游戏能玩吗？**
我没有测试过。很多反作弊系统在 Proton 下根本无法运行，所以基本无法游玩。

**免费吗？是官方的吗？**
免费。它不是官方 DroidDeck 的一部分：DroidDeck Mali 是一个可以配合 DroidDeck 使用的版本，由一个单独的项目制作。

更多问题见[英文安装指南的 FAQ](INSTALL.md#faq)。所有版本：[发布历史](https://github.com/ASEbrahim/MaliBridge/releases)。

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

DroidDeck Mali 基于 [DroidDeck](https://github.com/Droid-Deck/DroidDeck)（GPL-3.0），但不是官方 DroidDeck 的一部分。它还带有 MLD3D，也就是我构建的 [vkd3d-proton](https://github.com/HansKristian-Work/vkd3d-proton)（LGPL-2.1），和 [dxil-spirv](https://github.com/HansKristian-Work/dxil-spirv)（MIT），从 v0.5.7 起还带有给《守望先锋 2》用的 [DXVK](https://github.com/doitsujin/dxvk)（zlib）和 [dxbc-spirv](https://github.com/doitsujin/dxbc-spirv)（MIT），许可声明在应用里，带我的改动的源代码会晚一个版本公开：v0.5.7 的源代码随 v0.5.8 一起发布。第三方代码和致谢名单见[英文 README](README.md#credits-and-licence)。

</details>
