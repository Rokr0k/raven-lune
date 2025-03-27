#include "App.hpp"
#include "font.hpp"
#include "keys.hpp"
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

using namespace rl;

App::App() : m_window(nullptr), m_renderer(nullptr), m_scene(nullptr) {
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
  Mix_Init(MIX_INIT_OGG | MIX_INIT_OPUS | MIX_INIT_FLAC | MIX_INIT_MP3);
  font::initialise("res/fonts/NotoSansCJK-Regular.ttc");
  keys::load();
  SDL_CreateWindowAndRenderer("Raven Lune", 640, 480, SDL_WINDOW_RESIZABLE,
                              &m_window, &m_renderer);
  SDL_SetRenderLogicalPresentation(m_renderer, 640, 480,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
  SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);

  SDL_AudioSpec audioSpec = {SDL_AUDIO_F32, 2, 48000};
  Mix_OpenAudio(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &audioSpec);
}

App::~App() {
  delete m_scene;

  font::release();

  SDL_DestroyRenderer(m_renderer);
  SDL_DestroyWindow(m_window);

  Mix_CloseAudio();

  Mix_Quit();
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
