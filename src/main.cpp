#include "core/App.hpp"
#include "scenes/TitleScene.hpp"

int main(int argc, char **argv) {
  rl::App app(new rl::TitleScene());
  return app.loop();
}
