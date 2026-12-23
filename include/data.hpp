#pragma once

#include <string>

#include "GlobalNamespace/BeatmapKey.hpp"

namespace BetterStats {

// Az adott pálya + nehézség előző legjobbja
struct PrevBest {
  bool has = false;        // van mentett pontszám
  int score = 0;
  int rank = -1;           // 0 = E ... 7 = SSS
  bool hasCounts = false;  // ismerjük a hozzá tartozó miss / bad cut számot is
  int misses = 0;
  int badCuts = 0;
};

std::string Grouped(int value);
const char* RankName(int rank);

// A pálya teljes (modifier nélküli) maximális pontszáma, a játék saját számításával.
// 0-t ad vissza, ha most nem érhető el (pl. nem játékban vagyunk).
int MaxScoreOfCurrentBeatmap();

// A játék által mentett legjobb pontszám (0, ha nincs)
int StoredHighScore(GlobalNamespace::BeatmapKey key);

PrevBest LookupPrevBest(GlobalNamespace::BeatmapKey key);

// Saját rekordok: a legjobb pontszámhoz tartozó miss / bad cut (a játék ezt nem menti)
void LoadRecords();
// A pálya végén hívjuk. Csak akkor ment, ha az új pontszám nagyobb, mint a korábbi legjobb
// (a játék mentése és a saját rekordunk közül a nagyobb).
void MaybeStoreRecord(GlobalNamespace::BeatmapKey key, int previousGameBest, int score, int misses, int badCuts);

}  // namespace BetterStats
