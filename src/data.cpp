#include "data.hpp"

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "main.hpp"

#include "GlobalNamespace/BeatmapCallbacksController.hpp"
#include "GlobalNamespace/BeatmapCharacteristicSO.hpp"
#include "GlobalNamespace/GameSongController.hpp"
#include "GlobalNamespace/PlayerData.hpp"
#include "GlobalNamespace/PlayerDataModel.hpp"
#include "GlobalNamespace/PlayerLevelStatsData.hpp"
#include "GlobalNamespace/ScoreModel.hpp"
#include "UnityEngine/Resources.hpp"

using namespace GlobalNamespace;

namespace BetterStats {

namespace {

constexpr const char* kDataDir = "/sdcard/ModData/com.beatgames.beatsaber/Data/BetterStats";
constexpr const char* kRecordsFile = "/sdcard/ModData/com.beatgames.beatsaber/Data/BetterStats/records.tsv";
constexpr const char* kRankNames[] = {"E", "D", "C", "B", "A", "S", "SS", "SSS"};

struct Record {
  int score = 0;
  int misses = 0;
  int badCuts = 0;
};

std::unordered_map<std::string, Record> g_records;

// levelId \t karakterisztika \t nehézség
std::string KeyString(BeatmapKey key) {
  std::string levelId = key.levelId ? static_cast<std::string>(key.levelId) : std::string();
  std::string characteristic;
  if (key.beatmapCharacteristic && key.beatmapCharacteristic->serializedName) {
    characteristic = static_cast<std::string>(key.beatmapCharacteristic->serializedName);
  }
  return levelId + "\t" + characteristic + "\t" + std::to_string(static_cast<int>(key.difficulty.value__));
}

PlayerLevelStatsData* FindStats(BeatmapKey key) {
  auto models = UnityEngine::Resources::FindObjectsOfTypeAll<PlayerDataModel*>();
  if (!models || models.size() == 0 || !models[0]) return nullptr;
  auto* playerData = models[0]->get_playerData();
  if (!playerData) return nullptr;
  return playerData->TryGetPlayerLevelStatsData(ByRef<BeatmapKey>(key));
}

void SaveRecords() {
  try {
    std::filesystem::create_directories(kDataDir);
    std::ofstream out(kRecordsFile, std::ios::trunc);
    for (const auto& [key, rec] : g_records) {
      out << key << "\t" << rec.score << "\t" << rec.misses << "\t" << rec.badCuts << "\n";
    }
  } catch (const std::exception& e) {
    ERROR("Could not save the records: {}", e.what());
  }
}

}  // namespace

std::string Grouped(int value) {
  std::string s = std::to_string(value);
  for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3) s.insert(static_cast<size_t>(i), ",");
  return s;
}

const char* RankName(int rank) { return (rank >= 0 && rank < 8) ? kRankNames[rank] : ""; }

int MaxScoreOfCurrentBeatmap() {
  auto songs = UnityEngine::Resources::FindObjectsOfTypeAll<GameSongController*>();
  if (!songs || songs.size() == 0 || !songs[0]) return 0;
  auto* callbacks = songs[0]->_beatmapCallbacksController;
  if (!callbacks) return 0;
  auto* beatmapData = callbacks->_beatmapData;
  if (!beatmapData) return 0;
  return ScoreModel::ComputeMaxMultipliedScoreForBeatmap(beatmapData);
}

int StoredHighScore(BeatmapKey key) {
  auto* stats = FindStats(key);
  return stats ? stats->get_highScore() : 0;
}

PrevBest LookupPrevBest(BeatmapKey key) {
  PrevBest result;
  auto* stats = FindStats(key);
  if (!stats || stats->get_highScore() <= 0) return result;

  result.has = true;
  result.score = stats->get_highScore();
  result.rank = static_cast<int32_t>(stats->get_maxRank());

  // A rekord csak akkor érvényes, ha pontosan ahhoz a pontszámhoz tartozik, amit a játék legjobbként
  // tárol (ha más módon, pl. a mod nélkül lett jobb az eredmény, nem mutatunk hibás számokat).
  auto it = g_records.find(KeyString(key));
  if (it != g_records.end() && it->second.score == result.score) {
    result.hasCounts = true;
    result.misses = it->second.misses;
    result.badCuts = it->second.badCuts;
  }
  return result;
}

void LoadRecords() {
  g_records.clear();
  try {
    std::ifstream in(kRecordsFile);
    std::string line;
    while (std::getline(in, line)) {
      std::vector<std::string> parts;
      std::stringstream ss(line);
      std::string part;
      while (std::getline(ss, part, '\t')) parts.push_back(part);
      if (parts.size() != 6) continue;
      Record rec;
      rec.score = std::atoi(parts[3].c_str());
      rec.misses = std::atoi(parts[4].c_str());
      rec.badCuts = std::atoi(parts[5].c_str());
      g_records[parts[0] + "\t" + parts[1] + "\t" + parts[2]] = rec;
    }
    INFO("Loaded {} saved records", g_records.size());
  } catch (const std::exception& e) {
    ERROR("Could not load the records: {}", e.what());
  }
}

void MaybeStoreRecord(BeatmapKey key, int previousGameBest, int score, int misses, int badCuts) {
  const std::string k = KeyString(key);
  int bestSoFar = previousGameBest;
  auto it = g_records.find(k);
  if (it != g_records.end()) bestSoFar = std::max(bestSoFar, it->second.score);
  if (score <= bestSoFar) return;  // nem új legjobb

  g_records[k] = Record{score, misses, badCuts};
  SaveRecords();
  INFO("New best saved: score {} | miss {} | bad cut {}", score, misses, badCuts);
}

}  // namespace BetterStats
