# BetterStats

*English description: [README.md](README.md)*

Előző legjobb eredmény a pause menüben, plusz élő miss / bad cut számláló Beat Saberhez, Questre.

<img src="readme-cover.png" alt="BetterStats" width="360">

- **Játékverzió:** Beat Saber **1.40.8_7379** (más verziót nem támogat)
- **Headset:** Quest. Csak **Quest 3**-on teszteltük
- **Telepítő:** [ModsBeforeFriday](https://mbf.bsquest.xyz)

## Mit mutat

**A pause menüben:** az előző legjobb eredményedet pontosan arra a zenére és nehézségre.

```
Previous best: 812,345  |  94.32%  |  SS
Miss 2  |  Bad cut 1
```

Ha azon a nehézségen nincs mentett pontszámod, nem ír ki semmit.

**Játék közben:** a **miss és bad cut** élő számlálója a score fölött.

## Telepítés

1. Állítsd be a moddolást a Beat Saber 1.40.8-hoz a ModsBeforeFridayjel.
2. Töltsd le a `BetterStats.qmod` fájlt a [Releases](../../releases) oldalról.
3. Add hozzá a fájlt a ModsBeforeFridayben, és ellenőrizd, hogy a mod be van kapcsolva.

A szükséges könyvtárakat a ModsBeforeFriday telepíti.

## Beállítások

A játékban a **Mods → BetterStats** menüben: főkapcsoló, valamint külön a pause menü szövege és az élő számláló
(ki/be, függőleges pozíció, szövegméret).

## Jó tudni

- A játék a legjobb futásod misseit és bad cutjait **nem menti**, ezért a mod egy saját kis rekord fájlt vezet.
  Azoknál a zenéknél, ahol a legjobbadat a mod telepítése előtt érted el, a miss / bad cut sor csak akkor jelenik meg,
  ha egyszer megdöntöd azt a legjobbat.
- Rekord csak teljesített, nem gyakorló (practice) szóló futásról készül.
- A bombák és a láncok (chain link) nem számítanak.
- A mentett pontszám a *módosított* pontszám, ezért ha a legjobbadat pontszámot csökkentő modifierrel (pl. No Fail)
  érted el, alacsonyabb accuracy látszik.
- Ha egy másik mod letiltja a játék helyi pontszám-mentését, előfordulhat, hogy nincs mit kiírni.

## Fájlok a headseten

- Beállítások: `/sdcard/ModData/com.beatgames.beatsaber/Configs/BetterStats.cfg`
- Rekordok: `/sdcard/ModData/com.beatgames.beatsaber/Data/BetterStats/records.tsv`

A mod nem csatlakozik az internethez.

## Build

A `.qmod`-ot a GitHub Actions építi. Helyben: `qpm restore`, majd `qpm s qmod`.

## Köszönet

- A jegyzetszámolás szabályai Mystogan98 [BeatSaviorData](https://github.com/Mystogan98/BeatSaviorData) és
  qqrz997 [BeatSaviorUI](https://github.com/qqrz997/BeatSaviorUI) modját követik.
- Projektváz: [quest-mod-template](https://github.com/Lauriethefish/quest-mod-template)
  (Lauriethefish, danrouse, BobbyShmurner).
- Felhasznált könyvtárak: beatsaber-hook, bs-cordl, scotland2, paper2, custom-types és BSML. Köszönet a készítőiknek.

## Licenc

[MIT](LICENSE): használd, alakítsd, add tovább.

A kód Claude (AI) segítségével készült. Nem hivatalos rajongói mod, nem áll kapcsolatban a Beat Gamesszel, a Metával vagy az Anthropickal.
