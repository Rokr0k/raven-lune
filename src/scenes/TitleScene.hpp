#pragma once

#include "../core/Scene.hpp"

namespace rl {
class TitleScene : public Scene {
public:
  TitleScene(App &app);

  ~TitleScene() override;

  void init() override;
  void draw() override;
  void onkeydown(const SDL_KeyboardEvent &key) override;

private:
  SDL_Texture *m_title;
  SDL_FRect m_title_rect;
  SDL_Texture *m_instruction;
  SDL_FRect m_instruction_rect;
};
} // namespace rl
