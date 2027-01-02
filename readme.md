![Sanctuary-logo](/github-repo-assets/img/sanctuary-title1.png)

Custom mod for Diablo/Hellfire, based on heavily modified source of The Hell 4.

## Installation

1. Grab the latest version of mod from ___ and unpack it.
2. Grab `DIABDAT.MPQ` from your own, genuine copy of Diablo (doesn't matter if it's from GOG, Battle.net, GamePass or if it's ISO/BIN image) and put in mod's root folder (it's where the `Sanctuary.exe` file is).
3. Run `Sanctuary.exe`

### Optionally

Since the mod package does not include any original Diablo/Hellfire music - if you want to hear original Hellfire soundtrack in the Crypt and Hive (only two tracks, literally), you need to provide hfmusic.mpq from the Hellfire expansion CD/Image.

If you want to play in your native language (meaning one, that Diablo was actually released in): download proper .mpq file from ___ and put it in mod's root folder, then enable it either ingame or via `config.ini`.

### Updating

Usually, you don't need to download whole `.7z` package again, just grab the latest .exe file from the releases (or direct URL) and assets package (Sanctuary.mpq), if needed and you're good to go.

Each release will be deployed with full package and update files respectively.

Config.ini updates itself with introduction of new options, so there's no need to edit it manually.

In future, there will be an auto-updater, to make the process even less painful (meaning, the assets for .mpq will be downloaded independently and the auto-updater will repack the whole package) this means ~50MB of downloads instead of 1GB+.

## Features

### QOL's:

01. **Custom markings for Stairs/Entrances**

![Map markers](/github-repo-assets/img/map-markers-1.jpg)

> [!NOTE]
> Enabled by default.

02. **Full support for mouse scroll in the main menu**
03. **Added timer for The Den** (Rampaging demon quest)

![Den timer 1](/github-repo-assets/img/den-timer-1.jpg) <br>
![Den timer 2](/github-repo-assets/img/den-timer-2.jpg)

04. **Added pedestal next to statues for Island of the Sunless sea**
* opens portal right away, 
* costs 99% current hp/mp and 5% of current level's xp

05. **Monster tracking on minimap**<br>
tracks aggroed monsters on the minimap

<sub>based on implementation of StArchon/Godroll</sub>

> [!NOTE]
> Disabled by default.

06. **Custom Statistics / Caps panel**
* Available from character panel, with tabs or by hotkey "/"

![Cap stats panel tab](/github-repo-assets/img/capstats-tab-1.jpg)

07. **Custom meta menu for character selection**

* More informative, than vanilla equivalent
* Adds custom values: playtime overall, sessions and deaths
* Adds quick list of chosen traits/GS's

![Character select meta menu](/github-repo-assets/img/character-select-meta-menu.png)

08. **Streamlined choosing of "hidden" subclasses/GC's**

![Streamlined hidden classes 01](/github-repo-assets/img/hidden-classes-01.png)<br>
![Streamlined hidden classes 02](/github-repo-assets/img/hidden-classes-02.png)

All of the "hidden" sublasses can be found under "Outlanders" category in Class selection tab.<br>
They keep all the native mechanics - it's just have been made easier to find/play them from get-go.

09. **Custom config menu ingame**

* Automatically adds new options from new versions of mod and removes the redundant ones
* Allows changing options on-the-fly (including resolution / display type)
* Fallback to the text version of config.ini, if needed

<sub>Absorbed into The Hell 4 as of v0.875</sub>

![Custom config settings ingame](/github-repo-assets/img/custom-config-menu.png)

10. **Quick character info on ~ hotkey**

* Shows much more info
* Allows to quickly share build info with others
* The quick info is also added to the `player_data_output.txt` file in root folder, in case you want to copy specific character info outside the game

![Quick character info](/github-repo-assets/img/quick-info-char.png)

11. **Custom bottom HUD/UI ingame**

* Comes with two versions: with no black box and compact
* Both versions uses tooltips as replacements for infos about chests/shrines/barells etc.

![Custom HUD 01](/github-repo-assets/img/custom-bottom-hud-01.png)<br>
![Custom HUD 02](/github-repo-assets/img/custom-bottom-hud-02.png)

12. **Three, new custom made quest markers**

* Comes in two versions - static and animated

![Quest marker 01](/github-repo-assets/img/qm-1.gif) ![Quest marker 02](/github-repo-assets/img/qm-2.gif) ![Quest marker 03](/github-repo-assets/img/qm-3.gif)

13. **Corner minimap**

POE-like corner minimap, with zooming option.

![Corner minimap](/github-repo-assets/img/corner-minimap.png)

14. **Quick identify-all and repair-all** (repair-all works only on equiped items)

* Trigger by shift + left mouse click
* If you press shift and hover on Cain or Griswold, the tooltip will show total cost for the service

15. **Detailed loot counter**

* Total items count and detailed items count categorized by:
   - Normal items
   - Magic items
   - Books (consumables)
   - Unique items (including set items)
   - Sum of gold
* All of the detailed counters are only visible, if there is actually something to count - otherwise it's not visible

<sub>\* Inspired by StArchon/Godroll implementation, but the logic is different.</sub>

> [!NOTE]
> Disabled by default.

15. **Detailed map info**

Info formatting:
- dlvl, biome and its level (or sub-dungeon name)
- monsters within 5 cells of the portal
- monsters left (only if monster count is enabled)
- items on ground (either total/detailed, depending on the config option)

16. **Revamped difficulty selection menu**

- Description box is wider/higher and has adjusted scrollbar
- Changed wording in some cases
- Added visible modifiers

![Difficulty menu](/github-repo-assets/img/diff-menu.png)

### Mechanics:

01. **New GC for Hydramancer - Inquisitor's favour**, converts Acid element to holy one for hydras;
02. **Redesigned synergies for hydramancer**;
03. ~~**New GC for Guardian - Siegemaster**, allows to summon Trapper and Bombardier minions~~ [**WIP**] // Temporarily disabled;
04. **Terminator/ES/SM are alowed in multiplayer**, probably gonna feel OP as hell, but who am I to stop you?
05. **Nightkin GC/subclass is allowed in multiplayer**, of course it required additional failsafe changes, to prevent desync, but he's mostly untouched; idea taken from [Gorvex in TH4 discord](https://discord.com/channels/1261720897975357460/1290074250853748779/1582724687912509441)
06. **Warlord is allowed in multiplayer**, probably might feel OP in case of multiple Warlord players, but again - that's your choice;

### Custom functionalities

01. **Shared stash**

* available only for default single player mode
* each new stash tab costs 3x more, than personal equivalent
* items, that could morph or would be incompatible with current character will simply be locked
* Access via "Open safe deposit box" option, Gillian

> [!NOTE]
> disabled by default

02. **Rich presence for Discord**

![Rich presence - Discord 1](/github-repo-assets/img/rich-presence-1b.jpg) <br>
![Rich presence - Discord 2](/github-repo-assets/img/rich-presence-2b.jpg)

> [!NOTE]
> enabled by default

03. **Linux compability layer for wine/proton**
* Works with `set DDraw off`
* Enabled by default, no need for additional configurations
* Tested on KDE/Xfce/Gnome/Cinnamon desktop enviroments

<sub>Incorporated into The Hell 4, as of v0.811</sub>

04. **Optimizations**

A LOT of optimizations has been done - not only to bump FPS count, but also to reduce the download size.

05. **New screenshot save system**

* Saves images in .PNG format ad keeps all the colours (the default .GIF one only had 256-colour palette)
* Works a lot faster
* Keeps all the interface elements on the screenshot

> [!NOTE]
> Enabled by default, you can revert back to .GIF format anytime in the options.

### Visual content:

01. **Ravenholm revisited**
* Custom textures for buildings
* Fixed collision
* Added minimap rendering support
* <ins>Incorporated into The Hell 4, as of v0.820</ins>

![Ravenholm 1](/github-repo-assets/img/ravenholm-1.jpg)

02. **Custom sprites for pistoleer**

![Pistoleer sprite 1](/github-repo-assets/img/pistoleer-sprite-1.gif) ![Pistoleer sprite 2](/github-repo-assets/img/pistoleer-sprite-2.gif) ![Pistoleer sprite 3](/github-repo-assets/img/pistoleer-sprite-3.gif)

* Based on completely new 3D model
* Uses profesionally made (paid) animations
* <ins>Absorbed into The Hell 4, as of v0.853</ins>

03. **Custom sprites for Guardian**

![Guardian sprite 1](/github-repo-assets/img/guardian-sprite-1.gif) ![Guardian sprite 2](/github-repo-assets/img/guardian-sprite-2.gif) ![Guardian sprite 3](/github-repo-assets/img/guardian-sprite-3.gif)

* Based on completely new 3D model
* Uses profesionally made (paid) animations
* <ins>Absorbed into The Hell 4, as of v0.870</ins>

04. **Personalized portals**

Shows small previews of the area.

![Personalized portal 1](/github-repo-assets/img/pportal-1.gif) ![Personalized portal 2](/github-repo-assets/img/pportal-2.gif)

### Content:

01. **New weapon variation for Pistoleer - double gun**

* Available through "Ambidextrous" perk
* Uses custom sprites

### Balance

01. **Sigils now can be dropped from bosses**
02. **Adjusted sigil drop chances for each of difficulty modes** (it's rather small, but noticable buff - biggest change was made for Hard mode)
03. **Added Gold find modifiers to each of the difficulty modes**
04. **Adjusted magic find modifiers for Hard/Hardcore**
05. **Adjusted drop chances for gems per each of the difficulty modes**
06. **Adjusted socket rolls chances per each of the difficulty modes**
07. **Adjusted elixirs drop chances per each of the difficulty modes**
08. **Added gem drop modifiers for Hard/Hardcode**
09. **Added socket chance roll modifiers for Hard/Hardcode**
10. **Added elixir drop chance modifiers per each of the difficulty modes (purgatory and above)**
11. **Added DLVL modifier for experience: `4% + (DLVL x CLVL / 10)% + 10% per difficulty above Horror, up to +125%`**

_________________

### TO DO's

- [ ] Show current debuffs as icons or text infos in UI
- [ ] Further works on Siegemaster (as of now, it's just baseline)
- [ ] Rebalance paladin (mostly hammers)
- [ ] Lift ban on moving spells after fully clearing quest area (idea from StArchon/Godroll)
- [ ] Further improvements to Monster tracking on the minimap
- [ ] Update languages packs with missing strings
- [ ] Custom crit sounds (ideally, for each weapon type)
- [ ] Further optimizations on native TH assets package (meaning mostly duplicates removal at this point)
- [ ] Blender export template for easy batching of spritesheets
- [ ] Share source models/anims for easy edits
- [ ] Replace TH music with something else, presumably something on licence that allows sharing
- [ ] Replace terminator music with something else
- [ ] Readjust minions moving behaviour (probably same-ish implementation, as in Godroll)
- [ ] Buff effects should last between areas
- [ ] Buyback (either native TH4 implementation, or custom-made)
- [ ] Allow casting in cleared areas (Town Portal, Teleport, Telekinesis, Phasing and Warp), idea taken from Godroll
- [ ] Prevent of wasting charges on relicts before actual usage, idea taken from [Gorvex in TH4 discord](https://discord.com/channels/1261720897975357460/1290074250853748779/1582724687912509441)
- [ ] Replace some of the bosses sprites (for example Andariel) or Corrupt Order with custom-made sprites

## Under Consideration

- [ ] Custom mechanics for Super Mutant GC
- [ ] Achievements
- [ ] Custom greetings for npc's (VA)
- [ ] Some custom works on Warlord
- [ ] Custom spells
- [ ] Some works on summoners, possibly synergies
- [ ] Custom ailments, starting with ignite based on fire damage
- [ ] Custom works on thief
- [ ] Custom, additional formula for XP; possibly based on dlvl
- [ ] High-level drops
- [ ] Custom works on Gladiatrix, possibly give better chance to drop sigils, in certain circumstances
- [ ] Custom works on Psion
- [ ] Custom UI icons for vulnerabilities
- [ ] New biomes
- [ ] New monsters (with custom/unique sprites)
- [ ] Companion/Pet for picking up gold and possibly items
- [ ] Custom website
- [ ] Either additonal colouring for loot or some kind of loot filter system
- [ ] Temporary buff system from Ogden - maybe cooking from ingredients (original idea from Mordor/TH)
- [ ] Inventory sorting
- [ ] Allow teleport in Town
- [ ] More statpoints for shrooms on each difficulty
- [ ] Battle log ([via suggestion on TH4 Discord](https://discord.com/channels/1261720897975357460/1290074250853748779/1575430028798468129))
- [ ] Shared stash/loot for Multiplayer
- [ ] Cow level
- [ ] Playable succub [initial idea](https://discord.com/channels/1261720897975357460/1486246939769962558/1587199632172257382)
- [ ] Perk/Synergy reset (might be same-ish implementation, as in Godroll)
- [ ] Volume for refusals
- [ ] Town casting
- [ ] Auto-converter for savegames: MP->SP
- [ ] Stackable items

<br>
and more.

## Long-term goals

- [ ] More custom sprites for characters
- [ ] Auto-updater (probably Windows only, maybe with some kind of compability layer for Linux)
- [ ] Change the engine to actually draw interface and fonts, instead of upscaling static images for every single thing
- [ ] That's rather BIG "if", but if it became somehow achievable through AI tools or other means, I would like to produce actual high-res assets for the game, at this point is pretty much out of the question because of the really low res native assets and lack of reference images for medium/heavy armour variants for vanilla characters (if by any chance you have access to those, and I mean "no-AI-upscaled" images, but rather some old photos from gaming magazines or something shared by original Diablo creators - for example 3D renders, then please contact me, if possible)

## Finished

- [x] ~~Show current statcap~~ done: [e9b2d92](https://github.com/Nikodemsky/sanctuary/commit/e9b2d92270f30c1819b36c111efd33823c990ab2) / [v0.06](https://github.com/Nikodemsky/sanctuary/releases/tag/v0.06)
- [x] ~~Further balance for new hydramancer's synergies~~ Mostly done
- [x] ~~Time counter, for ingame time spent on specific character (probably same implementation, as in for Godroll)~~ done: [e9b2d92](https://github.com/Nikodemsky/sanctuary/commit/e9b2d92270f30c1819b36c111efd33823c990ab2) / [v0.06](https://github.com/Nikodemsky/sanctuary/releases/tag/v0.06)
- [x] ~~New, custom tab with additional info, or stricly technical info for the current character~~ done: [e9b2d92](https://github.com/Nikodemsky/sanctuary/commit/e9b2d92270f30c1819b36c111efd33823c990ab2) / [v0.06](https://github.com/Nikodemsky/sanctuary/releases/tag/v0.06)
- [x] ~~Revamp house textures for Ravenholm~~ done: https://github.com/Nikodemsky/sanctuary/pull/2 / [v0.07](https://github.com/Nikodemsky/sanctuary/releases/tag/v0.07)
- [x] ~~Fix collision for Ravenholm buildings~~ done: https://github.com/Nikodemsky/sanctuary/pull/4 / [v0.07](https://github.com/Nikodemsky/sanctuary/releases/tag/v0.07)
- [x] ~~Add minimap rendering fix/support for Ravenholm~~ done: https://github.com/Nikodemsky/sanctuary/pull/3 / [v0.07](https://github.com/Nikodemsky/sanctuary/releases/tag/v0.07)
- [x] ~~Custom sprites for pistoleer (including custom casting animations)~~ done: https://github.com/Nikodemsky/sanctuary/pull/5
- [x] ~~Custom sprites for Guardian (including custom casting animations)~~ done: https://github.com/Nikodemsky/sanctuary/pull/6
- [x] ~~Sessions and deaths number for characters~~ done: https://github.com/Nikodemsky/sanctuary/pull/9, https://github.com/Nikodemsky/sanctuary/pull/10; the original suggestion for sessions number came from someone in TH4 Discord, but couldn't find the author/reflink, please contact me to add proper ref if you happen to know where it is
- [x] ~~New character selection meta info~~ done: https://github.com/Nikodemsky/sanctuary/pull/11
- [x] ~~Come up with proper title for the submod~~ done: It's "Sanctuary"
- [x] ~~Custom rule for normal mode, allowing to save everywhere (probably same implementation as in Antigrind submod, via GC)~~ done: https://github.com/Nikodemsky/sanctuary/pull/23
- [x] ~~Allow uberbosses in SP (probably also through GC)~~ done: https://github.com/Nikodemsky/sanctuary/pull/23
- [x] ~~Allow jogging/run for SM/Terminator~~ done: https://github.com/Nikodemsky/sanctuary/pull/23
- [x] ~~Double-pistol/Shield for Pistoleer~~ mostly done: https://github.com/Nikodemsky/sanctuary/pull/15, still considering the shield
- [x] ~~Allow destroying barrels with arrows in normal diff ([via suggestion on TH4 Discord](https://discord.com/channels/1261720897975357460/1290074250853748779/1575349238483648533))~~ done: https://github.com/Nikodemsky/sanctuary/pull/23
- [x] ~~Redesign of the ingame UI (the always visible one)~~ done: https://github.com/Nikodemsky/sanctuary/pull/26 / https://github.com/Nikodemsky/sanctuary/pull/27
- [x] ~~Quick identify-all and repair-all through hotkeys (for example shift+lclick)~~ done: https://github.com/Nikodemsky/sanctuary/pull/29
- [x] ~~Minimap in top-right corner of the screen, as an option~~ done: https://github.com/Nikodemsky/sanctuary/pull/30
- [x] ~~Make Midas set actually fully obtainable~~ done: https://github.com/Nikodemsky/sanctuary/pull/31
- [x] ~~Detailed loot counter~~ done: https://github.com/Nikodemsky/sanctuary/pull/33
- [x] ~~"Preview" of what's behind active town portal [initial idea](https://discord.com/channels/1261720897975357460/1290074250853748779/1587311396721397913) - not sure how reliable would be the screenshot in portal, since the visible area is limited already but thing like "XX enemies nearby" seems doable, technically~~ done: https://github.com/Nikodemsky/sanctuary/pull/34
_________________

### Known issues

* Possible issues on Cosmic desktop Enviroment (linux); might be fixed later, for now use "Emulate desktop" option for your compability layer of choosing (be it Proton or Wine)
* Some of the bugs, that was left in TH4 v.774+ might be still in here; those will be either fixed later with the new source or plucked by hand
* There might be some issues with languages other than english

_________________

### FAQ

<details>
<summary>Will my savegames from vanilla The Hell 4 or any other mod will work?</summary>

Probably not. Even, if they would - most likely bunch of items would morph or you could loose some/all progression.<br>
Please create new character.

</details>

<details>
<summary>Do you accept suggestions?</summary>

Sure. Not saying, it WILL be implemented, but I happily consider anything put as suggestion.

</details>

<details>
<summary>Progression feels different, than in vanilla TH4 - is that normal?</summary>

Yes, by design. As player, I operate on different principle - fully developed character shouldn't take year+ to grind; progression shouldn't be crippled by sudden difficulty spike, but rather through new content to finish, that you would actually like to repeat/farm.

The hard grind is starting way too fast in The Hell 4 and in my opinion it correlates with early character abandonment and in many cases - loosing interest in the game itself.

</details>

<details>
<summary>Why Coliseum, Dark Campaign, Outbreak and Classic modes are not available?</summary>

I don't play those modes and it's hard to support something you don't really care that much about.<br>
Also it means cleaner code, smaller assets footprint and simpler logic when introducing new things.<br>
Those have been removed in v0.10 and <ins>will not be comming back</ins>.

</details>

<details>
<summary>Do you plan on adding Extra modes (FPS, Monster Clickers, Dungeon Defence, Frozen Hell) from The Hell 4?</summary>

No.

</details>

<details>
<summary>Do you plan on expanding Ironman?</summary>

No. Try [Dominion mod](https://dominionmod.com/), if Ironman's your thing.

</details>
_________________

### Roadmap

Currently on the scope:

1. Ground work for v0.10 of the mod

> [!IMPORTANT]
> Siegemaster is currently on hold and is temporarily hidden.<br>
> As for now there was just some ground-work and aside from that, it was just classic Guardian class, gonna get back to him sometime later - ideally, as a whole new class.

\+ sometime in the future, update mod base along with newly provided source (for now latest is v.774) - mostly fixes.

_________________

### Special thanks to

\- [Medalmonkey](https://d2mods.info/forum/memberlist.php?mode=viewprofile&u=52356&sid=a36b4d8cc4a68f2317a38c07511f3242) from [The Phrozen Keep](https://d2mods.info/forum/viewtopic.php?t=69547) forums, for the Spin Spell Pack animations, some of them were used for new sprites<br>
\- [Samuel Couture](https://www.behance.net/scoutart) for great art of Gunsliger, which was used as reference for new Pistoleer<br>
\- [Mam BA](https://www.artstation.com/mamamba) for outstanding art of old warrior, which was used as reference for new Guardian<br>
\- [brush dog](https://www.artstation.com/brushdog) for terrific art of heavy armour, which was used as reference for heavy armour variant for Guardian<br>
\- [Aerlynn](https://github.com/muitdebos) for providing comphehensive documention for Blender, that helped A LOT in the process of extracting frames for sprites

<br>

\- [Mordor](https://discord.com/users/318418200805113857) for making The Hell mod and keeping it alive for so long<br>
\- [rexorcorum](https://discord.com/users/378541242377830400) for providing a lot of useful advices in the process of making new sprites<br>
\- All of the other people, who contributed to The Hell mod over the years - I probably don't even know most of you, but just so you know, I really appreciate all of your work<br>
\- Original/old Blizzard team, you made my childhood awesome