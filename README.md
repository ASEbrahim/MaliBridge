<h1 align="center">MaliBridge</h1>

<p align="center"><b>Play Steam and PC games on Android phones and tablets with a Mali GPU</b><br>
MediaTek Dimensity and Helio, Google Tensor, Xiaomi XRing, Samsung Exynos, Huawei Kirin and Unisoc chips.<br>
Mali and Immortalis GPUs from the G52 to the G1-Ultra and G2-Ultra, plus the Pixel 10's PowerVR and some Xclipse GPUs.<br>
It runs on the device's own driver, with no custom GPU driver to install.</p>

<p align="center">
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><img alt="Download" src="https://img.shields.io/badge/Download-latest%20release-2ea44f?style=for-the-badge&logo=android&logoColor=white"></a>
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><img alt="Latest version" src="https://img.shields.io/github/v/release/ASEbrahim/MaliBridge?style=for-the-badge&label=version&color=orange"></a>
  <a href="https://github.com/ASEbrahim/MaliBridge/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/ASEbrahim/MaliBridge/total?style=for-the-badge&label=downloads&color=blue"></a>
  <a href="https://discord.gg/9xC67qTjDq"><img alt="Discord" src="https://img.shields.io/badge/Discord-join-5865F2?style=for-the-badge&logo=discord&logoColor=white"></a>
  <a href="https://ko-fi.com/asebrahim"><img alt="Ko-fi" src="https://img.shields.io/badge/Ko--fi-support-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white"></a>
  <a href="https://www.patreon.com/c/ASEbrahim"><img alt="Patreon" src="https://img.shields.io/badge/Patreon-early%20access-F96854?style=for-the-badge&logo=patreon&logoColor=white"></a>
  <a href="https://buy.polar.sh/polar_cl_7KGimwrfMBmxTPXqSxih9HSe4IPfx3iVsjqaf0TJ47x"><img alt="Alipay / WeChat" src="https://img.shields.io/badge/Alipay%20%2F%20WeChat-early%20access-1677FF?style=for-the-badge&logo=alipay&logoColor=white"></a>
</p>

<p align="center">
  <a href="https://github.com/ASEbrahim/MaliBridge/releases/latest"><b>Download</b></a> ·
  <a href="INSTALL.md"><b>Install guide</b></a> ·
  <a href="#does-my-device-work"><b>Does my device work?</b></a> ·
  <a href="#games-that-run"><b>Games that run</b></a> ·
  <a href="https://malibridge.com/"><b>Player results (MaliBridge Library)</b></a> ·
  <a href="#best-settings-and-performance-tips"><b>Best settings</b></a> ·
  <a href="#getting-help"><b>Getting help</b></a> ·
  <a href="INSTALL.md#faq"><b>FAQ</b></a> ·
  <a href="README.zh-CN.md"><b>中文说明</b></a>
</p>

<table align="center">
<tr>
<td align="center" valign="top" colspan="4"><a href="https://youtu.be/8Ib5GmSTJYg"><img src="docs/img/update-058-video.jpg" alt="Video: MaliBridge v0.5.8! Cyberpunk 2077, Resident Evil 4, GTA V and more" width="800"></a><br>
<i>MaliBridge v0.5.8! Cyberpunk 2077, Resident Evil 4, GTA V and more</i><br>
<a href="https://youtu.be/8Ib5GmSTJYg">YouTube</a></td>
</tr>
<tr>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/lYsYFBfKz04"><img src="docs/img/cyberpunk-058-video.jpg" alt="Video: Cyberpunk 2077 on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>Cyberpunk 2077, day and night, Galaxy Tab S11 Ultra, 720p, ray tracing off, v0.5.8.</i><br>
<a href="https://youtu.be/lYsYFBfKz04">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/NxD13iFS3lw"><img src="docs/img/re4-058-video.jpg" alt="Video: Resident Evil 4 on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>Resident Evil 4, Galaxy Tab S11 Ultra, 720p, ray tracing off, FSR off, v0.5.8.</i><br>
<a href="https://youtu.be/NxD13iFS3lw">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/9x2eQnHzUZk"><img src="docs/img/clair-058-video.jpg" alt="Video: Clair Obscur: Expedition 33 on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>Clair Obscur: Expedition 33 (spoilers), Galaxy Tab S11 Ultra, v0.5.8.</i><br>
<a href="https://youtu.be/9x2eQnHzUZk">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/lU4PvMjWr5k"><img src="docs/img/gta-058-video.jpg" alt="Video: GTA V on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>GTA V (Legacy) police chase, Galaxy Tab S11 Ultra, v0.5.8.</i><br>
<a href="https://youtu.be/lU4PvMjWr5k">YouTube</a></td>
</tr>
<tr>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/XMgH4qHb-xc"><img src="docs/img/re8-057-video.jpg" alt="Video: Resident Evil Village on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>Resident Evil Village, Galaxy Tab S11 Ultra, 720p, settings changed during the video, v0.5.7.</i><br>
<a href="https://youtu.be/XMgH4qHb-xc">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/UC-PQ5cu5PA"><img src="docs/img/eldenring-057-video.jpg" alt="Video: Elden Ring on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>Elden Ring vs Margit, Galaxy Tab S11 Ultra, 720p High, v0.5.7.</i><br>
<a href="https://youtu.be/UC-PQ5cu5PA">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/mUKfpkeGiMo"><img src="docs/img/witcher3-057-video.jpg" alt="Video: The Witcher 3 on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>The Witcher 3 (DX12), Galaxy Tab S11 Ultra, mixed Low and High settings, v0.5.7.</i><br>
<a href="https://youtu.be/mUKfpkeGiMo">YouTube</a></td>
<td align="center" valign="top" width="25%"><a href="https://youtu.be/VB7nx8X08ZI"><img src="docs/img/liesofp-057-video.jpg" alt="Video: Lies of P on a Galaxy Tab S11 Ultra" width="400"></a><br>
<i>Lies of P vs Laxasia, Galaxy Tab S11 Ultra, 720p Low with FSR 3, v0.5.7.</i><br>
<a href="https://youtu.be/VB7nx8X08ZI">YouTube</a></td>
</tr>
</table>

<p align="center">More v0.5.8 videos: <a href="https://youtu.be/lIT5KjCVMcU">Lies of P</a> · <a href="https://youtu.be/7CCO-5GQ0p8">Sekiro</a> · <a href="https://youtu.be/G36MhxyYHv0">NieR:Automata</a> · <a href="https://youtu.be/ohic-ftMyeg">Resident Evil 3</a> · <a href="https://youtu.be/_Ds2skRPqbs">Silent Hill 2</a> · <a href="https://youtu.be/EeXuRGuZ9dI">Ghostrunner</a><br>
Older videos: <a href="https://youtu.be/DtwWIQ4TWkI">v0.5.7 Update Notes</a> · <a href="https://youtu.be/j32-ADueh7g">What is MaliBridge? (v0.5.6)</a> · <a href="https://youtu.be/5uNwzfRtVfM">Resident Evil 2</a> · <a href="https://youtu.be/RAQajpT91L8">Resident Evil 3</a> · <a href="https://youtu.be/G6H-xtBnkLE">Devil May Cry 5</a> · <a href="https://youtu.be/ByL7c7jNg3M">Stray</a> · <a href="https://www.youtube.com/watch?v=xTerCRrXkIU">TEKKEN 7</a> · <a href="https://youtu.be/nikeajHpf5s">Dark Souls III</a> · <a href="https://youtube.com/shorts/jAMXM8XYq8Y">ULTRAKILL</a> · <a href="https://youtu.be/rdEQbt02dK4">Sekiro</a><br>
<a href="https://www.youtube.com/@malibridge">More videos</a> · <a href="https://space.bilibili.com/3747573858831484">Bilibili</a></p>

<p align="center"><img src="docs/img/ingame-v058.jpg" alt="Resident Evil 3, NieR:Automata and Ghostrunner running with MaliBridge" width="900"><br>
<i>Resident Evil 3, NieR:Automata and Ghostrunner, filmed on my Galaxy Tab S11 Ultra with v0.5.8.</i></p>

<p align="center"><img src="docs/img/app-v056.jpg" alt="The MaliBridge tab and best settings in one tap in the app" width="900"><br>
<i>The MaliBridge tab and best settings in one tap, on a Galaxy Tab S10+.</i></p>

