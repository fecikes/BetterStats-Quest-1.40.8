#include "hooks.hpp"

#include <exception>

#include "config.hpp"
#include "data.hpp"
#include "main.hpp"
#include "tracker.hpp"
#include "ui.hpp"

#include "GlobalNamespace/BeatmapKey.hpp"
#include "GlobalNamespace/BeatmapLevel.hpp"
#include "GlobalNamespace/GameplayModifiers.hpp"
#include "GlobalNamespace/IReadonlyBeatmapData.hpp"
#include "GlobalNamespace/LevelCompletionResults.hpp"
#include "GlobalNamespace/PauseMenuManager.hpp"
#include "GlobalNamespace/ScoreController.hpp"
#include "GlobalNamespace/ScoreUIController.hpp"
#include "GlobalNamespace/ScoringElement.hpp"
#include "GlobalNamespace/SoloFreePlayFlowCoordinator.hpp"

using namespace GlobalNamespace;

// --- Pause menü: előző legjobb felirat ---------------------------------------------------------
MAKE_HOOK_MATCH(PauseMenuManager_ShowMenu, &PauseMenuManager::ShowMenu, void, PauseMenuManager* self) {
  PauseMenuManager_ShowMenu(self);
  try {
    BetterStats::UI::UpdatePauseLabel(self);
  } catch (const std::exception& e) {
    ERROR("Pause label failed: {}", e.what());
  } catch (...) {
    ERROR("Pause label failed: unknown exception");
  }
}

// --- Pálya kezdete: új számlálás ---------------------------------------------------------------
MAKE_HOOK_MATCH(ScoreController_Start, &ScoreController::Start, void, ScoreController* self) {
  BetterStats::Tracker::Reset();
  ScoreController_Start(self);
}

// --- Pálya vége (jelenet bontása): a még le nem zárt elemek beszámítása ------------------------
MAKE_HOOK_MATCH(ScoreController_OnDestroy, &ScoreController::OnDestroy, void, ScoreController* self) {
  BetterStats::Tracker::FlushPending(self);
  ScoreController_OnDestroy(self);
}

// --- Egy jegyzet pontozása lezárult: miss / bad cut számlálás ----------------------------------
// A hook az eredeti ELŐTT olvas, mert az eredeti visszaadja az elemet a pool-nak és nullázza.
MAKE_HOOK_MATCH(ScoreController_DespawnScoringElement, &ScoreController::DespawnScoringElement, void,
                ScoreController* self, ScoringElement* scoringElement) {
  try {
    if (BetterStats::Tracker::Count(scoringElement)) BetterStats::UI::RefreshLiveLabel();
  } catch (...) {
    ERROR("Counting failed: unknown exception");
  }
  ScoreController_DespawnScoringElement(self, scoringElement);
}

// --- Játék közben: élő miss / bad cut a score fölött -------------------------------------------
MAKE_HOOK_MATCH(ScoreUIController_Start, &ScoreUIController::Start, void, ScoreUIController* self) {
  ScoreUIController_Start(self);
  try {
    BetterStats::UI::CreateLiveLabel(self);
  } catch (const std::exception& e) {
    ERROR("Live counter label failed: {}", e.what());
  } catch (...) {
    ERROR("Live counter label failed: unknown exception");
  }
}

// --- Eredmény (solo): az új legjobb mentése a miss / bad cut számokkal --------------------------
MAKE_HOOK_MATCH(SoloFreePlayFlowCoordinator_ProcessLevelCompletionResultsAfterLevelDidFinish,
                &SoloFreePlayFlowCoordinator::ProcessLevelCompletionResultsAfterLevelDidFinish, void,
                SoloFreePlayFlowCoordinator* self, LevelCompletionResults* levelCompletionResults,
                IReadonlyBeatmapData* transformedBeatmapData, BeatmapKey beatmapKey,
                BeatmapLevel* beatmapLevel, GameplayModifiers* modifiers, bool practice) {
  // A játék saját mentése még az eredeti függvényben frissülhet, ezért az eddigi legjobbat előtte olvassuk
  int previousBest = 0;
  try {
    previousBest = BetterStats::StoredHighScore(beatmapKey);
  } catch (...) {
    ERROR("Could not read the previous best");
  }

  SoloFreePlayFlowCoordinator_ProcessLevelCompletionResultsAfterLevelDidFinish(
      self, levelCompletionResults, transformedBeatmapData, beatmapKey, beatmapLevel, modifiers, practice);

  try {
    if (!BetterStats::GetConfig().enabled || practice || !levelCompletionResults) return;
    const bool cleared = levelCompletionResults->levelEndStateType.value__ == 1;  // Cleared
    if (!cleared) return;
    BetterStats::MaybeStoreRecord(beatmapKey, previousBest, levelCompletionResults->modifiedScore,
                                  BetterStats::Tracker::Misses(), BetterStats::Tracker::BadCuts());
  } catch (const std::exception& e) {
    ERROR("Saving the record failed: {}", e.what());
  } catch (...) {
    ERROR("Saving the record failed: unknown exception");
  }
}

namespace BetterStats {

void InstallHooks() {
  INSTALL_HOOK(PaperLogger, PauseMenuManager_ShowMenu);
  INSTALL_HOOK(PaperLogger, ScoreController_Start);
  INSTALL_HOOK(PaperLogger, ScoreController_OnDestroy);
  INSTALL_HOOK(PaperLogger, ScoreController_DespawnScoringElement);
  INSTALL_HOOK(PaperLogger, ScoreUIController_Start);
  INSTALL_HOOK(PaperLogger,
               SoloFreePlayFlowCoordinator_ProcessLevelCompletionResultsAfterLevelDidFinish);
}

}  // namespace BetterStats
