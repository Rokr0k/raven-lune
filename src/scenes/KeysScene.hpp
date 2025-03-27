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
  Keys keys;

  int keyType;
  int mode;
  bool selected;
  bool pressed[27];
  SDL_FRect keyRects[27];
  SDL_Color keyColors[27];
  std::vector<std::pair<int, int>> ranges;
};
} // namespace rl
