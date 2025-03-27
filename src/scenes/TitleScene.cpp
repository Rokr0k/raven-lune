#include "TitleScene.hpp"
#include "../core/font.hpp"
#include "ListScene.hpp"

using namespace rl;

TitleScene::TitleScene(App &app)
    : Scene(app), m_title(nullptr), m_instruction(nullptr) {}

void TitleScene::init() {
  Font font;
  font.load("res/fonts/NotoSansCJK-Regular.ttc");

  float w, h;
  m_title = font.renderText(app().renderer(), "Raven Lune", 80);
  SDL_GetTextureSize(m_title, &w, &h);
  m_title_rect = {320 - (float)w / h * 40, 160, (float)w / h * 80, 80};
  m_instruction = font.renderText(app().renderer(), "Press Space to Start", 40);
  SDL_GetTextureSize(m_instruction, &w, &h);
  m_instruction_rect = {320 - w / h * 20, 340, w / h * 40, 40};
}

TitleScene::~TitleScene() {
  SDL_DestroyTexture(m_title);
  SDL_DestroyTexture(m_instruction);
}

void TitleScene::draw() {
  SDL_RenderTexture(app().renderer(), m_title, nullptr, &m_title_rect);
  SDL_RenderTexture(app().renderer(), m_instruction, nullptr,
                    &m_instruction_rect);
}

void TitleScene::onkeydown(const SDL_KeyboardEvent &key) {
  switch (key.key) {
  case SDLK_SPACE:
    app().change_scene(new ListScene(app()));
    break;
  case SDLK_ESCAPE: {
    SDL_Event event;
    event.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&event);
  } break;
  }
}