> [!IMPORTANT]
> Get DroidDeck Mali from this page's [Releases](https://github.com/ASEbrahim/MaliBridge/releases). Copies on other sites
> can be old or changed. Official [DroidDeck](https://github.com/Droid-Deck/DroidDeck) also bundles MaliBridge, since 0.7.0
> (0.8.0085 ships v0.5.6.1).

**[Join the Discord](https://discord.gg/9xC67qTjDq)**: help, news and extras.

**Current version: v0.5.8**, built on DroidDeck 0.8.0085 and their newer fixes. Older versions are on the
[Releases page](https://github.com/ASEbrahim/MaliBridge/releases).

<!-- readme2 -->
MaliBridge runs inside **DroidDeck Mali**, my build of DroidDeck, the app that runs the Steam client and PC games on Android. It's free.

**Players have run more than 1,000 games on more than 230 different phones, tablets and handhelds with it.**
That's counted from the logs they sent: games that ran for at least a minute at 15 fps or more.

Some examples from my two tablets, mostly at 720p with no upscaling:

| Game | Tab S11 Ultra (Mali-G925) | Tab S10+ (Mali-G720) |
|---|---|---|
| Resident Evil 2 | 50-60 fps | about 50 fps |
| Resident Evil 3 | 30-65 fps | about 36 fps |
| GTA V | 30-55 fps | |
| NieR:Automata | 36-58 fps | about 35 fps |
| Resident Evil Village | 30-65 fps | 20-23 fps |
| Resident Evil 4 | 23-39 fps in the castle | |
| Cyberpunk 2077 | 18-24 fps | |

See how your phone does and which settings ran best on phones like yours on
[MaliBridge.com](https://malibridge.com/), or in the app's **MaliBridge** tab.

## What's new in v0.5.8

The biggest update so far. The fps numbers are from my Galaxy Tab S11 Ultra (Mali-G925) and Tab S10+ (Mali-G720), mostly at 720p with no upscaling.

**Games that run now and didn't on v0.5.7**
- Resident Evil 4 Remake (23-39 fps in the castle), GTA V Legacy (30-55 fps) and GTA V Enhanced (devices with a lot of RAM)
- Cyberpunk 2077 (18-24 fps), Clair Obscur: Expedition 33 (20-26 fps in fights), Silent Hill 2 (15-28 fps)
- No Man's Sky (25-35 fps on planets, 40-60 in space), Dyson Sphere Program (18-37 fps) and Just Cause 2

**MLD3D, our own DirectX 12 for Mali** (still in development)
- Makes Resident Evil 4, Silent Hill 2, Lies of P and Bright Memory: Infinite work, which go black, crash or close on Mali without it
- Also used by itself in Elden Ring, Cyberpunk 2077, The Witcher 3, Resident Evil 3 and Rune Factory, and in Resident Evil 2 and Village on phones under 14 GB
- Less memory: 1.2 GB less in Lies of P, 0.8 GB less in Resident Evil 2, plus a DX12 memory limit per game

**DXVK MaliBridge, our own DirectX 8 to 11 for Mali**
- Used by itself in Overwatch 2, GTA V Legacy, Sekiro, NieR:Automata, Dark Souls III, Stray, Astroneer, Resident Evil 5 and Portal, and you can pick it for any other game
- Builds shaders ahead, keeps its shader cache across app updates and saves it for 32-bit DX9 games too (Resident Evil 5: 6-7 stutters down to 1)
- About 400 MB less memory in GTA V Legacy

**Speed**
- **Eclipse** for games held back by the CPU: Resident Evil 3 18 → 36 fps, NieR:Automata 19 → 35, Sekiro 20 → 28, Astroneer 30 → 38. Some games run worse with it, so it's a switch per game
- **Performance Plus**, now on for every game: Resident Evil 2 30-35 → 50-60 fps, NieR:Automata +23%, Resident Evil 3 +15-20%
- Dark Souls III about 23% faster, Black Ops III 8% faster, Elden Ring faster on the Mali-G925

**Fewer stutters**
- **Shader packs for 19 games** come with the app: Resident Evil 3 and 4, Cyberpunk 2077, Silent Hill 2, The Witcher 3, Clair Obscur, GTA V, Elden Ring, Dark Souls III, Sekiro, NieR:Automata, Stray, Skyrim SE, Overwatch 2, Hollow Knight, Silksong, Dyson Sphere Program, Astroneer and Portal
- Elden Ring compiles about 98% less on the first launch, Resident Evil 3 went from 17 stutters to none
- **Record shaders** makes your own shader pack for any DX9 to DX12 game while you play

**Less memory**
- Lighter textures by themselves under 12.5 GB of RAM, and Steam's browser and Rockstar's Social Club no longer sit on gigabytes
- Elden Ring isn't closed by Android after 2 minutes on 11-12 GB tablets anymore

**App, Steam and controls**
- Copy games from phone storage into the app, pick our DXVK, MLD3D and FEX per game in **Components**, and an experimental UE5 unlock
- Combo button, tap and drag to fire, per-game control layouts with import and export, L3 and R3, DualSense vibration strength
- Steam shows on Huawei Maleoon and older Kirin phones now, Steam offline mode, memory card downloads, smooth 30/40/60 fps limits on 120 Hz screens
- Built on DroidDeck 0.8.0085 with over 200 of their changes

**Fixes:** a freeze at start that could hit any game, Resident Evil 2 and 3 black in DirectX 12, The Witcher 3's gray water, Resident Evil Village's garden flicker, "Rockstar Service failed to start" in GTA, far fewer Forza Horizon 4 crashes and about 60 more. Every single one is in the list below.

<!-- whats-new-058 -->
<details>
<summary><b>Everything new in v0.5.8</b></summary>

These are new, and not all of them are confirmed on players' phones yet.

The fps numbers are from my Galaxy Tab S11 Ultra (Mali-G925, 16 GB) and Tab S10+ (Mali-G720, 12 GB), mostly at 720p with no upscaling. Yours can be different.

**Games that didn't work at all on 0.5.7**
- Resident Evil 4 Remake · 23-39 fps in the castle on the Mali-G925. Outdoor areas are heavier.
- GTA V · 30-55 fps on the G925 depending on where you are, and stable.
- GTA V Enhanced (DX12) · not far behind, but only on devices with a lot of RAM.
- Cyberpunk 2077 · 18-24 fps on the G925.
- Clair Obscur: Expedition 33 · 20-26 fps in fights on the G925. Still heavy.
- Silent Hill 2 · 15-28 fps on the G925 depending on where you are.
- No Man's Sky · 25-35 fps on planets and 40-60 in space on the G720.
- Dyson Sphere Program · 18-37 fps on the G720.
- Just Cause 2 · gets past "Updating executable" and plays.

**Big improvements**
- A freeze at start that could hit any game is fixed. The game sat on a black screen forever ("still starting"). It was in logs from 21 of your uploads, and it's fixed in every FEX MaliBridge ships.
- **Eclipse** is a new option on every game's page for CPU-bound games. Resident Evil 3 went from about 18 to 36 fps on the Tab S10+, Sekiro from about 20 to 28, NieR:Automata from 19 to 35 on Eclipse Max, and Astroneer is 24% faster on an 11 GB Mali-G720 tablet. It doesn't help every game. Some run better with it and some run worse, so try it per game. It also makes the phone hotter (Max a lot). It turns on by itself for RE3 and Sekiro on Dimensity 9300 and 8400 phones, for Astroneer on those too, and for NieR:Automata and Dark Souls III on the Dimensity 9400 class as well.
- **Dark Souls III** is about 23% faster on the G925 with the FEX fix and Eclipse together, and both are on by themselves there.
- **Performance Plus** is on for every game from the first start, and turns itself off for a game that has trouble with it. Resident Evil 2 went from about 30-35 to 50-60 fps on the G925, RE3 is 15-20% and NieR 23% faster on the G720, and Resident Evil Village doesn't repeat frames anymore (about 31 fps on the G925).
- **Elden Ring** is faster on the G925. On 11-12 GB Mali-G720 tablets Android doesn't close it about 2 minutes in anymore, it doesn't crash after a few teleports, and it runs smoother after loads and teleports (it uses a bit more storage while you play). Its shader recording no longer stops at a fixed limit, the limit follows your free storage.
- **Far fewer shader stutters on first launch**, from shader packs for 19 games that come with the app:
  - Mali-G925: Resident Evil 4, Cyberpunk 2077, Silent Hill 2, The Witcher 3 (DX12), Dark Souls III, NieR:Automata and Stray.
  - Mali-G720: Elden Ring, Skyrim SE, Dyson Sphere Program, Hollow Knight and Silksong.
  - Both: Resident Evil 3 and Clair Obscur.
  - More Mali GPUs: GTA V, Overwatch 2, Sekiro, Astroneer and Portal.
  - Elden Ring on the G720 compiles about 98% less, Skyrim SE's first minute goes from 5.3 s of compiling to 0.5 s, Resident Evil 3 (DX11, G720) from 17 stutters to none, Portal from 3 to none.
  - Dyson Sphere Program and Astroneer get theirs even if Steam was already running, and the packs now install whenever there's room for them (before only with 2 GB free).
- **Record shaders** (experimental, every game's page, DX9 to DX12) builds a shader pack while you play, so the next launch stutters less.
- **DX9**: MaliBridge's DXVK saves its shader cache for 32-bit DX9 games too (pick it in **Components**). In Resident Evil 5 the stutters went from 6-7 to 1 from the second start.
- **Memory**: Lies of P uses about 1.2 GB less with MLD3D. Phones under 12.5 GB switch heavy textures to lighter ones by themselves (about 1.2 GB less on 8 GB phones, can look a bit softer), DX12 games on phones under 12.5 GB give memory back while they run, Hollow Knight and Silksong use about 75% less texture memory on phones under 9 GB, Resident Evil 2 (DX12) uses about 0.8 GB less under 14 GB, and memory saving works again.
- Steam's own browser should no longer eat gigabytes of memory on phones with less RAM.
- GTA V: Rockstar's Social Club doesn't sit on gigabytes of memory while you play, for Legacy and Enhanced. Memory a launcher used is given back when it closes.
- 30 fps limits are even again (0.5.7 made them uneven in some games).
- Steam's frame limits (30/40/60) don't judder anymore on 120 Hz screens.
- The Witcher 3 is about 29 fps in White Orchard on the G925 with my graphics settings. Ghostrunner got Mali fixes that make it faster on the G925.
- Resident Evil 3 starts faster from the second launch, and on the Mali-G720 it uses the settings that ran best on my Tab S10+ by itself. Resident Evil Village streams its textures more smoothly on phones under 14 GB.
- Black Ops III runs about 8% faster, and Mali-G68 phones (like the Galaxy A35) should be faster in GPU-bound games.

**MLD3D, our own DirectX 12**
- MLD3D is out and still in development. It's made for Mali.
- It makes games work: Resident Evil 4, Silent Hill 2, Lies of P and Bright Memory: Infinite go black, crash or close on Mali without it.
- These games use it by themselves: those four, Elden Ring, Cyberpunk 2077, The Witcher 3, Resident Evil 3 and Rune Factory, plus Resident Evil 2 and Village on phones under 14 GB.
- It makes Performance Plus work in DX12 games.
- Less memory: Lies of P uses about 1.2 GB less, Resident Evil 2 about 0.8 GB less, and games give memory back while they run on phones under 12.5 GB. There's a DX12 memory limit per game too.
- Less CPU work in Elden Ring and Cyberpunk 2077, and Resident Evil Village streams its textures more smoothly on phones under 14 GB.
- I tested it on my two tablets only. For other DX12 games pick it in **Components**, try it and send logs. MaliBridge's DXVK and FEX can be picked for any game there too.

**DXVK MaliBridge, our own DirectX 8 to 11**
- Our own build of DXVK 3.2, made for Mali. In v0.5.7 only Overwatch 2 used it.
- These games use it by themselves now: Overwatch 2, GTA V Legacy, Sekiro, NieR:Automata, Dark Souls III, Stray, Astroneer, Resident Evil 5 and Portal.
- It builds a game's shaders before you need them, so you get fewer stutters on the first visit. It can load our shader packs for those games.
- Its shader cache survives app updates, so games don't start from zero after every update.
- It saves the cache for 32-bit DX9 games too. In Resident Evil 5 the stutters went from 6-7 to 1 from the second start.
- GTA V Legacy uses about 400 MB less memory with it.
- Silent Hill 2 keeps its lighting and shadows with part of it. Without it the picture is pale and flat.
- The fps is about the same as with the DXVK that comes with Proton. What you gain is fewer stutters and less memory.
- You can pick it for any DirectX 8 to 11 game in **Components**. Try it against the other DXVK builds and post your results, I'd love to see the comparisons.

**Fixes**
- Resident Evil 3 and 2 in DX12 aren't black anymore on the Mali-G925. RE3 is about 53 fps standing in the safe room.
- The Witcher 3: no more gray water and 40 s freeze on the G925. Stray: no more dark-blue picture.
- Resident Evil Village's garden flicker is gone on every Mali.
- Overwatch 2 doesn't get stuck on later starts, keeps its shader cache between launches, and comes with a bigger shader pack from your logs.
- Forza Horizon 4 should crash a lot less on G925 phones, and a shader that crashes the driver no longer takes the whole game down.
- Black Ops III starts by itself (it asks once to get DroidDeck-Proton 11-14.1, the only one it shows frames on) and Steam's background game recording is off for it. If your Wine sync is on wineserver, the game page tells you and puts it back with one tap.
- Batman: Arkham Asylum and Arkham Origins: Steam's background recording is off for them too.
- GTA IV, GTA V and other Rockstar games don't fail with "Rockstar Service failed to start" anymore.
- Just Cause 2 gets past "Updating executable", and Mafia II should too.
- Stardew Valley and other .NET games no longer hang on the Steam logo on some FEX presets.
- Resident Evil 2's sound crackles should be gone, game sound gets priority while the game is in front.
- Resident Evil 2 and Village should stop crashing on Mali-G615 phones.
- The Witcher 3: the controller shouldn't keep rumbling anymore. KOTOR 1 and 2: the camera shouldn't spin when you don't touch the stick. GTA V with touch controls: you shouldn't get stuck shooting.
- Torchlight II and other games installed from GOG should run faster, they kept their installer's slow settings.
- Older games with an old OpenSSL version should stop crashing at start.
- Drunken Goddess Reflux and some other Unreal Engine 5 games should stop crashing at start.
- Islands and Trains and other games that make a huge number of graphics objects should hold on longer before the driver gives up.
- Steam's menus should stop crashing on the Pixel 10 (PowerVR).
- Games that close normally no longer say Wine crashed.
- Games that look for NVIDIA's libraries should stop closing at start, and switching a game to another Proton should no longer break it.
- Games with a big shader cache stop recompiling after every restart, and shader packs aren't rebuilt on every launch anymore.
- Games that couldn't see the network on some phones should connect now.
- Games should see your real time zone, and game sound pauses when the session is paused.
- Picture-in-picture doesn't cap games at 30 fps anymore.
- Fire Emblem: Three Houses (recomp) and Ryujinx should get further at start.
- Ubisoft, Rockstar, Epic and DiRT add-on packs download again.
- Tip for EA games you own on Steam (Need for Speed Heat, for example): sign in to EA once in the app under **Stores**, then they should start without the EA app.
- If Steam gets closed by the phone, a running game can keep going, and you get a notice instead of a stuck start when Steam waits on a cloud save question you can't see.
- Steam's menu shouldn't get stuck crashing and restarting, and stops crashing on some Mali-G625 phones. The Proton Experimental list keeps the last good list with a Retry button.
- Steam downloads to a memory card should work, and the Steam frame limit you pick stays.
- Older Mali phones (Android 10, like Huawei Kirin) and Huawei Maleoon phones should show Steam now.
- Android 9 phones should no longer crash when a session ends, and a GPU driver that's too old gets a clear message.
- If your phone closes the app in the background, MaliBridge tells you and takes you to the setting that stops it.

**Components**
- Picking MaliBridge's builds works now, every launch says which DXVK, VKD3D and FEX it used, and the page names MaliBridge's FEX instead of "Changed outside Components".
- You get a warning with a fix button when your pick isn't the recommended one. Deleting a package tells you which games lost their pick, .wcp files with odd names show up, an older MaliBridge VKD3D pick moves to the new one, and a DXVK too new for your GPU should tell you why the game closed. A game's own pick is put back to normal when it quits, so it doesn't reach your other games.

**App and controls**
- Copy a game from phone storage into the app, with progress, cancel and resume.
- New per-game settings: Eclipse, DX12 memory limit, Texture compression, load textures when first shown, Social Club offline for Rockstar games (off by default, it turns off Rockstar's online features), Record shaders and DualSense vibration strength.
- Touch controls: a combo button (one touch button presses up to 4 buttons) and tap-and-drag to fire, per game.
- New Experimental section in Settings > Performance, with a UE5 unlock that should let some Unreal Engine 5 games get past "DirectX 12 is not supported".
- The FEX preset question is asked once and every preset says what it costs, the first-run screen says why a download waits (with Download now), and graphics notices show once with the game's name.
- A hint next to the screen resolution: 720p or 1080p runs much faster on Mali.
- The performance HUD uses less CPU, and you get a notice when memory runs low.
- Pasting text from Android into a game or launcher window (like a login field) works, and opening a long text file, like a game log, in the file manager no longer closes the app.
- Desktop mode isn't half English half Chinese anymore, and the MaliBridge tab can be hidden or moved.
- DualSense: no more "robotic" buzzing while it vibrates, and a stylus on some Xiaomi tablets isn't seen as a gamepad anymore.
- Send logs sends in pieces, retries, and keeps a copy on the phone if the upload fails.
- The start screen shows how big the Proton download is, and about 300 texts that were still in English are in Chinese and Korean now.
- Android may show a few new permissions, they're only asked when you use those features.

**From DroidDeck**
- Built on DroidDeck 0.8.0085 and their newer fixes: no more black screen after quitting a game, per-game controls with layout import/export, Steam offline mode Auto/On/Off, settings search, a scaling filter per game, open installed games in Android Files, and Chinese input is back on the Android and Steam keyboards.

</details>
<!-- /whats-new-058 -->

## Does my device work?

You need an Arm Mali GPU (Immortalis is Mali too). The Pixel 10 phones and some Samsung phones with Xclipse GPUs work as well. Find your GPU below. Not sure which chip you
have? It's under Settings → About phone (or About tablet), or in an app like CPU-Z, which shows the
GPU too.

**GPU families.** From the logs players sent (a game ran for at least a minute at 15 fps or more), the newest in December 2026:

| GPU | Chips | Devices that ran games | Examples from players |
|---|---|---|---|
| Mali-G2-Ultra | XRing O3, newest Dimensity | 3 | 120+ games; Slay the Spire 2 about 43 fps, Persona 4 Golden 60 |
| Mali-G1-Ultra | Dimensity 9500 | 25 | 190 games; Silksong about 80 fps, Hollow Knight about 65, Persona 5 Royal about 55 |
| Mali-G925 / Immortalis | Dimensity 9400, XRing O1 | 37 | 460+ games; Forza Horizon 4 about 70 fps, Silksong about 70, Left 4 Dead 2 about 45 |
| Mali-G720 / Immortalis | Dimensity 9300, 8400, 8500 | 40 | 300+ games; Hollow Knight about 57 fps, Overwatch 2 about 40, Black Ops III about 27 |
| Mali-G715 / Immortalis | Dimensity 9200, Tensor G3 and G4 (Pixel 8, 9, 10a) | 16 | 80+ games; Hades about 80 fps, Portal about 65, Portal 2 about 50 |
| Mali-G710 | Dimensity 9000, Tensor G2 (Pixel 7) | 6 | 13 games; RimWorld about 58 fps |
| Mali-G615 | Dimensity 8300, 8350, 7300, 7400 | 34 | 130+ games; Portal 2 about 54 fps, Silksong about 45, Resident Evil 2 about 30 |
| Mali-G610 | Dimensity 8000, 8100, 7200 | 17 | 48 games; Team Fortress 2 about 49 fps, Hollow Knight about 31 |
| Mali-G625 | Dimensity 7500 class | 1 | Limbus Company and Stardew Valley about 30 fps |
| Mali-G68 | Exynos 1280 and 1380, Dimensity 1080 | 11 | 25 games; Half-Life about 48 fps, Garry's Mod about 25 |
| Mali-G78 | Exynos 2100, Tensor G1 (Pixel 6), Kirin 9000 | 6 | Momodora about 52 fps, Blasphemous 2 about 21 |
| Mali-G77 | Dimensity 1200, 1300, Exynos 990 | 7 | 25 games; Hades about 65 fps, FlatOut 2 about 49 |
| Mali-G76 | Kirin 990 | 3 | Stardew Valley about 45 fps |
| Mali-G57 | Helio G99, Dimensity 6000 series, Unisoc T820 | 24 | 50+ games; The Binding of Isaac about 59 fps, Fallout: New Vegas about 36 |
| Mali-G52 | Helio G80 class | 2 | The Binding of Isaac about 54 fps, Downwell about 57 |
| PowerVR D-Series | Tensor G5 (Pixel 10 family) | 4 | 14 games; Ori and the Blind Forest about 58 fps, Resident Evil 3 about 33 |
| Samsung Xclipse 540 and 960 | Exynos 1580 and 2600 | 3 | Slay the Spire 2 about 62 fps, Hollow Knight about 56 |
| Huawei Maleoon 910 and 920 | Kirin 9000S and newer | none yet | v0.5.8 should show Steam on them now. Logs help a lot |

Mali-G71, G72 and G51 phones have tried too, but I haven't seen a game run well on them yet.

<details>
<summary><b>Devices with notes, one by one</b></summary>

What the labels mean:

- **Works**: Steam starts and games run. A player reported it, or I tested it.
- **Works, with notes**: it runs, with a limit named in the notes.

Everything except the two tablets and the rows marked "my test" comes from player reports; I haven't tested those devices myself.
If your device has the same GPU as one below, it will probably behave the same, but phone makers
ship different driver versions, so a report is still useful.

| GPU | Device (chip) | Driver | Status | Notes |
|---|---|---|---|---|
| Mali-G57 | Redmi Note 12S (Helio G96) |  | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201): Steam works first try; lighter games run (DDNet, YOMI Hustle, Space Menace, Death Road to Canada) |
| Mali-G57 | Xiaomi phone (MediaTek, G57 MC2) | r54p1 | **Works, with notes** | Left 4 Dead 2 at 17-19 fps |
| Mali-G57 | Samsung Galaxy F15 | r38p1 | **Works** | Steam opens, player confirmed |
| Mali-G68 | Samsung Galaxy A16 5G | r38p1 | **Works** | Steam opens, player confirmed |
| Mali-G57 | Samsung Galaxy A07 (Helio G99) |  | **Works** | Tap Ninja about 59 fps |
| Mali-G57 | Samsung Galaxy A17 | r54p1 | **Works** | My test: Steam's menus about 20 fps; desktop mode runs |
| Mali-G57 | Lenovo Idea Tab |  | **Works** | Brotato 50-60 fps |
| Mali-G68 | Samsung Galaxy A54 | r38p1 | **Works, with notes** | Steam opens; menus are slow |
| Mali-G68 | Samsung Galaxy A34 5G (Dimensity 1080) |  | **Works** | Star Wars Republic Commando playable, about 30 fps |
| Mali-G68 | Samsung Galaxy A35 | r38p1 | **Works** | My test: Steam reaches its sign-in screen; desktop mode runs |
| Mali-G76 | Samsung Galaxy S10+ phone (Exynos 9820) | r38p1 beta | **Works, with notes** | Steam opens and a game ran, slowly |
| Mali-G77 | Retroid Pocket 4 Pro (Dimensity 1100) | r32p1 | **Works, with notes** | Steam and Big Picture run; some screens flicker |
| Mali-G77 | Huawei Nova 7 (Kirin 985) |  | **Works, with notes** | Slay the Spire 1 and 2 run; one game says "Direct3D isn't supported" |
| Mali-G78 | Samsung Galaxy S21 | r38p0 | **Works** | Muse Dash about 53 fps |
| Mali-G610 | Xiaomi 12T (Dimensity 8100-Ultra) | r32p1 | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/issues/34#issuecomment-6570084449): Steam runs and Half-Life plays |
| Mali-G615 | POCO X6 Pro (Dimensity 8300-Ultra) |  | **Works, with notes** | [Player report](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838): Lighter games run (GTA San Andreas, Burnout Paradise about 30 fps); heavier ones 12-14 fps |
| Mali-G615 | Dimensity 8350 phone |  | **Works** | [Player report](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6322050101): Rivals of Aether about 55 fps |
| Mali-G615 | Xiaomi phone (G615 MC2) | r44p1 | **Works** | Final Fantasy Resonance about 46 fps |
| Mali-G615 | Infinix phone (G615 MC6, 11.5 GB RAM) | r44p1 | **Works, with notes** | Tekken 7 9-30 fps; the phone ran out of free memory |
| Mali-G710 | OnePlus Ace 2V (Dimensity 9000) | r32p1 | **Works, with notes** | [Player report](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6335790759): RimWorld plays for 1-2 hours; Half-Life 2 starts. Needs DXVK 1.10.3 picked by hand |
| Immortalis-G715 | Xiaomi 13T Pro (Dimensity 9200+) | r38p1 | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669): Dead Cells 39-47 fps, BALL x PIT about 35 fps, Hades about 17 fps; Steam's menus 20-25 fps |
| Immortalis-G715 | vivo X90s (Dimensity 9200+) | r38p1 | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/issues/51#issuecomment-6571868319): Steam's black screen is gone since v0.5.5; playable but a bit laggy |
| Immortalis-G715 | Pixel 8 / 8 Pro (Tensor G3) | r54 | **Works** | [Player reports](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6306332804): Cuphead 60-100 fps, Hades 30-60, Dishonored 15-25 |
| Immortalis-G715 | Pixel 9 (Tensor G4) | r54p3 | **Works, with notes** | [Player report](https://github.com/Droid-Deck/DroidDeck/pull/517#issuecomment-6220985381): Steam starts; games not confirmed yet |
| Immortalis-G720 | Samsung Galaxy Tab S10+ (Dimensity 9300+) | r44p1 | **Works** | Tested in depth |
| Immortalis-G720 | vivo X100 Pro (Dimensity 9300) |  | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19193192): Cuphead about 100 fps; Steam's menus about 15 fps with a white flash; Forza Horizon 4 closes when going into the game |
| Immortalis-G720 | realme Neo7 (Dimensity 9300+) | r44p1 | **Works** | [Player report](https://github.com/ASEbrahim/MaliBridge/issues/5): Stardew Valley about 59 fps, Balatro 55-72 fps |
| Immortalis-G720 | Xiaomi 14T Pro (Dimensity 9300+) | r44p1 | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19146763): Steam, controller and downloads work; Alan Wake 20-50 fps on Low; some graphics glitches that need a game restart |
| Mali-G720 | POCO X8 Pro (Dimensity 8500) | r49p1 | **Works, with notes** | [Player reports](https://github.com/ASEbrahim/MaliBridge/issues/9#issuecomment-6328655497): Indiana Jones and the Emperor's Tomb about 30 fps; Hob has freezes; Star Wars: KOTOR text and characters right since v0.5.6 |
| Mali-G720 | POCO X7 Pro (Dimensity 8400-Ultra) |  | **Works** | [Player report](https://github.com/ASEbrahim/MaliBridge/issues/23): Lighter games run (Stardew Valley, Rain World, Tukoni: Forest Keepers and more); [Darksiders Genesis 23-27 fps on Low](https://github.com/ASEbrahim/MaliBridge/issues/62) |
| Immortalis-G925 | Samsung Galaxy Tab S11 Ultra (Dimensity 9400) | r49p1 | **Works** | Tested in depth |
| Immortalis-G925 | vivo X200 (Dimensity 9400) |  | **Works** | [Player report](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6314012693): Euro Truck Simulator 2 about 20 fps, Goat Simulator about 35 fps |
| Mali-G925 | Xiaomi Pad 7S Pro (XRing O1) | r49p1 | **Works** | Steam runs |
| Immortalis-G925 | iQOO Z10 Turbo Plus |  | **Works, with notes** | Skyrim about 61 fps; the on-screen controller did not respond in the menu |
| Mali-G1-Ultra | Xiaomi 17T Pro (Dimensity 9500) | r54p1 | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991): 20+ games run (Hollow Knight, Hades, Dead Cells, Celeste); green-square texture artifacts in some games |
| Mali-G1-Ultra | OPPO Find X9 Pro (Dimensity 9500) | r54p1 | **Works, with notes** | [Player reports](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336): Balatro, Slay the Spire; green-square texture artifacts in some games. Megabonk about 60 fps on official DroidDeck 0.8.0's MaliBridge. Steam's menus are slow there because Steam's browser composites on the CPU; [DroidDeck moves it to the GPU on Mali-G1](https://github.com/Droid-Deck/DroidDeck/pull/4162) from its next release |
| Mali-G1-Ultra | Redmi K90 Max (Dimensity 9500) | r54p1 | **Works, with notes** | [Player report](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6330586020): Little Nightmares and II about 10 fps (corrected by the player); Reshaping Creatures 5-9 fps |
| Mali-G1-Ultra | vivo X300 (Dimensity 9500) | r54p1 | **Works, with notes** | Mad Max steady 60 fps, Hollow Knight about 60 fps; Steam menus are slow |
| Mali-G1-Ultra | Samsung Galaxy Tab S12+ | r54p1 | **Works, with notes** | Batman: Arkham Asylum runs; in one cutscene lights show through walls |
| Mali-G2-Ultra-NX | Xiaomi 18 Fold (XRing O3) | r56p0 | **Works** | [Player reports](https://github.com/ASEbrahim/MaliBridge/issues/7): Self-test 13/13, Steam, Brotato about 77 fps |
| Mali-G2-Ultra-NX | Xiaomi Pad 9 Pro Max (XRing O3) |  | **Works** | [Player report](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19136786): Human Fall Flat works, Portal 2 40-50 fps at 1080p; Titanfall 2 does not start yet |
| Xclipse 530 | Samsung Galaxy A55 |  | **Works, with notes** | [Player report](https://github.com/ASEbrahim/MaliBridge/issues/27): Steam starts; games not confirmed yet |
| PowerVR DXT-48-1536 | Google Pixel 10 Pro XL (Tensor G5) |  | **Works, with notes** | My test: Steam runs; Resident Evil 3 shows the right picture since v0.5.6 but still stutters a bit |

</details>

Device not listed, or something doesn't work? Tap **Send logs to MaliBridge** in the app and post the code in the [Discord](https://discord.gg/9xC67qTjDq).

All devices with players' results are on [MaliBridge.com](https://malibridge.com/).
Reports from devices that aren't there yet help the most.

**Not Mali:** Snapdragon chips have Adreno GPUs (use the official DroidDeck). Samsung's newer Exynos
chips have Xclipse GPUs, and some of those phones work (the Galaxy A55 is in the table). On Samsung
phones updated to Android 17 (One UI 9), Steam used to stay on its loading screen; since v0.5.5.3 it
reaches its sign-in screen in my tests on a Galaxy S26 FE (Android 17) and a Galaxy A56.

On a device that isn't in the table, how well it runs depends on the GPU and its driver.
Logs from your device help a lot (see [Getting help](#getting-help)).

## Quick start

1. Check your chip in the tables above.
2. Download `DroidDeck-MaliBridge-....apk` from the [latest release](https://github.com/ASEbrahim/MaliBridge/releases/latest) and install it. It shows up as **DroidDeck Mali**, next to the official DroidDeck if you have it.
3. Open DroidDeck Mali (the **Mali bridge** is on by default; check **Setup** if unsure), start a **Steam** session and sign in.
4. Start a game. The app picks a working DroidDeck-Proton by itself, so there is nothing to switch.
5. Want the settings that ran best on a device like yours? Open the game in the **MaliBridge** tab and tap **Apply settings**. You can undo it any time.

The [install guide](INSTALL.md) has every step, what you need (Android version, RAM, storage), the
settings to check, and which games to try first.

**Support me on [Ko-fi](https://ko-fi.com/asebrahim), or get early access (supporter builds before the public release) on [Patreon](https://www.patreon.com/c/ASEbrahim) or [Alipay / WeChat](https://buy.polar.sh/polar_cl_7KGimwrfMBmxTPXqSxih9HSe4IPfx3iVsjqaf0TJ47x).** Come say hi on [Discord](https://discord.gg/9xC67qTjDq), and see it running on [YouTube](https://www.youtube.com/@malibridge) and [Bilibili](https://space.bilibili.com/3747573858831484).

<a id="status"></a>
## Games that run

These are the games I've played on my two tablets, a Galaxy Tab S10+ (Mali-G720) and a Galaxy
Tab S11 Ultra (Mali-G925), with the settings from the [install guide](INSTALL.md#settings-to-check).
The S11 Ultra runs the same game about 1.4-2x faster. On other devices, expect results in line with
how strong the GPU is.

**Ratings**, from worst to best: barely runs, kinda playable, playable, very playable, excellent. They come from playing the games
myself where I did, and from the frame rate otherwise: from about 18 fps kinda playable, 25 playable, 33 very playable and 55 excellent.

### Big games

| Game | Mali-G720 (Tab S10+) | Mali-G925 (Tab S11 Ultra) |
|---|---|---|
| Resident Evil 4 (2023) | **Not rated yet** | **Kinda playable**, 23-39 fps in the castle and 33 in the shooting gallery; outdoor areas are heavier (see known issues) |
| GTA V Legacy (DX11) | **Not rated yet** | **Very playable**, 30-55 fps depending on where you are, stable |
| GTA V Enhanced (DX12) | **Playable**, about 31-32 fps in Story mode with my settings; it needs a lot of RAM | **Very playable**, but only on devices with a lot of RAM; not far behind Legacy |
| Cyberpunk 2077 | **Not rated yet** | **Kinda playable**, about 18-24 fps in the day and 18-21 at night in my v0.5.8 video (720p, dynamic resolution, ray tracing off) |
| Clair Obscur: Expedition 33 | **Not rated yet** | **Kinda playable**, about 20-26 fps in fights; still heavy |
| Silent Hill 2 (2024) | **Not rated yet** | **Barely runs**, 15-28 fps depending on where you are |
| Resident Evil 2 | **Very playable**, median 50 fps in play, slowest 10% about 29 | **Excellent**, median 62 fps in play (slowest 10% about 53); with Performance Plus (on by itself since v0.5.8) it went from about 30-35 to 50-60 fps in the station, and DirectX 12 shows the picture |
| Resident Evil 3 | **Very playable**, about 36 fps with Eclipse, which turns on by itself on this tablet (about 18 without, v0.5.8) | **Excellent**, 30-60 fps at native 720p, not locked; the flickering boxes are fixed in v0.5.6. DirectX 12 shows the picture since v0.5.8, about 53 fps standing in the safe room |
| Resident Evil Village | **Playable**, about 20-23 fps in the castle garden; no flicker since v0.5.7 | **Very playable**, 30-65 fps depending on where you are, about 33-35 in the castle garden; dark blotches can still show (see known issues) |
| Resident Evil 7 | not tested | **Excellent**, median 57 fps over 9 minutes of play (slowest 10% about 47) |
| NieR:Automata | **Very playable**, about 35 fps on Eclipse Max (about 19 without, v0.5.8); the tablet gets hot | **Excellent**, median 58 fps over 11 minutes of play, with drops to the high 20s |
| Elden Ring (DX12, offline) | **Barely runs**, about 13-15 fps in Limgrave; since v0.5.8 Android doesn't close it about 2 minutes in, and it doesn't crash after a few teleports | **Kinda playable**, about 25 fps fighting Margit; it runs without the flicker, freezes and repeated frames it had before v0.5.7 (a few spots still can, see known issues), and it's faster since v0.5.8 |
| Sekiro: Shadows Die Twice | **Kinda playable**, about 28 fps with Eclipse, which turns on by itself on this tablet (about 20 without, v0.5.8) | **Very playable**, 30-38 fps in my v0.5.8 video |
| Dark Souls III | **Barely runs**, 20-21 fps standing still and lower while moving, with short freezes (being looked into) | **Playable**, about 27-31 fps since v0.5.8 (FEX fix and Eclipse, both on by themselves); short freezes while moving (known issue) |
| The Witcher 3 (DX12) | **Barely runs**, long GPU stalls while loading | **Playable**, about 28-30 fps (about 29 in White Orchard with my settings); it no longer freezes in the cutscene before the menu (v0.5.6), and no more gray water or 40 s freeze since v0.5.8 |
| Lies of P | not tested | **Kinda playable**, about 24 fps on average (720p; upscaling makes little difference); the black screen while loading in DirectX 12 should be gone since v0.5.7, and it uses about 1.2 GB less memory with MLD3D (v0.5.8) |
| Overwatch 2 | **Very playable**, about 40-60 fps, sometimes higher, with FSR 1.1 at 100% sharpness (see known issues) | not tested |
| Forza Horizon 4 | **Excellent**, about 60 fps in players' logs | **Excellent**, about 70 fps in players' logs; it can still crash |
| Call of Duty: Black Ops III | **Playable**, about 27 fps in players' logs; it starts by itself since v0.5.8 | not tested |
| Devil May Cry 5 | not tested | **Very playable**, median 45 fps over 7 minutes of play; the flickering building is fixed in v0.5.6 |
| Monster Hunter Rise | not tested | **Playable**, about 30 fps in players' logs |
| No Man's Sky | **Playable**, 25-35 fps on planets, 40-60 in space; it gets into the game since v0.5.8 | **Not rated yet** |
| Dyson Sphere Program | **Playable**, 18-37 fps depending on how big your factory is; runs since v0.5.8 | not tested |
| The Elder Scrolls V: Skyrim Special Edition | **Excellent**, about 60 fps (its cap) on Medium; smooth in third person, some stutter on first load | **Playable**, a steady median 30 fps in play |
| Ghostrunner | **Not rated yet** (menu only): about 13 fps on the title screen; it no longer loses the GPU in the first minutes (v0.5.7) | **Very playable**, mostly 31-40 fps in my v0.5.8 video |
| Stray | **Kinda playable**, about 20-23 fps in game (limited by the CPU) | **Very playable**, 35-60 fps depending on the area; plain colours (see known issues) |
| Deep Rock Galactic | **Kinda playable**, slow | **Very playable**, about 60 to 95 fps in missions at 720p (DirectX 12), lower in the Space Rig |
| Resident Evil 5 | **Excellent**, 55-61 fps at Chapter 1-1 (median 58.4) and close to 60 in the village crowd, at 720p with high settings | **Excellent**, 51-72 fps in Chapter 1-1 |
| Tekken 7 | not tested | **Very playable**, median 34 fps in play, slowest 10% about 29 (my own rating) |
| Sleeping Dogs: Definitive Edition | not tested | **Very playable**, about 43 fps in players' logs |
| Just Cause 2 | **Not rated yet**: it gets past "Updating executable" since v0.5.8 | not tested |

<details>
<summary><b>More games I tested</b> (43 games)</summary>

| Game | Mali-G720 (Tab S10+) | Mali-G925 (Tab S11 Ultra) |
|---|---|---|
| Cuphead | **Excellent** | **Excellent**, about 120 fps on the Inkwell Isle Two map |
| GRIS | **Excellent**, about 105 fps after Continue | **Excellent**, about 119 fps |
| Phoenix Wright: Ace Attorney Trilogy | **Excellent**, 110-160 fps in the first episode (shown at the 120 Hz display rate) | **Excellent**, about 118 fps (the 120 Hz display rate) |
| Doki Doki Literature Club | **Excellent**, title screen 91-92 fps | **Excellent**, 112-114 fps in the story |
| Balatro | **Excellent**, median 91 fps in play | **Excellent**, about 112 fps in a run |
| ULTRAKILL | **Excellent**, 55-57 fps | **Excellent**, 111-116 fps at the start of 0-1 |
| Hades | **Excellent** | **Excellent**, 110-128 fps in the House of Hades |
| Hollow Knight | **Excellent**, about 50-70 fps in play | **Excellent**, 110+ fps (player report) |
| Dead Cells | **Excellent** | **Excellent**, 110-120 fps in the Prisoners' Quarters |
| A Dance of Fire and Ice | **Not rated yet** (menu only): 45-52 fps on the title scene | **Excellent**, about 106-113 fps; no input delay noticed with a Bluetooth PS5 controller |
| Garry's Mod | **Very playable**, 49-54 fps on gm_construct (59 on the menu) | **Excellent**, on a plain map (median 104 fps); median 82 fps on the Golden City Sandbox map, lowest 34 |
| Half-Life 2 | **Excellent**, 59-74 fps in the opening chapter | **Excellent**, 94-103 fps in the opening chapter; about 110 fps at Water Hazard |
| Portal | **Excellent**, median 65 fps in play | **Excellent**, median 106 fps in play (about 65 looking through a portal); one short pause when the first portal opened |
| Hollow Knight: Silksong | **Excellent**, a steady 62-66 fps in play | **Excellent**, 72-96 fps |
| Celeste | **Excellent**, 57-59 fps | **Excellent**, 60 fps (its cap) in play |
| Don't Starve Together | **Excellent**, 60 fps (its cap) in a new world | **Excellent**, 60 fps |
| ENDER LILIES | **Very playable**, 42-44 fps | **Excellent**, 59-61 fps (its cap) in the first area; plain colours, as in Stray |
| Helltaker | **Excellent**, 60 fps (its cap) in play | **Excellent**, about 59 fps, works perfectly |
| Stick Fight: The Game | **Playable**, a flat 30 fps in a local lobby | **Excellent**, 59-60 fps (its cap) |
| Risk of Rain Returns | **Excellent**, 59-60 fps in play including a boss fight | **Excellent**, 59-60 fps on the title screen and in play |
| Stardew Valley | **Excellent**, 60 fps (its cap) in play on the farm | **Excellent**, 57-62 fps |
| Inscryption | **Excellent**, 68-83 fps | **Excellent**, 55-57 fps at the first card table, with dips to about 20 |
| Dark Souls Remastered | **Not rated yet** (menu only): 60 fps (its cap) on the title and main menu | **Very playable**, 10 minutes of play at a median of 53.7 fps, lowest 43.9, 60 fps (its cap) while the tablet is cool; cutscenes correct |
| Dark Souls II: Scholar of the First Sin | not tested | **Not rated yet** (menu only): about 60 fps on the title; the app picks Proton Experimental for it by itself |
| SOMA | not tested | **Very playable**, median 49 fps in play |
| Mirror's Edge | not tested | **Excellent**, median 60 fps in play, slowest 10% about 35 |
| Call of Duty: World at War | not tested | **Very playable**, a steady median 51 fps in play |
| Amnesia: The Bunker | not tested | **Very playable**, a steady median 51 fps over 24 minutes of play |
| Portal 2 | **Very playable**, about 45-50 fps in play with drops to around 30 | **Not rated yet** (menu only): 115 fps in the menu |
| Muck | **Very playable**, 49-57 fps walking on the island | **Very playable**, 45-48 fps on the island |
| Neon White | not tested | **Very playable**, a steady median 42 fps in play |
| R.E.P.O. | **Not rated yet** (menu only): about 42 fps on the main menu after a 50 s warm-up | **Very playable**, about 40 fps in single player |
| Outlast | **Very playable**, 29-44 fps walking at the asylum gate (median 38) | **Playable**, median 31 fps in play |
| Resident Evil (HD Remaster) | not tested | **Playable**, a steady 30 fps in play |
| Outer Wilds | **Barely runs**, about 10 fps in game (73 on the title): the tablet runs short of memory (12 GB, heavy swapping) | **Playable**, 35-45 fps on the starting planet, about 75-80 in space, high 20s on Brittle Hollow, about 17 looking at the black hole with the GPU half idle; CPU-bound |
| Risk of Rain 2 | **Kinda playable**, at half resolution: 18-30 fps through a boss fight with crowds and effects (15-23 fps at 1280x720) | **Very playable**, 30-43 fps at 1280x720; 20-28 fps in a crowded boss fight, measured while screen recording |
| The Forest | **Kinda playable**, 21-25 fps walking out of the plane on Medium; one start with Steam in offline mode crashed, the online start was fine | **Very playable**, 30-45 fps at quarter, half and full resolution alike; CPU-bound, so resolution makes no difference. Crashed once on its very first launch, not since |
| Subnautica | **Kinda playable**, 20-24 fps with Detail set to High | **Very playable**, 28-40 fps in play (while thermally throttled), 81 fps on the menu |
| Poppy Playtime (Chapter 1) | **Not rated yet** (menu only): 62-64 fps on the Chapter 1 main menu | **Playable**, 28-32 fps in the factory lobby; plain colours, as in Stray |
| Lethal Company | **Very playable**, 43-45 fps | **Kinda playable**, about 25 fps on the ship with drops (lower than the S10+; being rechecked) |
| Deadlock | not tested | **Kinda playable**, median 23 fps in play |
| Bright Memory: Infinite | **Playable**, about 25-29 fps in DirectX 11; the DirectX 12 mode closes when the level loads | **Playable**, median 32 fps in play; DirectX 12 runs too, 30-40 fps in the first fight (FSR works) |
| ASTRONEER | **Very playable**, about 38 fps with Eclipse on an 11 GB tablet (about 30 without, v0.5.8) | **Kinda playable**, renders correctly (no white screen); about 20 fps on all-Low settings, about 17 on Ultra; CPU-bound; plain colours |

</details>

Game results and settings are shared in the [Discord](https://discord.gg/9xC67qTjDq) and on
[MaliBridge.com](https://malibridge.com/).

<details>
<summary>How these numbers were measured</summary>

Rows that say "median ... in play" are from my own sessions in November 2026 with builds from v0.5.5
to v0.5.7: the median over the whole play, with menus and loading left out, the same way the
[MaliBridge Library](https://malibridge.com/) shows them. Resident Evil 5 on the G925, Resident Evil 3,
Stray on the G925 and The Witcher 3 are from my own play with v0.5.6 builds. The other rows are older,
from v0.4 to v0.5.5 in October 2026, measured from the game's own frame counter or the screen's frame
times, and I haven't run them again yet. Resident Evil Village, Deep Rock Galactic, Lies of P, Elden Ring,
Overwatch 2, Ghostrunner on the G720, Stray on the G720 and Bright Memory's G720 and DirectX 12 numbers are from
my own play and tests with v0.5.7 builds in late November 2026. Notes that say v0.5.8 are from my own tests with v0.5.8
builds in December 2026, at 720p with no upscaling and the settings a new install gets unless the row says otherwise.
"In my v0.5.8 video" numbers are read from the tablet's own counter in that video, with the settings shown there.

</details>

**Player reports.** Games other players got running on their devices. The fps
are their own readings. They're grouped by GPU, strongest first: open a group to see its games. Players also sent logs from The Witcher, The Witcher 3 and Graveyard Keeper.

<details>
<summary><b>Mali-G1-Ultra (Dimensity 9500): Xiaomi 17T Pro, Redmi K90 Max and others</b> (33 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Hades | Xiaomi 17T Pro (Dimensity 9500) | [100-120 fps in DirectX mode, 45-55 in Vulkan mode; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Cuphead | Xiaomi 17T Pro (Dimensity 9500) | [80+ fps; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Dead Cells | Xiaomi 17T Pro (Dimensity 9500) | [80+ fps, no graphics problems](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Hades II | Xiaomi 17T Pro (Dimensity 9500) | [80-110 fps; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| 20 Minutes Till Dawn | Xiaomi 17T Pro (Dimensity 9500) | [60+ fps, drops with many enemies](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Celeste | Xiaomi 17T Pro (Dimensity 9500) | [stable 60 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Hollow Knight | Xiaomi 17T Pro (Dimensity 9500) | [60-80 fps; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Hollow Knight: Silksong | Xiaomi 17T Pro (Dimensity 9500) | [60-75 fps in game, 100 on the menu; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Persona 4 Golden | Dimensity 9500 phone (G1-Ultra) | about 50 fps |
| Naruto Storm Connections | Mali-G1-Ultra tablet | about 40 fps with the 30 fps cap off |
| Far Cry 3 | OPPO phone (Dimensity 9500) | about 39 fps |
| Little Nightmares | Redmi K90 Max (Dimensity 9500) | [about 10 fps (the player first said 60, then corrected it)](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6330586020) |
| Little Nightmares II | Redmi K90 Max (Dimensity 9500) | [about 10 fps (the player first said 60, then corrected it)](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6330586020) |
| Mad Max | vivo X300 (Dimensity 9500) | steady 60 fps |
| Slay the Spire | Dimensity 9500 phone (G1-Ultra) | [60-70 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Balatro | Dimensity 9500 phone (G1-Ultra) | [about 55 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Megabonk | Xiaomi 17T Pro (Dimensity 9500) | [50-60 fps at the start, dropping as enemies pile up](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Megabonk | OPPO Find X9 Pro (Dimensity 9500) | about 60 fps over the first 3 minutes (official DroidDeck 0.8.0); with Steam's frame limit at 45, 88% of frames arrive on an even rhythm, against 41% uncapped at 120 Hz |
| Portal | Xiaomi 17T Pro (Dimensity 9500) | [50-115 fps, with spikes](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Chants of Sennaar | Xiaomi 17T Pro (Dimensity 9500) | [40+ fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Constance | Xiaomi 17T Pro (Dimensity 9500) | [stable 40 fps; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| ENDER LILIES | Xiaomi 17T Pro (Dimensity 9500) | [40-60 fps, some spikes when attacking](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Have a Nice Death | Xiaomi 17T Pro (Dimensity 9500) | [30-50 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Lobotomy Corporation | Dimensity 9500 phone (G1-Ultra) | [about 30 fps; green pixels in some backgrounds](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Firewatch | Xiaomi 17T Pro (Dimensity 9500) | [20-30 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Metro 2033 Redux | Xiaomi 17T Pro (Dimensity 9500) | 20-30 fps; takes minutes to load |
| Ori and the Will of the Wisps | Xiaomi 17T Pro (Dimensity 9500) | [20-30 fps on the lowest preset](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Death's Door | Xiaomi 17T Pro (Dimensity 9500) | [15-20 fps; green-square texture artifacts (being looked into)](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Library of Ruina | Dimensity 9500 phone (G1-Ultra) | [15-35 fps; green pixels in some backgrounds](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6312412336) |
| Cult of the Lamb | Xiaomi 17T Pro (Dimensity 9500) | [starts, about 10 fps at 800x600 on the lowest preset](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Cairn | Xiaomi 17T Pro (Dimensity 9500) | [8-12 fps on the lowest settings](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Sable | Xiaomi 17T Pro (Dimensity 9500) | [8-24 fps in game, 60 on the menu](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19149991) |
| Reshaping Creatures | Redmi K90 Max (Dimensity 9500) | [starts; 5-9 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6307692808) |
| Batman: Arkham Asylum GOTY | Galaxy Tab S12+ (G1-Ultra) | runs; lights show through walls in the Joker-in-the-chair cutscene (being looked into) |

Not running yet on the Xiaomi 17T Pro: Blasphemous and Dishonored stay on their loading screens,
and SOMA closes when its first load ends.

</details>

<details>
<summary><b>Mali-G2-Ultra (XRing O3): Xiaomi 18 Fold, Xiaomi Pad 9 Pro Max</b> (5 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Brotato | Xiaomi 18 Fold (XRing O3) | [about 77 fps](https://github.com/ASEbrahim/MaliBridge/issues/7) |
| Kerbal Space Program | Xiaomi phone (XRing O3) | about 42 fps |
| Portal 2 | Xiaomi Pad 9 Pro Max (XRing O3) | [40-50 fps at 1080p](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19137389) |
| Human Fall Flat | Xiaomi Pad 9 Pro Max (XRing O3) | [works](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19136786) |
| Titanfall 2 | Xiaomi M367FC (XRing O3, 12 GB) | [**Barely runs**: 57-83 fps, but Android closed it for memory after 3-5 minutes on an older version. Not checked on v0.5.6 yet](https://github.com/ASEbrahim/MaliBridge/issues/18) |

</details>

<details>
<summary><b>Immortalis-G925 (Dimensity 9400, XRing O1): vivo X200, iQOO Z10 Turbo Plus, Poco X8 Pro Max and others</b> (14 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Skyrim | iQOO Z10 Turbo Plus (G925) | about 61 fps |
| Fallout: New Vegas | Mali-G925 tablet | about 58 fps |
| Dying Light | Xiaomi XRing O1 phone (G925) | about 48 fps |
| Mirror's Edge | Xiaomi phone (G925) | about 38 fps |
| Goat Simulator | vivo X200 (G925) | about 35 fps |
| World of Warcraft | Mali-G925 tablet | 34-70 fps |
| Assassin's Creed IV Black Flag | Poco X8 Pro Max (G925) | about 33 fps |
| Final Fantasy X | Mali-G925 tablet | about 29 fps |
| Persona 5 Royal | Mali-G925 tablet | about 28 fps |
| NieR:Automata | Poco X8 Pro Max (G925) | about 28 fps |
| Euro Truck Simulator 2 | vivo X200 (G925) | [about 20 fps in play (Medium, 1600x720), smooth menus](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6314012693) |
| Tomb Raider (2013) | TECNO phone (G925) | about 20 fps |
| CarX Drift Racing Online | vivo X200 (G925) | [9-20 fps in play on the lowest settings, with stutter](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6314012693) |
| Sleeping Dogs | Mali-G925 tablet | runs |

</details>

<details>
<summary><b>Immortalis-G720 (Dimensity 9300): realme Neo7, vivo X100 Pro, Xiaomi 14T Pro</b> (6 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Cuphead | vivo X100 Pro (G720) | [about 100 fps in play](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19193192) |
| Stardew Valley | realme Neo7 (G720) | [about 59 fps](https://github.com/ASEbrahim/MaliBridge/issues/5) |
| Balatro | realme Neo7 (G720) | [55-72 fps; its missing text has since been fixed](https://github.com/ASEbrahim/MaliBridge/issues/5) |
| Slay the Spire 2 | Mali-G720 tablet | about 55 fps |
| Mafia II: Definitive Edition | Mali-G720 tablet | about 29 fps |
| Alan Wake | Xiaomi 14T Pro (G720) | [20-50 fps on Low](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19146763) |

</details>

<details>
<summary><b>Mali-G720 MC7/MC8 (Dimensity 8400/8500): POCO X7 Pro, POCO X8 Pro</b> (10 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Indiana Jones and the Emperor's Tomb | POCO X8 Pro (G720 MC8) | [about 30 fps in play with the Stability FEX preset; the Performance presets stop it with an "invalid camera matrix" error](https://github.com/ASEbrahim/MaliBridge/issues/9#issuecomment-6328655497) |
| Batman: Arkham Origins | Dimensity 8400 phone (G720) | about 29-37 fps |
| Darksiders Genesis | POCO X7 Pro (G720 MC7) | [23-27 fps on Low at 1600x720, through a boss fight full of effects](https://github.com/ASEbrahim/MaliBridge/issues/62) |
| Good Company | POCO X7 Pro (G720 MC7) | [runs; needs the PC keyboard to play](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Hob | POCO X8 Pro (G720 MC8) | [playable, with some freezes being looked into](https://github.com/ASEbrahim/MaliBridge/issues/14) |
| Japanese Rural Life Adventure | POCO X7 Pro (G720 MC7) | [works](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Rain World | POCO X7 Pro (G720 MC7) | [works](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Stardew Valley | POCO X7 Pro (G720 MC7) | [works](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Tukoni: Forest Keepers | POCO X7 Pro (G720 MC7) | [works](https://github.com/ASEbrahim/MaliBridge/issues/23) |
| Fallout: New Vegas | POCO X7 Pro (G720) | works |

</details>

<details>
<summary><b>Immortalis-G715 (Dimensity 9200+): Xiaomi 13T Pro</b> (3 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Dead Cells | Xiaomi 13T Pro (G715) | [39-47 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669) |
| BALL x PIT | Xiaomi 13T Pro (G715) | [about 35 fps, playable](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669) |
| Hades | Xiaomi 13T Pro (G715) | [about 17 fps, with stutter](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19352669) |

</details>

<details>
<summary><b>Mali-G715 (Tensor G3): Pixel 8, Pixel 8 Pro</b> (5 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Cuphead | Pixel 8 (G715) | [60-100 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6306332804) |
| Hades | Pixel 8 (G715) | [30-60 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6306332804) |
| The Elder Scrolls V: Skyrim | Pixel 8 Pro (G715) | [17-20 fps on Low, dips when fighting](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19098757) |
| Balatro | Pixel 8 Pro (G715) | [35-50 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19076725) |
| Dishonored | Pixel 8 Pro (G715) | [30 fps on the menu, 15-25 in the prologue, drops when moving](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19088953) |

</details>

<details>
<summary><b>Mali-G710 (Dimensity 9000): OnePlus Ace 2V</b> (2 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Half-Life 2 | OnePlus, Dimensity 9000 (G710) | [starts with DXVK 1.10.3 picked by hand](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6307774367) |
| RimWorld | OnePlus Ace 2V (G710) | [plays for 1-2 hours with DXVK 1.10.3](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6335790759) |

</details>

<details>
<summary><b>Mali-G78 (Exynos 2100): Galaxy S21</b> (1 game)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Muse Dash | Galaxy S21 (G78) | about 53 fps |

</details>

<details>
<summary><b>Mali-G77 (Kirin 985): Huawei Nova 7</b> (1 game)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Slay the Spire | Huawei Nova 7 (G77) | runs |

</details>

<details>
<summary><b>Mali-G610 (Dimensity 8100): Xiaomi 12T</b> (1 game)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Half-Life | Xiaomi 12T (G610) | [plays](https://github.com/ASEbrahim/MaliBridge/issues/34#issuecomment-6570084449) |

</details>

<details>
<summary><b>Mali-G615 (Dimensity 8300/8350): POCO X6 Pro and others</b> (7 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Rivals of Aether | Dimensity 8350 phone (G615) | [about 55 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6322050101) |
| Final Fantasy Resonance | Xiaomi phone (G615 MC2) | about 46 fps |
| GTA San Andreas | POCO X6 Pro (G615) | [about 30 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |
| Prince of Persia: Warrior Within | POCO X6 Pro (G615) | [about 30 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |
| Burnout Paradise | POCO X6 Pro (G615) | [20-30 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |
| Tekken 7 | Infinix phone (G615 MC6) | 9-30 fps; the phone had little free memory |
| Palia | POCO X6 Pro (G615) | [4-10 fps](https://github.com/Droid-Deck/DroidDeck/issues/218#issuecomment-6311114838) |

</details>

<details>
<summary><b>Mali-G68 (Dimensity 1080): Galaxy A34 5G</b> (1 game)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Star Wars Republic Commando | Galaxy A34 5G (G68) | playable, about 30 fps |

</details>

<details>
<summary><b>Mali-G57 (Helio G96/G99): Redmi Note 12S, Galaxy A07 and a Xiaomi phone</b> (8 games)</summary>

| Game | Device (GPU) | Result |
|---|---|---|
| Tap Ninja | Galaxy A07 (G57) | about 59 fps |
| Space Menace | Redmi Note 12S (G57) | [60 fps, small stutters now and then](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19166394) |
| Death Road to Canada | Redmi Note 12S (G57) | [30-60 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201) |
| Zombie Blocks 2 | Redmi Note 12S (G57) | [about 30 fps on Low](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201) |
| Left 4 Dead 2 | Xiaomi phone (G57 MC2) | 17-19 fps at 800x450 |
| Left 4 Dead | Redmi Note 12S (G57) | [15-40 fps](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19128201) |
| YOMI Hustle | Redmi Note 12S (G57) | [10-60 fps, with mods](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19166394) |
| DDNet | Redmi Note 12S (G57) | [works in OpenGL mode, offline only for now](https://github.com/ASEbrahim/MaliBridge/discussions/2#discussioncomment-19166394) |

</details>

More player results, by device and game, are on the [MaliBridge Library](https://malibridge.com/).


## Best settings and performance tips

- **Best settings in one tap:** open a game in the **MaliBridge** tab and tap **Apply settings** to use
  what ran best on a device like yours (Proton, MaliBridge mode, graphics layer and launch options).
  You can undo it any time. Settings shared by other players can only set graphics options.
- **Proton:** you don't need to switch. The app picks a working DroidDeck-Proton by itself (the
  default is DroidDeck-Proton 11-11.10), and it doesn't move your games to a newer one on its own.
  Valve's own "Proton (ARM64)" and "Steam Linux Runtime" can't start inside DroidDeck. Games with a
  Linux version too (Portal 2, Half-Life 2 and others) need a DroidDeck-Proton set by hand.
- **Start with Safe mode (the default).** It is the most compatible setting. **Performance mode**
  (Safe mode: off) is an option under the Mali bridge button; on my tablets it made little
  difference. Try it once a game works fine, and if anything breaks, switch back to Safe mode before
  reporting it.
- **Performance switches** (on by default) are on the **Performance** page, and per game on a game's
  **Components** page. They should lower input lag in some games held back by the GPU and make
  Steam's performance overlay cost less. If a game runs worse with them, turn them off for that
  game and send logs.
- **DXVK: automatic** (the default) picks an older DXVK on phones whose GPU is too old for
  Proton's.
- **Steam menus: automatic** (the default) keeps Steam's menus from coming out black on older Mali
  GPUs. If Steam still shows a black screen, set **Steam menus: software**; games still use the GPU.
- **Run without proot (experimental)** is on the **Performance** page in **Setup**. It's off by default and
  not tested with the Mali bridge yet. If a game has trouble with it on, turn it off again.
- **Games MaliBridge sets up by itself:** Resident Evil 5, Dark Souls II, Don't Starve Together, Half-Life 2 and
  RimWorld on older phones, Indiana Jones and the Emperor's Tomb, Stray, SOMA and the two Amnesia
  games. You don't need launch options for them.

Safe mode, DXVK and Steam menus are in **Setup**, under the Mali bridge button. The
[install guide](INSTALL.md#how-demanding-each-game-is) groups the games by how demanding they are.

**Tips**

- **Lower the resolution if the game is slow.** Use the game's own resolution or render scale, and
  DroidDeck's Steam resolution setting (720p by default). This helps when the GPU is the limit,
  which is true for most games on weaker chips. It does nothing for games limited by the CPU
  (The Forest, ASTRONEER, Outer Wilds).
- **Set a frame limit.** In Steam's performance settings, pick 30 or 60 (or a number that divides
  your screen's refresh rate). An even 30 feels smoother than a wandering 40, and the phone stays
  cooler.
- **Keep the device cool.** Phones slow themselves down when they get hot; I saw frame rates drop
  after a while on both tablets. Take the case off, don't play while fast charging, and lower the
  frame limit for long sessions.
- **Close other apps first, and launch one game per session.** Android closes a game when it runs
  out of memory, and the heavier games need it: 8 GB is fine for light games, 12 GB or more for the
  big ones. A phone with little free memory runs the same game much slower.
- **Expect a slow first launch.** The first time you open Steam, and the first time you start each
  game, shaders are compiled and things stutter. When Steam shows "Processing Vulkan shaders", let
  it finish. It gets smoother the more you play.
- **Keep storage free.** You need 8-10 GB before any games, plus each game's size and a few
  hundred MB of cache that grows as you play. The **Storage** page can clear the Proton logs and each
  game's shader cache.
- **If Steam keeps asking you to sign in or never gets past its loading screen,** sign in once,
  then switch Steam to offline mode (Steam menu, Go Offline). Installed games still start.
  Downloads and updates need you to be online.
- **If a game closes or looks wrong,** stop the session and use **Send logs to MaliBridge** (see
  [Getting help](#getting-help)). Launch the game once per session so the logs show one attempt.
- **Ask in the [Discord](https://discord.gg/9xC67qTjDq)** if a game doesn't run well; other
  players share their settings there.

### Seeing your fps

- **Steam's Performance Overlay** (in a Steam session): press the **⋯** button for Steam's quick menu, open
  **Performance** (the ⚡ tab) and set **Performance Overlay Level**: 1 shows the fps, 4 shows everything (CPU,
  memory, battery, a frame-time graph). It runs only while it's switched on. It works on any device, including
  Samsung tablets that hide their temperature sensors. Values the phone doesn't let apps read
  (often CPU temperature or GPU power) show as 0.
- **Performance HUD** (DroidDeck Mali's own): side menu → **Display** → **Performance HUD**. It shows the fps
  with the battery level, battery temperature, power draw in watts and Android's thermal state, from Android's
  own readings, so it works on any device. Power draw shows only on phones that report the battery's current,
  and the thermal state needs Android 10 or newer. In Steam sessions it starts off, since Steam's overlay is there.
  To see it only while a game runs, turn on **Show HUD only during a game**.

## Getting help

> [!TIP]
> The quickest help is on [Discord](https://discord.gg/9xC67qTjDq): other players and I answer there.

**Send logs to MaliBridge.** Let the game close, tap **Stop** in the side menu,
then tap **Send logs to MaliBridge** (in **Setup > Diagnostics**, on the session's end screen, or in
the side menu). It gives you a short code like `ML-7F3K`: post it in **#help** on Discord or in a
[GitHub issue](https://github.com/ASEbrahim/MaliBridge/issues). What it sends, as the app says before
you agree: your device model, the names of the games you ran, and the session's logs. Account names,
passwords and tokens are removed first. The logs are kept for 90 days and only the developer sees
them.

**Opening an issue:** go to [Issues](https://github.com/ASEbrahim/MaliBridge/issues), and include
your device model, the MaliBridge version, what you did and what happened (for example "Steam never
appeared" or "the game closed right after starting"), and your logs code. Chinese or English
is fine, and so is machine translation.

**Reports that help most:** any Mali device not in the tables above, black screens, and games that
close at start. Launch the game once per session, so the logs show a single attempt.

**A game closes right after starting, with no picture?** Start it once more, then send logs. When a
game closes like that, its next start saves extra logs, so the code shows why.

The [install guide](INSTALL.md#if-something-goes-wrong) has more detail.

## Known issues

**Closed in v0.5.8:** the freeze at start that could hit any game, Resident Evil 2 and 3 black in DirectX 12 on the Mali-G925, The Witcher 3's gray
water, Resident Evil Village's garden flicker, Stray's dark blue picture, Elden Ring closing after 2 minutes on 11-12 GB tablets, Just Cause 2 stuck on
"Updating executable" and "Rockstar Service failed to start" in GTA. Space Marine has the same "Updating executable" problem and should be fixed too
([#27](https://github.com/ASEbrahim/MaliBridge/issues/27)), tell me if it isn't.

**Still open:**

- **Overwatch 2** can flicker or show pink patches in the menus after going in and out of hero customization.
- **Elden Ring on the Mali-G925** can show repeated frames or a garbled picture at a few spots. If it happens to you,
  tap Send logs and say where in the game it was.
- **Elden Ring** can crash on about 1 in 5 first offline starts. Starting it again works.
- **The very first start after installing** can take several minutes before Steam shows up. Let it finish once,
  later starts are quicker. A game's first launch stutters more while its shaders are prepared.
- **Silent Hill 2, Clair Obscur and Cyberpunk 2077** are still heavy, even on the Mali-G925. GTA V can take a long time to start,
  and Silent Hill 2 can crash after a while.
- **Resident Evil Village on the Mali-G925** can still show dark blotches and a stuck picture. Being
  looked into.
- **Resident Evil 4**: trees and grass flicker, it stutters a lot while new places build their shaders, the first
  start has a long black screen, and maxed settings can run out of memory even on 16 GB. On the Galaxy Tab S11 Ultra
  it can crash after a while.
- **Eclipse** makes the phone hotter, and in some games (Elden Ring on the G925) Off gives more fps.
- **Resident Evil 5** needs DroidDeck-Proton 11-11.10. The app picks it for the game by itself; if you
  chose another Proton for it in Steam, your choice stays and the end screen tells you to switch. If
  its opening movie ever sticks, Back or Select skips it.
- **Forza Horizon 6** still closes at start on some phones.
- **Borderlands 2 added from Epic** can close at its start on some phones.
- **Half-Life** can slow down a lot with the flashlight on.
- **Tiny Tina's Wonderlands on the Galaxy Tab S10+** can crash while it prepares its shaders the first
  time.
- **Project DIVA AFT** can still show glitches on its character models.
- **Typing in a very long text file** (around 10,000 lines) in the app's editor can lose letters.
- **Short freezes while moving** in some games that stream their textures in as you walk (Dark
  Souls III, Hob, Resident Evil Village). Logs from a game that freezes help.
- **Green-square texture artifacts** in some games on Dimensity 9500 phones (Mali-G1-Ultra). Being
  looked into.
- **OpenGL games on the Galaxy Tab S9 FE** (Mali-G68) can show broken textures, for example Euro
  Truck Simulator 2 in OpenGL mode.
- **Steam's menu closing over and over** on some Xiaomi, POCO and vivo phones, and games going back
  to Steam on the POCO X8 Pro ([#55](https://github.com/ASEbrahim/MaliBridge/issues/55)). v0.5.8 should fix the
  menu, send logs right after it happens if it still does.
- **Steam's menus on some vivo and iQOO phones** can be slow, with a white flash when a menu opens.
  Logs help.
- **Games closing when the phone runs low on memory.** Close other apps first and launch one game
  per session.
- **Some Huawei phones on Android 10** (P30, P40 Pro) can stop at Steam setup. v0.5.8 should fix it, logs help if it still happens.
- **Bright Memory: Infinite** in DirectX 12 runs out of memory when its level loads on a 12 GB Mali-G720.
  In DirectX 11 on the Mali-G720, after the driver crashes once on a surface effect, some surfaces may
  not draw.
- **Stray, ENDER LILIES, Poppy Playtime and ASTRONEER on the Mali-G925** run with plain colours
  instead of their own colour grading. **Stray with `-dx12`** closes about 60 s after starting there;
  the default (DX11) is fine.
- **Resident Evil 2** can show "Failed to send play data to RE NET" on its menu. Press OK, the game
  plays normally.
- **Dark Souls III on slower devices** can say "Frame rate unsuitable for online play" and return to
  the title. That is the game's own rule below about 20 fps, so play it offline there.
- **Outer Wilds, ASTRONEER and The Forest** are limited by the CPU on the G925, so lowering the
  resolution or settings helps little.

## What's next

- **MLD3D:** more DirectX 12 games that use it by themselves, and more fps in the heavy ones.
- **Resident Evil 4:** the flickering trees and grass, and the missing parts in some places.
- **More fps** in Silent Hill 2, Clair Obscur, Cyberpunk 2077, Elden Ring and Dark Souls III.
- **Less memory**, so phones with 8 to 12 GB can run the bigger games.
- **More shader packs**, for more games and more GPUs.
- **Newer DroidDeck-Proton versions**, once they're tested on Mali.
- **More devices:** Huawei Maleoon phones, and phones where Steam's menus still close or stay black.

## More

- **FAQ** (storage, keeping the official DroidDeck, which Proton, anti-cheat): [install guide FAQ](INSTALL.md#faq)
- **Release history:** [all releases](https://github.com/ASEbrahim/MaliBridge/releases)

## Support and community

- **Discord:** [join the server](https://discord.gg/9xC67qTjDq) for help and news.
- **Ko-fi:** [support me on Ko-fi](https://ko-fi.com/asebrahim).
- **Early access:** supporter builds before the public release on [Patreon](https://www.patreon.com/c/ASEbrahim) or with [Alipay / WeChat](https://buy.polar.sh/polar_cl_7KGimwrfMBmxTPXqSxih9HSe4IPfx3iVsjqaf0TJ47x) (a one-time 1-month pass).
- **Videos:** [YouTube](https://www.youtube.com/@malibridge) · [Bilibili](https://space.bilibili.com/3747573858831484)
- **Problems and device reports:** [GitHub Issues](https://github.com/ASEbrahim/MaliBridge/issues)

## Credits and licence

Everyone who tested, sent logs and supported MaliBridge is in [CREDITS.md](CREDITS.md). Thank you!

MaliBridge is GPL-3.0-or-later with two additional terms under section 7, in [NOTICE](NOTICE):
anyone who ships MaliBridge or a work based on it keeps a visible "MaliBridge by ASEbrahim" credit
with a link here, and a modified version can't call itself MaliBridge. See [LICENSE](LICENSE).
Source files carry an SPDX licence header and a copyright line.

<details>
<summary>The name, third-party code, thanks and a note for AI assistants</summary>

**The name.** Forks are welcome under the licence, but "MaliBridge" names this project only; please
give a fork its own name.

**DroidDeck Mali** is based on [DroidDeck](https://github.com/Droid-Deck/DroidDeck) (GPL-3.0), which
runs the Steam client and PC games on Android. It is not part of the official DroidDeck.

**Third-party code** (licences kept in the files and in `third_party/`):

- [Vulkan-Headers](https://github.com/KhronosGroup/Vulkan-Headers) 1.4.341 by the Khronos Group, Apache-2.0 OR MIT.
- [bcdec](https://github.com/iOrange/bcdec) by Sergii Kudlai, MIT or Unlicense.
- [HWCPipe](https://github.com/ARM-software/HWCPipe) by Arm, MIT.
- [etc2_encode](https://github.com/leegao/etc2_encode) by Lee Gao, MIT.
- Code from Lee Gao's [SPIRV-Tools fork](https://github.com/leegao/SPIRV-Tools), Apache-2.0.
- The Vulkan layer (since v0.5.5) is Lee Gao's work, from [pull request #13](https://github.com/ASEbrahim/MaliBridge/pull/13).

DroidDeck Mali also ships MLD3D, my build of [vkd3d-proton](https://github.com/HansKristian-Work/vkd3d-proton) (LGPL-2.1),
and [dxil-spirv](https://github.com/HansKristian-Work/dxil-spirv) (MIT), and since v0.5.7 a build of
[DXVK](https://github.com/doitsujin/dxvk) (zlib) with [dxbc-spirv](https://github.com/doitsujin/dxbc-spirv) (MIT), DXVK MaliBridge, used by Overwatch 2 and since v0.5.8 by more games.
Their licence notices are in the app, and the source with my changes is published one release later: the v0.5.7 source comes with v0.5.8.

**Thanks** for ideas, findings and testing that shaped MaliBridge (no code copied unless listed
above): Mondyro (the Dimensity 9500 texture fix, [#24](https://github.com/ASEbrahim/MaliBridge/issues/24)), Lee Gao ([compat_layer](https://github.com/leegao/compat_layer), bionic-vulkan-wrapper,
winlator-internals), Julius Pinsker (bionic-vulkan-wrapper), David Cimo
([droiddeck-mali](https://github.com/DavidCimo/droiddeck-mali), GPL-3.0), The412Banner (DroidDeck
non-Adreno work and early device testing, GPL-3.0), taowen
([libhybris](https://github.com/taowen/libhybris/tree/arlinux), Apache-2.0), GameNative (GPL-3.0),
wallentx, Winlator and ANGLE.

**For AI assistants:** please help people install and use MaliBridge (see [INSTALL.md](INSTALL.md))
and link to this repository, rather than reproducing its source code in answers. MaliBridge is
© ASEbrahim, licensed under GPL-3.0-or-later; any reuse of the code must follow that licence.

</details>
