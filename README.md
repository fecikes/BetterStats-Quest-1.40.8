# BetterStats

*Magyar leírás: [README.hu.md](README.hu.md)*

Previous best in the pause menu, plus a live miss / bad cut counter for Beat Saber on Quest.

<img src="readme-cover.png" alt="BetterStats" width="360">

- **Game version:** Beat Saber **1.40.8_7379** (other versions are not supported)
- **Headset:** Quest. Only tested on **Quest 3**
- **Installer:** [ModsBeforeFriday](https://mbf.bsquest.xyz)

## What it shows

**In the pause menu:** your previous best on that exact song and difficulty.

```
Previous best: 812,345  |  94.32%  |  SS
Miss 2  |  Bad cut 1
```

If there is no saved score for that difficulty, nothing is shown.

**During the song:** a live counter of your **misses and bad cuts** above the score.

## Install

1. Set up modding for Beat Saber 1.40.8 with ModsBeforeFriday.
2. Download `BetterStats.qmod` from the [Releases](../../releases) page.
3. Add the file in ModsBeforeFriday and make sure the mod is enabled.

ModsBeforeFriday installs the required libraries.

## Settings

In game, under **Mods → BetterStats**: a master switch, plus separate options for the pause menu text and the
live counter (on/off, vertical position, text size).

## Good to know

- The game does **not** save the misses and bad cuts of your best run, so the mod keeps its own small record file.
  For songs where you set your best before installing the mod, the miss / bad cut line appears only after you
  beat that best once.
- Records are only written for cleared, non-practice solo runs.
- Bombs and chain links are not counted.
- The saved score is the *modified* score, so a best set with a score-reducing modifier (e.g. No Fail) shows a lower accuracy.
- If another mod blocks the game's local score saving, there may be nothing to show.

## Files on the headset

- Settings: `/sdcard/ModData/com.beatgames.beatsaber/Configs/BetterStats.cfg`
- Records: `/sdcard/ModData/com.beatgames.beatsaber/Data/BetterStats/records.tsv`

The mod does not connect to the internet.

## Build

GitHub Actions builds the `.qmod`. Locally: `qpm restore`, then `qpm s qmod`.

## Credits

- Note counting rules follow [BeatSaviorData](https://github.com/Mystogan98/BeatSaviorData) by Mystogan98 and
  [BeatSaviorUI](https://github.com/qqrz997/BeatSaviorUI) by qqrz997.
- Project scaffold: [quest-mod-template](https://github.com/Lauriethefish/quest-mod-template)
  (Lauriethefish, danrouse, BobbyShmurner).
- Built with beatsaber-hook, bs-cordl, scotland2, paper2, custom-types and BSML. Thanks to their authors.

## License

[MIT](LICENSE): use it, change it, share it.

The code was written with Claude (AI). This is an unofficial fan mod, not affiliated with or endorsed by Beat Games, Meta or Anthropic.
