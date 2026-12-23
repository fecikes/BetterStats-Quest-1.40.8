#pragma once

#include <string>

// BetterStats beállítások. Egyszerű "kulcs=érték" fájl (kézzel is szerkeszthető):
//   /sdcard/ModData/com.beatgames.beatsaber/Configs/BetterStats.cfg

namespace BetterStats {

// Gyári függőleges helyek. A beállításban tárolt eltolás ezekhez képest értendő, így a csúszkán 0 = gyári hely.
constexpr float kPauseBaseY = 2.0f;  // csak a pályainfó sáv FÖLÖTTI feliratra
constexpr float kLiveBaseY = -3.0f;

struct Config {
  bool enabled = true;  // főkapcsoló az egész modhoz

  // --- Pause menü ---
  bool showAccuracy = true;    // a legjobb pontossága százalékban
  bool showRank = true;        // a legjobb rank betűje
  bool showMissBad = true;     // a legjobb miss / bad cut száma (csak a mod telepítése óta mentett eredményekhez)
  bool belowLevelBar = false;  // false: a pályainfó sáv fölött, true: alatta
  float offsetY = 0.0f;        // eltolás a gyári helytől, pozitív = feljebb
  float fontSize = 4.0f;

  // --- Játék közben ---
  bool liveCounts = true;  // az aktuális miss / bad cut a score fölött
  float liveOffsetY = 0.0f;  // eltolás a gyári helytől
  float liveSize = 8.0f;
};

Config& GetConfig();

void ParseConfig(const std::string& text, Config& out);
std::string SerializeConfig(const Config& config);

void LoadConfig();
void SaveConfig();

}  // namespace BetterStats
