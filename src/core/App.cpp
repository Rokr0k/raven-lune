#include "App.hpp"
#include "audio.hpp"
#include "file.hpp"
#include "font.hpp"
#include "image.hpp"
#include "keys.hpp"
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

using namespace rl;

App::App(Scene *initialScene) {
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS);
  font::initialise("res/fonts/NotoSansCJK-Regular.ttc");
  audio::initialise();
  file::initialise();
  keys::load();
  SDL_CreateWindowAndRenderer("Raven Lune", 640, 480, SDL_WINDOW_RESIZABLE,
                              &window, &renderer);
  SDL_SetRenderLogicalPresentation(renderer, 640, 480,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  scene = initialScene;
  if (scene) {
    scene->initialise(this);
  }
}

App::~App() {
  if (scene) {
    delete scene;
  }
  font::release();
  audio::release();
  file::release();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

int App::loop() {
  SDL_Event event;
  bool fstoggle = false;
  while (true) {
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        return 0;
      case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_F11) {
          fstoggle = !fstoggle;
          SDL_SetWindowFullscreen(window, fstoggle ? SDL_WINDOW_FULLSCREEN : 0);
        }
        if (scene) {
          scene->onkeydown(event.key);
        }
        break;
      case SDL_EVENT_KEY_UP:
        if (scene) {
          scene->onkeyup(event.key);
        }
        break;
      }
    }
    SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
    SDL_RenderClear(renderer);
    if (scene) {
      scene->draw();
    }
    SDL_RenderPresent(renderer);
  }
  return 0;
}

void App::changeScene(Scene *newScene) {
  scene->release();
  delete scene;
  scene = newScene;
  scene->initialise(this);
}
