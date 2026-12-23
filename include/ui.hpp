#pragma once

#include "GlobalNamespace/PauseMenuManager.hpp"
#include "GlobalNamespace/ScoreUIController.hpp"

namespace BetterStats::UI {

// Pause menü: előző legjobb (pontszám, accuracy, rank, miss / bad cut)
void UpdatePauseLabel(GlobalNamespace::PauseMenuManager* menu);

// Játék közben: az aktuális miss / bad cut a score fölött
void CreateLiveLabel(GlobalNamespace::ScoreUIController* controller);
void RefreshLiveLabel();

}  // namespace BetterStats::UI
