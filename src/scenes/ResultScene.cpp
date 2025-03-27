#include "ResultScene.hpp"
#include "../core/font.hpp"
#include "ListScene.hpp"

using namespace rl;

ResultScene::ResultScene(App &app, Result result)
    : Scene(app), m_result(result), m_cleared(nullptr), m_max_combo(nullptr),
      m_judge{}, m_rank(nullptr) {}

ResultScene::~ResultScene() {
  SDL_DestroyTexture(m_cleared);
  SDL_DestroyTexture(m_max_combo);
  for (int i = 0; i < 5; i++) {
    SDL_DestroyTexture(m_judge[i]);
  }
  SDL_DestroyTexture(m_rank);
}

void ResultScene::init() {
  Font font;
  font.load("res/fonts/NotoSansCJK-Regular.ttc");

  float w, h;
  m_cleared =
      font.renderText(app().renderer(),
                      m_result.cleared ? "Stage Cleared" : "Stage Failed", 50);
  SDL_GetTextureSize(m_cleared, &w, &h);
  m_cleared_rect = {320 - w / h * 25, 30, w / h * 50, 50};
  m_max_combo = font.renderText(
      app().renderer(), "Max Combo: " + std::to_string(m_result.max_combo), 30);
  SDL_GetTextureSize(m_max_combo, &w, &h);
  m_max_combo_rect = {50, 100, w / h * 30, 30};
  std::string judges[5] = {"GREAT", "GREAT", "GOOD", "BAD", "POOR"};
  SDL_Color judge_colors[5] = {{0xcc, 0xcc, 0xcc},
                               {0xff, 0xd7, 0x00},
                               {0xad, 0xff, 0x2f},
                               {0xee, 0x82, 0xee},
                               {0xdc, 0x14, 0x3c}};
  for (int i = 0; i < 5; i++) {
    m_judge[i] = font.renderText(
        app().renderer(),
        judges[i] + ": " + std::to_string(m_result.judge_count[i]), 30);
    SDL_GetTextureSize(m_judge[i], &w, &h);
    m_judge_rect[i] = {50, 140.0f + 30 * i, w / h * 30, 30};
    SDL_SetTextureColorMod(m_judge[i], judge_colors[i].r, judge_colors[i].g,
                           judge_colors[i].b);
  }
  std::string ranks[9] = {"F", "E", "D", "C", "B", "A", "AA", "AAA", "S"};
  if (m_result.note_count > 0) {
    m_rank = font.renderText(
        app().renderer(),
        ranks[(m_result.judge_count[0] * 2 + m_result.judge_count[1]) * 9 /
              (m_result.note_count * 2)],
        160);
  } else {
    m_rank = font.renderText(app().renderer(), "?", 160);
  }
  SDL_GetTextureSize(m_rank, &w, &h);
  m_rank_rect = {590 - w / h * 160, 100, w / h * 160, 160};
}

void ResultScene::draw() {
  SDL_RenderTexture(app().renderer(), m_cleared, nullptr, &m_cleared_rect);
  SDL_RenderTexture(app().renderer(), m_max_combo, nullptr, &m_max_combo_rect);
  for (int i = 0; i < 5; i++) {
    SDL_RenderTexture(app().renderer(), m_judge[i], nullptr, &m_judge_rect[i]);
  }
  SDL_RenderTexture(app().renderer(), m_rank, nullptr, &m_rank_rect);
}

void ResultScene::onkeydown(const SDL_KeyboardEvent &key) {
  if (key.key == SDLK_RETURN) {
    app().change_scene(new ListScene(app()));
  }
}
