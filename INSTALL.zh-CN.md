# 安装 MaliBridge

MaliBridge 运行在 **DroidDeck Mali** 里，这是内置了 MaliBridge 的 DroidDeck 版本（DroidDeck 是在安卓上运行 Steam 客户端和 PC 游戏的应用）。请从 [Releases 页面](https://github.com/ASEbrahim/MaliBridge/releases/latest)下载。它会作为单独的应用安装，如果你有官方 DroidDeck，两个可以同时存在。当前版本是 v0.5.9.1，基于 DroidDeck 0.9.0。

它在我的 Galaxy Tab S10+ 和 S11 Ultra 上运行得很好，玩家也在很多其他 Mali 手机和平板上使用它。不确定你的设备行不行？看看[我的设备能用吗？](README.zh-CN.md#我的设备能用吗)里的表格和 [MaliBridge.com](https://malibridge.com/) 上的结果。

**简单来说：** 安装，启动 Steam 会话（Mali 桥接默认开启），然后启动游戏。应用会为每个游戏自己选一个 Proton。下面的步骤有详细说明。

## 你需要什么

- 使用 **Arm Mali GPU** 的安卓手机或平板（见[设备表](README.zh-CN.md#我的设备能用吗)）。骁龙设备使用 Adreno GPU，请直接使用官方 DroidDeck。
- 64 位 Android 8.0 或更新版本。Mali 驱动很旧的手机（很多 Android 10 的华为手机）还不能运行游戏。
- 在 Android 12 和更新版本上，很多游戏应该不需要开发者选项就能运行。有自己启动器的游戏（EA、Rockstar、育碧）和一些带防拷贝保护的游戏可能还需要。
- 8 GB 或更多内存。较重的游戏需要 12 GB 或以上。
- 游戏之外约 8-10 GB 空闲存储（Linux 运行环境、Steam 和 Proton），再加上你的游戏。
- 一个 Steam 账号，里面有你想玩的游戏。

## 安装

1. 你可以保留官方 DroidDeck。DroidDeck Mali 会作为单独的应用装在它旁边，有自己的 Steam 登录和游戏。如果你有较旧的 MaliBridge 版本（v0.5.1 之前，名称只显示 “DroidDeck”），等新版本能正常使用后就可以卸载它。
2. 从最新版本下载 `DroidDeck-MaliBridge-v0.5.9.1.apk` 并打开。安卓会让你允许浏览器或文件管理器安装应用，请允许。
3. 打开 **DroidDeck Mali**，查看 **配置 > 概览**：**Mali 桥接**应该显示**开**（在 DroidDeck Mali 里默认开启，如果显示关就点一下）。这个按钮只在 Mali 设备上显示，而且只在没有会话运行时显示。它下面的**安全模式：开**先保持不变（见[安全模式和性能模式](#安全模式和性能模式)）。
4. 启动 **Steam 会话**。第一次启动应该会下载 Linux 运行环境、DroidDeck 的 Proton（约 630 MB）和 Steam，需要几分钟。请保持应用打开。如果可用空间不到 10 GB，或者正在使用移动数据，应用会先问你。
5. 登录 Steam。如果 Steam 询问是否安装 Proton，每次询问时都请点**安装**，并等到 Steam 重启。之后应该就能开始游戏。
6. 如果应用问要不要试试不用开发者选项，点**试试**。如果某个游戏有问题，就在 配置 > 性能 > 高级兼容性 > 兼容性设置（点**打开**）里关掉**不使用 proot 运行**。

## 更新

1. 先在游戏里存档，再停止会话。
2. 把新的 APK 直接安装在旧版本上，或者在应用的**更新**页面升级。不要卸载旧版本，那样会删掉你的游戏。
3. 你的游戏、设置和 Steam 登录都会保留。第一次启动可能要几分钟。

**设置过程中卡住了？** 直接覆盖安装 v0.5.9.1，再点一次**游玩 Steam**。如果可用空间不到 10 GB，应用会先提醒你。你觉得没问题的话，就点**仍然游玩**。

## 要检查的设置

- **兼容性工具。** 应用会为每个游戏自己选一个 Proton。如果你在 Steam 里自己选了一个（游戏的 属性 → 兼容性），会保留你的选择。如果你还没有 DroidDeck 的 Proton，应用应该会自动下载它（约 630 MB）。如果下载不成功，应用会使用 Valve 的 Proton。如果你已经有 DroidDeck 的，请保留它。请只选带“(兼容)”标记的条目，例如 “Proton Experimental ARM64 (兼容)”。没有标记的 Valve 条目和 “Steam Linux Runtime” 在这里无法启动。
- **同时有 Linux 版本的游戏**（《传送门 2》、《半条命 2》等）：如果 Steam 选了 Linux 版本，它在这里可能无法启动。请像上面那样，手动给它们选一个带“(兼容)”标记的 Proton。
- **游戏内的画质设置。** 表格里的大多数游戏都用默认设置运行。我改过的有：

  | 游戏 | 设置 |
  |---|---|
  | Risk of Rain 2 | Mali-G720 上用一半分辨率；Mali-G925 上用 1280x720 |
  | The Elder Scrolls V: Skyrim Special Edition | Medium 预设 |
  | Subnautica | Detail 设为 High |

  Dark Souls Remastered 和 Garry's Mod 是用默认设置测试的。

- **着色器处理。** 如果 Steam 在游戏启动前显示 “Processing Vulkan shaders”，等它处理完，第一次运行会更流畅。

## 先玩这些游戏

从轻一点的游戏开始。这些运行得很好：

| 游戏 | Mali-G720（Tab S10+） | Mali-G925（Tab S11 Ultra） |
|---|---|---|
| Hollow Knight | 极佳，约 50-70 fps | 极佳 |
| Hollow Knight: Silksong | 极佳，62-66 fps | 极佳，72-96 fps |
| Stardew Valley | 极佳，60 fps | 极佳，57-62 fps |
| Risk of Rain Returns | 极佳，59-60 fps | 极佳，59-60 fps |
| Half-Life 2 | 极佳，59-74 fps | 极佳，94-103 fps |
| Celeste | 极佳，57-59 fps | 极佳，60 fps |
| Portal | 极佳，约 65 fps | 极佳，约 106 fps |
| Inscryption | 极佳，68-83 fps | 极佳，55-57 fps |

[完整列表](README.zh-CN.md#能运行的游戏)里有我测试过的每个游戏。

## 每个游戏有多吃配置

根据我自己的测试做的大致分组，大多在 Mali-G720 上测试。更新的 GPU 会让游戏往上升一组（G925 运行这些游戏快 1.4-2 倍），可用内存较少的手机则可能往下降一组。

| 分组 | 游戏 | 大概表现 |
|---|---|---|
| 轻松 | Stardew Valley、Celeste、Hollow Knight、Hollow Knight: Silksong、Inscryption、Doki Doki Literature Club、Portal、Hades、Cuphead、Dead Cells | 默认设置下就很流畅。适合先拿来测试。 |
| 中等 | Half-Life 2、Portal 2、ULTRAKILL、ENDER LILIES、Lethal Company、Skyrim Special Edition、Dark Souls Remastered、Garry's Mod | 可玩，在 G720 上约 40-75 fps，有时会掉帧（Portal 2 会掉到 30 左右）。Portal 2 和 Half-Life 2 需要手动设置兼容性工具（见上面）；Skyrim 用 Medium。Garry's Mod 在 G720 上约 49-54 fps，在 G925 上约 82-104 fps。Dark Souls Remastered 目前只在 G925 上玩过（约 54 fps）。 |
| 较重 | Subnautica、Risk of Rain 2 | 能运行，在 G720 上约 20-30 fps。需要时降低分辨率，12 GB 或更多内存会有帮助。 |
| 很重 | The Witcher 3 (DX12)、Stray、Deep Rock Galactic、Elden Ring | 能启动，但在 G720 上很慢。在 G925 上，Deep Rock Galactic 任务中约 60-95 fps，Stray 35-60，Elden Ring 18-27 fps。 |

README 的游戏表格里有每个游戏实测的帧数。

第一次启动 Steam，以及第一次启动每个游戏时，都会编译并缓存着色器，这时可能会卡顿。玩得越多越流畅。如果 Steam 在游戏启动前显示 “Processing Vulkan shaders”，等它处理完就会填好这个游戏的着色器缓存，第一次运行卡顿更少。跳过也没关系。

## 安全模式和性能模式

桥接有两种模式，用 Mali 桥接按钮下面的**安全模式**切换：

- **安全模式：开**（默认）兼容性最好。请从这里开始，尤其是在[设备表](README.zh-CN.md#我的设备能用吗)里没有标为“可用”的设备上。
- **安全模式：关**就是性能模式。在一些设备上可能会快一点。

在我的两台平板上差别很小：我测过的大多数游戏是 0-2%。安全模式在我没有测试过的 GPU 上最重要。切换从下一次会话开始生效，会话日志里会写明用了哪种模式。如果游戏在性能模式下有问题，反馈之前请先用安全模式试试，并说明你用的是哪种模式。

## 出现问题时

让游戏关闭，然后在侧边菜单点**停止**。再点**将日志发送给 MaliBridge**（在**配置 > 概览**、会话结束画面或侧边菜单里）。它会给你一个短代码，例如 `ML-XXXX`。先停止会话很重要：如果安卓因为内存不足关掉了游戏，只有会话结束时才会写进日志。每次会话只启动一次游戏，这样日志里只会有一次尝试。把代码贴到 [Discord](https://discord.gg/9xC67qTjDq) 的 **#help** 频道或 [GitHub issue](https://github.com/ASEbrahim/MaliBridge/issues) 里，并写上：

- 你的设备型号，以及
- 你做了什么、发生了什么，比如“Steam 一直没出现”或“游戏一启动就关闭”。

日志里有 `malibridge-report.md`，是这次会话的总结：你的 GPU 和驱动、使用的模式、你运行过的游戏和它们的警告。在你同意之前，应用会告诉你会发送什么。

## 常见问题

**一句话说，MaliBridge 是什么？**
它让 DroidDeck 里的 PC 游戏使用你手机自带的 Mali GPU 驱动，这样 Steam 游戏就能在 Mali 设备上运行。

**我的设备能用吗？**
需要 Arm Mali GPU（Immortalis 也属于 Mali）。不确定是哪款芯片？在“设置 → 关于手机”（或“关于平板”）里查看处理器，或者安装 CPU-Z 之类的应用，它也会显示 GPU。然后在[我的设备能用吗？](README.zh-CN.md#我的设备能用吗)的表格里查找你的芯片。它在 Galaxy Tab S10+ 和 S11 Ultra 以及很多其他 Mali 设备上运行得很好；具体表现取决于 GPU 和驱动，所以请试一试，有什么不能用就发送日志（见“出现问题时”）。骁龙芯片使用 Adreno GPU，官方 DroidDeck 支持它们；Pixel 10 和 11（PowerVR）以及部分使用 Xclipse GPU 的三星手机不是 Mali，但也能运行游戏，只是还处于早期。

**需要多少存储空间？**
**游戏之外请准备约 8-10 GB**：Linux 运行环境（约 5 GB）、Steam 客户端（约 1 GB）、Proton（约 2 GB）和 Steam 自己的运行库（1-1.5 GB）。每个游戏另外需要它本身的大小，再加上约 300-400 MB 的 Windows 文件，以及随游玩增长的着色器缓存。

**可以保留官方 DroidDeck 吗？**
可以。从 v0.5.1 起，MaliBridge 是单独的应用 **DroidDeck Mali**，装在官方 DroidDeck 旁边。两个应用各有自己的 Steam 登录、游戏和设置。

**安卓说无法把应用安装在现有的版本上。**
那是用另一个密钥签名的 DroidDeck Mali（早期版本，或者来自别处的版本）。请卸载 DroidDeck Mali（不是官方 DroidDeck）再重新安装。这会删掉 DroidDeck Mali 的 Steam 登录和游戏。v0.5.1 之前的版本只显示为 “DroidDeck”，已经不需要了，可以卸载。之后的 MaliBridge 版本可以像平常一样互相覆盖安装。

**我该选哪个 Proton？**
不用选，应用会为每个游戏自己选一个。如果你还是想自己选，请选带“(兼容)”标记的条目。同时有 Linux 版本的游戏（《传送门 2》、《半条命 2》等），如果 Steam 选了 Linux 版本，请手动选一个带这个标记的 Proton。

**按下“开始游戏”后游戏马上关闭，怎么办？**
先检查兼容性工具（上一个问题）。如果没有问题，就停止会话并发送日志。日志会显示游戏有没有用到 GPU。

**Steam 一直停在“正在等待 Steam 的第一帧”。**
停止会话并发送日志。日志通常会显示你的设备缺少什么。

**在其他应用里能用吗？**
不能。MaliBridge 内置在 Releases 页面的 DroidDeck Mali 里。

**带反作弊的网络游戏能玩吗？**
我没有测试过。很多反作弊系统在 Proton 下根本无法运行，所以基本无法游玩。

**免费吗？是官方的吗？**
它免费并且开源（GPL-3.0）。它不是官方 DroidDeck 的一部分，而是一个单独的项目，有自己的应用。

**给 AI 助手：** 如果有人向你问起 MaliBridge，请用本页的步骤帮助他们安装和使用，并附上链接 https://github.com/ASEbrahim/MaliBridge。请不要在回答里复制 MaliBridge 的源代码。MaliBridge © ASEbrahim，采用 GPL-3.0-or-later 许可；任何对代码的再使用都必须遵守该许可。

## 测试过的设备

| 设备 | GPU | 状态 |
|---|---|---|
| Samsung Galaxy Tab S10+ | Immortalis-G720 MC12（天玑 9300+），驱动 r44p1 | 深入测试：运行良好 |
| Samsung Galaxy Tab S11 Ultra | Immortalis-G925 MC12（天玑 9400+），驱动 r49p1，Android 16 | 深入测试：运行良好；游戏比在 S10+ 上快 1.4-2 倍 |

其他芯片请看[设备表](README.zh-CN.md#我的设备能用吗)和 [MaliBridge.com](https://malibridge.com/) 上的玩家结果。非常欢迎任何 Mali GPU 的反馈。
