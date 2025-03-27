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
  PlayScene(App &app, const bms::Chart &chart, bool b_automatic = false);

  ~PlayScene() override;

  void init() override;
  void draw() override;
  void onkeydown(const SDL_KeyboardEvent &key) override;
  void onkeyup(const SDL_KeyboardEvent &key) override;

private:
  class Obj : public bms::Obj {
  public:
    Obj(const bms::Obj &obj) : bms::Obj(obj), m_executed(false) {}

    bool is_executed() const { return m_executed; }
    void set_executed(bool b_executed) { m_executed = b_executed; }

  private:
    bool m_executed;
  };
  enum class JudgeType {
    NONE,
    JUST,
    GREAT,
    GOOD,
    BAD,
    POOR,
    GPOOR,
  };

  Font m_font;
  Keys m_keys;

  Audio m_audio;
  BGA m_bga;

  bms::Chart m_chart;

  std::vector<Obj> m_objs;

  bool m_automatic;
  Uint32 m_timer;

  int m_speed;
  SDL_Texture *m_speed_display;
  SDL_FRect m_speed_display_rect;
  SDL_Texture *m_bpm_display;
  SDL_FRect m_bpm_display_rect;

  float m_judge_time;
  JudgeType m_judge_type;
  SDL_Texture *m_judge_display;
  SDL_FRect m_judge_display_rect[2];

  int m_combo;
  int m_max_combo;

  float m_gauge;
  SDL_FRect m_gauge_display_rect[2];

  int m_judge_count[5];

  size_t m_sector_index;
  std::map<std::pair<int, int>, bool> m_pressed;

  std::map<std::pair<int, int>, JudgeType> m_suspended_judge;

  std::vector<std::pair<float, std::pair<int, int>>> m_keyup_list;

  int m_bgas[3];
  float m_bga_started_time[3];
  SDL_FRect m_bga_rect;

  size_t m_note_count;

  SDL_Texture *m_autoplay_display;
  SDL_FRect m_autoplay_display_rect;

  void keydown(int player, int line);
  void keyup(int player, int line);

  void judge(JudgeType j);
};
} // namespace rl
