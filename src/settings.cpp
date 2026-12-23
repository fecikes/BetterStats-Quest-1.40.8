#include "settings.hpp"

#include <exception>
#include <string>

#include "config.hpp"
#include "main.hpp"

#include "bsml/shared/BSML-Lite.hpp"
#include "bsml/shared/BSML.hpp"

#include "HMUI/ViewController.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/RectTransform.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/UI/LayoutElement.hpp"
#include "UnityEngine/Vector2.hpp"

namespace BetterStats {

namespace {

// A BSML görgethető konténerének layout csoportja nem szabályozza a gyerekek magasságát
// (childControlHeight = false), ezért az elem magasságát a saját RectTransform-ja adja. A
// BSML-Lite CreateText ezt 0-ra hagyja, így a fejléc a következő sorra lógott. Fix magasságot adunk.
constexpr float kHeaderHeight = 7.0f;

void AddHeader(const BSML::Lite::TransformWrapper& parent, const std::string& text) {
  auto* label = BSML::Lite::CreateText(parent, text, 4.0f);
  UnityW<UnityEngine::RectTransform> rect = label->get_rectTransform();
  rect->set_sizeDelta(UnityEngine::Vector2{0.0f, kHeaderHeight});
  auto* element = label->get_gameObject()->GetComponent<UnityEngine::UI::LayoutElement*>();
  if (!element) element = label->get_gameObject()->AddComponent<UnityEngine::UI::LayoutElement*>();
  element->set_minHeight(kHeaderHeight);
  element->set_preferredHeight(kHeaderHeight);
}

void Toggle(const BSML::Lite::TransformWrapper& parent, const char* name, bool value, bool Config::*field) {
  BSML::Lite::CreateToggle(parent, name, value, [field](bool v) {
    GetConfig().*field = v;
    SaveConfig();
  });
}

void Slider(const BSML::Lite::TransformWrapper& parent, const char* name, float step, float value, float min,
            float max, float Config::*field) {
  BSML::Lite::CreateSliderSetting(parent, name, step, value, min, max, [field](float v) {
    GetConfig().*field = v;
    SaveConfig();
  });
}

void ViewDidActivate(HMUI::ViewController* vc, bool firstActivation, bool, bool) {
  if (!firstActivation) return;
  try {
    auto* container = BSML::Lite::CreateScrollableSettingsContainer(vc->get_transform());
    auto parent = container->get_transform();
    Config& cfg = GetConfig();

    Toggle(parent, "Enabled", cfg.enabled, &Config::enabled);

    AddHeader(parent, "Pause menu");
    Toggle(parent, "Show accuracy (%)", cfg.showAccuracy, &Config::showAccuracy);
    Toggle(parent, "Show rank", cfg.showRank, &Config::showRank);
    Toggle(parent, "Show best miss / bad cut", cfg.showMissBad, &Config::showMissBad);
    Toggle(parent, "Show below the level bar", cfg.belowLevelBar, &Config::belowLevelBar);
    Slider(parent, "Vertical offset", 0.5f, cfg.offsetY, -30.0f, 30.0f, &Config::offsetY);
    Slider(parent, "Text size", 0.5f, cfg.fontSize, 2.0f, 8.0f, &Config::fontSize);

    AddHeader(parent, "In song: miss / bad cut (above the score)");
    Toggle(parent, "Show miss / bad cut counter", cfg.liveCounts, &Config::liveCounts);
    Slider(parent, "Vertical offset", 0.5f, cfg.liveOffsetY, -30.0f, 30.0f, &Config::liveOffsetY);
    Slider(parent, "Text size", 0.5f, cfg.liveSize, 1.0f, 8.0f, &Config::liveSize);
  } catch (const std::exception& e) {
    ERROR("Failed to build the settings menu: {}", e.what());
  } catch (...) {
    ERROR("Failed to build the settings menu: unknown exception");
  }
}

}  // namespace

void RegisterSettingsMenu() {
  if (!BSML::Register::RegisterSettingsMenu("BetterStats", ViewDidActivate, false)) {
    WARNING("Could not register the settings menu");
  }
}

}  // namespace BetterStats
