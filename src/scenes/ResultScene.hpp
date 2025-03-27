#pragma once

#include "../core/Scene.hpp"

namespace rl {
class ResultScene : public Scene {
public:
  struct Result {
    bool cleared;
    int judge_count[5];
    int max_combo;
    size_t note_count;
  };

  ResultScene(App &app, Result result);

  ~ResultScene() override;

  void init() override;
  void draw() override;
  void onkeydown(const SDL_KeyboardEvent &key) override;

private:
  Result m_result;

  SDL_Texture *m_cleared;
  SDL_FRect m_cleared_rect;
  SDL_Texture *m_max_combo;
  SDL_FRect m_max_combo_rect;
  SDL_Texture *m_judge[5];
  SDL_FRect m_judge_rect[5];
  SDL_Texture *m_rank;
  SDL_FRect m_rank_rect;
};
} // namespace rl
