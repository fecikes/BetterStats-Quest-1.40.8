#include "tracker.hpp"

#include "main.hpp"

#include "beatsaber-hook/shared/utils/il2cpp-utils.hpp"

#include "GlobalNamespace/BadCutScoringElement.hpp"
#include "GlobalNamespace/MissScoringElement.hpp"
#include "GlobalNamespace/NoteData.hpp"
#include "System/Collections/Generic/List_1.hpp"

using namespace GlobalNamespace;

namespace BetterStats::Tracker {

namespace {

constexpr int kColorNone = -1;       // bomba
// NoteData.ScoringType (1.40.8). FIGYELEM: a 6 (ArcHeadArcTail) SIMA jegyzet, számolni kell.
constexpr int kChainLink = 5;
constexpr int kChainLinkArcHead = 8;

int g_misses = 0;
int g_badCuts = 0;
bool g_flushed = false;

void FlushList(System::Collections::Generic::List_1<ScoringElement*>* list) {
  if (!list) return;
  const int count = list->_size;
  auto items = list->_items;
  for (int i = 0; i < count; i++) Count(items[i]);
}

}  // namespace

void Reset() {
  g_misses = 0;
  g_badCuts = 0;
  g_flushed = false;
}

bool Count(ScoringElement* element) {
  if (!element) return false;
  NoteData* noteData = element->noteData;
  if (!noteData) return false;
  if (noteData->colorType.value__ == kColorNone) return false;
  const int scoringType = noteData->scoringType.value__;
  if (scoringType == kChainLink || scoringType == kChainLinkArcHead) return false;

  if (il2cpp_utils::try_cast<BadCutScoringElement>(element)) {
    g_badCuts++;
    return true;
  }
  if (il2cpp_utils::try_cast<MissScoringElement>(element)) {
    g_misses++;
    return true;
  }
  return false;
}

void FlushPending(ScoreController* controller) {
  if (g_flushed || !controller) return;
  g_flushed = true;
  FlushList(controller->_scoringElementsWithMultiplier);
  FlushList(controller->_sortedScoringElementsWithoutMultiplier);
}

int Misses() { return g_misses; }
int BadCuts() { return g_badCuts; }

}  // namespace BetterStats::Tracker
