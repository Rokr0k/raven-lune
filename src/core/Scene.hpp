#pragma once

#include "App.hpp"
#include <SDL3/SDL.h>

namespace rl {
class App;

class Scene {
public:
  Scene(App &app);

  Scene(const Scene &) = delete;
  Scene &operator=(const Scene &) = delete;

  virtual ~Scene() = 0;

  virtual void init();
  virtual void draw();
  virtual void onkeydown(const SDL_KeyboardEvent &key);
  virtual void onkeyup(const SDL_KeyboardEvent &key);

protected:
  App &app() const { return m_app; }

private:
  App &m_app;
};
} // namespace rl
