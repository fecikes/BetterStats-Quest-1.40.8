#include "config.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "main.hpp"

namespace BetterStats {

namespace {

constexpr const char* kConfigDir = "/sdcard/ModData/com.beatgames.beatsaber/Configs";
constexpr const char* kConfigFile = "/sdcard/ModData/com.beatgames.beatsaber/Configs/BetterStats.cfg";

Config g_config;

std::string Trim(const std::string& s) {
  const auto b = s.find_first_not_of(" \t\r\n");
  if (b == std::string::npos) return "";
  const auto e = s.find_last_not_of(" \t\r\n");
  return s.substr(b, e - b + 1);
}

bool ParseBool(const std::string& v, bool fallback) {
  if (v == "1" || v == "true" || v == "yes" || v == "on") return true;
  if (v == "0" || v == "false" || v == "no" || v == "off") return false;
  return fallback;
}

float ParseFloat(const std::string& v, float fallback) {
  char* end = nullptr;
  const float f = std::strtof(v.c_str(), &end);
  if (end == v.c_str()) return fallback;
  return f;
}

}  // namespace

Config& GetConfig() { return g_config; }

void ParseConfig(const std::string& text, Config& out) {
  std::istringstream in(text);
  std::string line;
  while (std::getline(in, line)) {
    line = Trim(line);
    if (line.empty() || line[0] == '#') continue;
    const auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    const std::string key = Trim(line.substr(0, eq));
    const std::string value = Trim(line.substr(eq + 1));
    if (key == "enabled") out.enabled = ParseBool(value, out.enabled);
    else if (key == "showAccuracy") out.showAccuracy = ParseBool(value, out.showAccuracy);
    else if (key == "showRank") out.showRank = ParseBool(value, out.showRank);
    else if (key == "showMissBad") out.showMissBad = ParseBool(value, out.showMissBad);
    else if (key == "belowLevelBar") out.belowLevelBar = ParseBool(value, out.belowLevelBar);
    else if (key == "pauseOffset") out.offsetY = std::clamp(ParseFloat(value, out.offsetY), -30.0f, 30.0f);
    else if (key == "fontSize") out.fontSize = std::clamp(ParseFloat(value, out.fontSize), 2.0f, 8.0f);
    else if (key == "liveCounts") out.liveCounts = ParseBool(value, out.liveCounts);
    else if (key == "liveOffset") out.liveOffsetY = std::clamp(ParseFloat(value, out.liveOffsetY), -30.0f, 30.0f);
    else if (key == "liveSize") out.liveSize = std::clamp(ParseFloat(value, out.liveSize), 1.0f, 8.0f);
  }
}

std::string SerializeConfig(const Config& c) {
  std::ostringstream out;
  out << "# BetterStats settings\n";
  out << "enabled=" << (c.enabled ? 1 : 0) << "\n";
  out << "showAccuracy=" << (c.showAccuracy ? 1 : 0) << "\n";
  out << "showRank=" << (c.showRank ? 1 : 0) << "\n";
  out << "showMissBad=" << (c.showMissBad ? 1 : 0) << "\n";
  out << "belowLevelBar=" << (c.belowLevelBar ? 1 : 0) << "\n";
  out << "pauseOffset=" << c.offsetY << "\n";
  out << "fontSize=" << c.fontSize << "\n";
  out << "liveCounts=" << (c.liveCounts ? 1 : 0) << "\n";
  out << "liveOffset=" << c.liveOffsetY << "\n";
  out << "liveSize=" << c.liveSize << "\n";
  return out.str();
}

void LoadConfig() {
  try {
    std::ifstream in(kConfigFile);
    if (in) {
      std::stringstream buffer;
      buffer << in.rdbuf();
      ParseConfig(buffer.str(), g_config);
    } else {
      SaveConfig();  // első indításkor létrehozzuk az alapértelmezettekkel
    }
  } catch (const std::exception& e) {
    ERROR("Could not load the config: {}", e.what());
  }
}

void SaveConfig() {
  try {
    std::filesystem::create_directories(kConfigDir);
    std::ofstream out(kConfigFile, std::ios::trunc);
    out << SerializeConfig(g_config);
  } catch (const std::exception& e) {
    ERROR("Could not save the config: {}", e.what());
  }
}

}  // namespace BetterStats
