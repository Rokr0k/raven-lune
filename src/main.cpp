#include "core/App.hpp"
#include "scenes/TitleScene.hpp"

int main(int argc, char **argv) {
  rl::App app;
  app.change_scene(new rl::TitleScene(app));
  return app.loop();
}
