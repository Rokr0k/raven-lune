#include "App.hpp"
#include "audio.hpp"
#include "file.hpp"
#include "font.hpp"
#include "image.hpp"
#include "keys.hpp"
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

using namespace rl;

App::App() : m_window(nullptr), m_renderer(nullptr), m_scene(nullptr) {
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
  font::initialise("res/fonts/NotoSansCJK-Regular.ttc");
  audio::initialise();
  file::initialise();
  keys::load();
  SDL_CreateWindowAndRenderer("Raven Lune", 640, 480, SDL_WINDOW_RESIZABLE,
                              &m_window, &m_renderer);
  SDL_SetRenderLogicalPresentation(m_renderer, 640, 480,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
  SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);
}

App::~App() {
  delete m_scene;

  font::release();
  audio::release();
  file::release();
  SDL_DestroyRenderer(m_renderer);
  SDL_DestroyWindow(m_window);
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
          SDL_SetWindowFullscreen(m_window,
                                  fstoggle ? SDL_WINDOW_FULLSCREEN : 0);
        }
        if (m_scene) {
          m_scene->onkeydown(event.key);
        }
        break;
      case SDL_EVENT_KEY_UP:
        if (m_scene) {
          m_scene->onkeyup(event.key);
        }
        break;
      }
    }
    SDL_SetRenderDrawColor(m_renderer, 0x00, 0x00, 0x00, 0x00);
    SDL_RenderClear(m_renderer);
    if (m_scene) {
      m_scene->draw();
    }
    SDL_RenderPresent(m_renderer);
  }
  return 0;
}

void App::change_scene(Scene *new_scene) {
  delete m_scene;
  m_scene = new_scene;
  m_scene->init();
}
