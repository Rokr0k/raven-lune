#pragma once

#include "../core/Scene.hpp"
#include "../core/keys.hpp"
#include <vector>

namespace rl {
class KeysScene : public Scene {
public:
  KeysScene(App &app);

  ~KeysScene() override;

  void init() override;
  void draw() override;
  void onkeydown(const SDL_KeyboardEvent &key) override;
  void onkeyup(const SDL_KeyboardEvent &key) override;

private:
  Keys m_keys;

  int m_key_type;
  int m_mode;
  bool m_selected;
  bool m_pressed[27];
  SDL_FRect m_key_rects[27];
  SDL_Color m_key_colors[27];
  std::vector<std::pair<int, int>> m_ranges;
};
} // namespace rl
