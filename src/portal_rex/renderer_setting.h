#pragma once

// The Android ports' one "Renderer" row (F4 > Graphics and the launcher's page for the game): Standard, New Vulkan or
// NativeX. The choice is kept in two settings, gpu_backend (the SDK's own renderers) and native_x_renderer
// (NativeXRenderer, https://github.com/Panchovix/NativeXRenderer), so the row is a preset over both. They were two
// rows before, "Renderer" and "Native renderer", of which only one could draw. The settings files stay as they were.

#include <string>
#include <utility>
#include <vector>

#include <rex/cvar.h>

#include "portal_rex/settings_menu.h"

namespace skylanders {

// `recommended_en` / `recommended_de`: the last line of the explanation, which one suits this game.
inline Setting RendererSetting(const std::string& recommended_en, const std::string& recommended_de) {
  const bool has_nativex = rex::cvar::GetFlagInfo("native_x_renderer") != nullptr;  // built in only with a checkout
  Setting s;
  s.en = "Renderer";
  s.de = "Renderer";
  s.help_en =
      "How the game uses this device's graphics chip.\n"
      "Standard: copies the Xbox 360's graphics chip. Tested the most, but slower.\n"
      "New Vulkan (experimental): the fast renderer of the original Core of Light.\n";
  s.help_de =
      "Wie das Spiel den Grafikchip dieses Ger\xC3\xA4ts nutzt.\n"
      "Standard: bildet den Grafikchip der Xbox 360 nach. Am meisten getestet, aber langsamer.\n"
      "Neues Vulkan (experimentell): der schnelle Renderer des originalen Core of Light.\n";
  s.options = {{"standard", "Standard", "Standard"}, {"new_vulkan", "New Vulkan", "Neues Vulkan"}};
  if (has_nativex) {
    s.help_en += "NativeX (experimental): this Android version's second fast renderer, from NativeXRenderer.\n";
    s.help_de +=
        "NativeX (experimentell): der zweite schnelle Renderer dieser Android-Version, aus NativeXRenderer.\n";
    s.options.push_back({"nativex", "NativeX", "NativeX"});
  }
  s.help_en += "\n" + recommended_en;
  s.help_de += "\n" + recommended_de;
  s.restart = true;
  s.current = []() -> std::string {
    // New Vulkan first: with both set it is the one that draws (the games' OnPreSetup).
    if (rex::cvar::GetFlagByName("gpu_backend") == "native") return "new_vulkan";
    return rex::cvar::GetFlagByName("native_x_renderer") == "true" ? "nativex" : "standard";
  };
  s.preset = [has_nativex](const std::string& value) {
    std::vector<std::pair<std::string, std::string>> out{{"gpu_backend", value == "new_vulkan" ? "native" : "any"}};
    if (has_nativex) out.push_back({"native_x_renderer", value == "nativex" ? "true" : "false"});
    return out;
  };
  return s;
}

}  // namespace skylanders
