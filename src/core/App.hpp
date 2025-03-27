#pragma once

#include "Scene.hpp"
#include <SDL3/SDL.h>

namespace rl {
class Scene;

class App {
public:
  explicit App();

  App(const App &) = delete;
  App &operator=(const App &) = delete;

  ~App();

  SDL_Window *window() const { return m_window; }
  SDL_Renderer *renderer() const { return m_renderer; }

  int loop();
  void change_scene(Scene *new_scene);

private:
  SDL_Window *m_window;
  SDL_Renderer *m_renderer;

  Scene *m_scene;
};
} // namespace rl
