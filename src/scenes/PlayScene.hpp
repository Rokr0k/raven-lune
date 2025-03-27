#pragma once

#include "../core/Scene.hpp"
#include "../core/audio.hpp"
#include "../core/bga.hpp"
#include "../core/font.hpp"
#include "../core/keys.hpp"
#include <bmsparser.hpp>
#include <map>

namespace rl {
class PlayScene : public Scene {
public:
  PlayScene(App &app, const bms::Chart &chart, bool automatic = false);

  ~PlayScene() override;

  void init() override;
  void draw() override;
  void onkeydown(const SDL_KeyboardEvent &key) override;
  void onkeyup(const SDL_KeyboardEvent &key) override;

private:
  class Obj : public bms::Obj {
  public:
    bool executed;
    Obj(const bms::Obj &obj) : bms::Obj(obj), executed(false) {}
  };

  Font font;
  Keys keys;

  Audio audio;
  BGA bga;

  bms::Chart chart;

  std::vector<Obj> objs;

  bool automatic;
  Uint32 timer;

  int speed;
  SDL_Texture *speedDisplay;
  SDL_FRect speedDisplayRect;
  SDL_Texture *bpmDisplay;
  SDL_FRect bpmDisplayRect;

  float judgeTime;
  enum class JudgeType {
    NONE,
    JUST,
    GREAT,
    GOOD,
    BAD,
    POOR,
    GPOOR,
  } judgeType;
  SDL_Texture *judgeDisplay;
  SDL_FRect judgeDisplayRect[2];

  int combo;
  int maxCombo;

  float gauge;
  SDL_FRect gaugeDisplayRect[2];

  int judgeCount[5];

  size_t sectorIdx;
  std::map<std::pair<int, int>, bool> pressed;

  std::map<std::pair<int, int>, JudgeType> suspendedJudge;

  std::vector<std::pair<float, std::pair<int, int>>> keyupList;

  int bgas[3];
  float bgaStarted[3];
  SDL_FRect bgaRect;

  size_t noteCnt;

  SDL_Texture *autoplayDisplay;
  SDL_FRect autoplayDisplayRect;

  void keydown(int player, int line);
  void keyup(int player, int line);

  void judge(JudgeType j);
};
} // namespace rl
