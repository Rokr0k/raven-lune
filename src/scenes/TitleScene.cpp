#include "TitleScene.hpp"
#include "../core/font.hpp"
#include "ListScene.hpp"

using namespace rl;

void TitleScene::initialise(App *app) {
  Scene::initialise(app);
  float w, h;
  font::loadSize(80);
  font::loadSize(40);
  title = font::renderText(app->renderer, "Raven Lune", 80);
  SDL_GetTextureSize(title, &w, &h);
  titleRect = {320 - (float)w / h * 40, 160, (float)w / h * 80, 80};
  instruction = font::renderText(app->renderer, "Press Space to Start", 40);
  SDL_GetTextureSize(instruction, &w, &h);
  instructionRect = {320 - w / h * 20, 340, w / h * 40, 40};
  font::unloadSize(80);
  font::unloadSize(40);
}

void TitleScene::draw() {
  SDL_RenderTexture(app->renderer, title, NULL, &titleRect);
  SDL_RenderTexture(app->renderer, instruction, NULL, &instructionRect);
}

void TitleScene::onkeydown(SDL_KeyboardEvent key) {
  switch (key.key) {
  case SDLK_SPACE:
    app->changeScene(new ListScene());
    break;
  case SDLK_ESCAPE: {
    SDL_Event event;
    event.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&event);
  } break;
  }
}

void TitleScene::release() {
  SDL_DestroyTexture(title);
  SDL_DestroyTexture(instruction);
}
