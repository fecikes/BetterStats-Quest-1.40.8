#pragma once

#include "GlobalNamespace/ScoreController.hpp"
#include "GlobalNamespace/ScoringElement.hpp"

// A pálya közbeni miss / bad cut számláló. Ugyanazokat a szabályokat követi, mint a BeatSaviorUI:
// a bombák és a lánc elemek (chain) nem számítanak.
namespace BetterStats::Tracker {

void Reset();
// Igaz, ha a számlálók változtak
bool Count(GlobalNamespace::ScoringElement* element);
// A pálya végén még le nem zárt elemek beszámítása
void FlushPending(GlobalNamespace::ScoreController* controller);

int Misses();
int BadCuts();

}  // namespace BetterStats::Tracker
