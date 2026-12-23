#include "ui.hpp"

#include <cstdio>
#include <string>

#include "config.hpp"
#include "data.hpp"
#include "main.hpp"
#include "tracker.hpp"

#include "GlobalNamespace/BeatmapKey.hpp"
#include "GlobalNamespace/LevelBar.hpp"
#include "GlobalNamespace/PlayerLevelStatsData.hpp"
#include "TMPro/FontStyles.hpp"
#include "TMPro/TextAlignmentOptions.hpp"
#include "TMPro/TextMeshProUGUI.hpp"
#include "TMPro/TextOverflowModes.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/RectTransform.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/Vector2.hpp"

#include "beatsaber-hook/shared/utils/typedefs.h"
#include "bsml/shared/BSML-Lite.hpp"

using namespace GlobalNamespace;

namespace BetterStats::UI {

namespace {

// A feliratok a szülő elemükhöz (pályainfó sáv, score) képest vannak pozicionálva, így nem kell a
// játék abszolút méreteit ismerni. Pályánként újraépülnek, a régi példány megsemmisül (a SafePtrUnity
// ilyenkor false-t ad), ilyenkor újat készítünk.
// FONTOS: sima UnityW globálisban nem elég. A GC nem látja, ezért a megsemmisült objektum címe
// újrahasznosulhat, és a mod egy idegen feliratot írna át.
SafePtrUnity<TMPro::TextMeshProUGUI> g_pauseLabel;
SafePtrUnity<TMPro::TextMeshProUGUI> g_liveLabel;

TMPro::TextMeshProUGUI* NewLabel(const BSML::Lite::TransformWrapper& parent) {
  auto* label = BSML::Lite::CreateText(parent, "", TMPro::FontStyles::Normal, 4.0f);
  label->set_enableWordWrapping(false);
  label->set_overflowMode(TMPro::TextOverflowModes::Overflow);
  label->set_alignment(TMPro::TextAlignmentOptions::Center);
  return label;
}

// A szülő fölé (below = false) vagy alá (below = true) igazítva
void Place(TMPro::TextMeshProUGUI* label, bool below, float offsetY, float fontSize) {
  UnityW<UnityEngine::RectTransform> rect = label->get_rectTransform();
  const float anchorY = below ? 0.0f : 1.0f;
  rect->set_anchorMin(UnityEngine::Vector2{0.5f, anchorY});
  rect->set_anchorMax(UnityEngine::Vector2{0.5f, anchorY});
  rect->set_pivot(UnityEngine::Vector2{0.5f, below ? 1.0f : 0.0f});
  rect->set_sizeDelta(UnityEngine::Vector2{100.0f, 8.0f});
  const float gap = below ? -1.0f : 1.0f;
  rect->set_anchoredPosition(UnityEngine::Vector2{0.0f, gap + offsetY});
  label->set_fontSize(fontSize);
}

void HideLabel(SafePtrUnity<TMPro::TextMeshProUGUI>& label) {
  if (label) label->get_gameObject()->SetActive(false);
}

std::string PercentText(int score, int maxScore) {
  char buffer[32];
  std::snprintf(buffer, sizeof(buffer), "%.2f%%", static_cast<double>(score) * 100.0 / maxScore);
  return buffer;
}

std::string CountsText(int misses, int badCuts) {
  return "Miss " + std::to_string(misses) + "  |  Bad cut " + std::to_string(badCuts);
}

}  // namespace

// --- Pause menü -------------------------------------------------------------------------------
void UpdatePauseLabel(PauseMenuManager* menu) {
  const Config& cfg = GetConfig();
  if (!cfg.enabled) {
    HideLabel(g_pauseLabel);
    return;
  }
  auto* initData = menu->_initData;
  auto* bar = menu->_levelBar.ptr();
  if (!initData || !bar || !initData->showLevelBar) {
    HideLabel(g_pauseLabel);
    return;
  }

  // Még nincs mentett pontszám: nem írunk ki semmit
  PrevBest prev = LookupPrevBest(initData->beatmapKey);
  if (!prev.has) {
    HideLabel(g_pauseLabel);
    return;
  }

  std::string text = "Previous best: " + Grouped(prev.score);
  if (cfg.showAccuracy) {
    const int maxScore = MaxScoreOfCurrentBeatmap();
    if (maxScore > 0) text += "  |  " + PercentText(prev.score, maxScore);
  }
  if (cfg.showRank && prev.rank >= 0 && prev.rank < 8) {
    text += "  |  ";
    text += RankName(prev.rank);
  }
  if (cfg.showMissBad && prev.hasCounts) {
    text += "\n" + CountsText(prev.misses, prev.badCuts);
  }

  if (!g_pauseLabel) g_pauseLabel = NewLabel(bar->get_transform());
  g_pauseLabel->set_text(text);
  const float baseY = cfg.belowLevelBar ? 0.0f : kPauseBaseY;
  Place(g_pauseLabel.ptr(), cfg.belowLevelBar, baseY + cfg.offsetY, cfg.fontSize);
  g_pauseLabel->get_gameObject()->SetActive(true);
}

// --- Játék közben: élő miss / bad cut a score fölött ------------------------------------------
void CreateLiveLabel(ScoreUIController* controller) {
  const Config& cfg = GetConfig();
  if (!cfg.enabled || !cfg.liveCounts) return;
  auto* anchor = controller->_scoreText.ptr();
  if (!anchor) return;

  g_liveLabel = NewLabel(anchor->get_transform());
  Place(g_liveLabel.ptr(), false, kLiveBaseY + cfg.liveOffsetY, cfg.liveSize);
  RefreshLiveLabel();
}

void RefreshLiveLabel() {
  if (!g_liveLabel) return;
  g_liveLabel->set_text(CountsText(Tracker::Misses(), Tracker::BadCuts()));
}

}  // namespace BetterStats::UI
