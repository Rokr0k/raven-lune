#pragma once

#include "Scene.hpp"
#include <SDL3/SDL.h>

namespace rl {
class Scene;

class App {
private:
  Scene *scene;

public:
  SDL_Window *window;
  SDL_Renderer *renderer;

  App(Scene *initialScene);
  ~App();
  int loop();
  void changeScene(Scene *newScene);
};
} // namespace rl
