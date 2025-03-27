#include "ResultScene.hpp"
#include "../core/font.hpp"
#include "ListScene.hpp"

using namespace rl;

ResultScene::ResultScene(App &app, Result result)
    : Scene(app), result(result), cleared(nullptr), maxCombo(nullptr), judge{},
      rank(nullptr) {}

ResultScene::~ResultScene() {
  SDL_DestroyTexture(cleared);
  SDL_DestroyTexture(maxCombo);
  for (int i = 0; i < 5; i++) {
    SDL_DestroyTexture(judge[i]);
  }
  SDL_DestroyTexture(rank);
}

void ResultScene::init() {
  Font font;
  font.load("res/fonts/NotoSansCJK-Regular.ttc");

  float w, h;
  cleared = font.renderText(
      app().renderer(), result.cleared ? "Stage Cleared" : "Stage Failed", 50);
  SDL_GetTextureSize(cleared, &w, &h);
  clearedRect = {320 - w / h * 25, 30, w / h * 50, 50};
  maxCombo = font.renderText(
      app().renderer(), "Max Combo: " + std::to_string(result.maxCombo), 30);
  SDL_GetTextureSize(maxCombo, &w, &h);
  maxComboRect = {50, 100, w / h * 30, 30};
  std::string judges[5] = {"GREAT", "GREAT", "GOOD", "BAD", "POOR"};
  SDL_Color judgeColors[5] = {{0xcc, 0xcc, 0xcc},
                              {0xff, 0xd7, 0x00},
                              {0xad, 0xff, 0x2f},
                              {0xee, 0x82, 0xee},
                              {0xdc, 0x14, 0x3c}};
  for (int i = 0; i < 5; i++) {
    judge[i] = font.renderText(
        app().renderer(),
        judges[i] + ": " + std::to_string(result.judgeCount[i]), 30);
    SDL_GetTextureSize(judge[i], &w, &h);
    judgeRect[i] = {50, 140.0f + 30 * i, w / h * 30, 30};
    SDL_SetTextureColorMod(judge[i], judgeColors[i].r, judgeColors[i].g,
                           judgeColors[i].b);
  }
  std::string ranks[9] = {"F", "E", "D", "C", "B", "A", "AA", "AAA", "S"};
  if (result.noteCount > 0) {
    rank = font.renderText(
        app().renderer(),
        ranks[(result.judgeCount[0] * 2 + result.judgeCount[1]) * 9 /
              (result.noteCount * 2)],
        160);
  } else {
    rank = font.renderText(app().renderer(), "?", 160);
  }
  SDL_GetTextureSize(rank, &w, &h);
  rankRect = {590 - w / h * 160, 100, w / h * 160, 160};
}

void ResultScene::draw() {
  SDL_RenderTexture(app().renderer(), cleared, NULL, &clearedRect);
  SDL_RenderTexture(app().renderer(), maxCombo, NULL, &maxComboRect);
  for (int i = 0; i < 5; i++) {
    SDL_RenderTexture(app().renderer(), judge[i], NULL, &judgeRect[i]);
  }
  SDL_RenderTexture(app().renderer(), rank, NULL, &rankRect);
}

void ResultScene::onkeydown(const SDL_KeyboardEvent &key) {
  if (key.key == SDLK_RETURN) {
    app().change_scene(new ListScene(app()));
  }
}
