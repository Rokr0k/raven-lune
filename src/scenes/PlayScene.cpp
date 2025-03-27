#include "PlayScene.hpp"
#include "../core/bga.hpp"
#include "ListScene.hpp"
#include "ResultScene.hpp"
#include <algorithm>
#include <limits>

using namespace rl;

static constexpr float g_judge_line[][5] = {
    {0.008f, 0.024f, 0.040f, 0.200f, 1.000f},
    {0.015f, 0.030f, 0.060f, 0.200f, 1.000f},
    {0.018f, 0.040f, 0.100f, 0.200f, 1.000f},
    {0.021f, 0.060f, 0.120f, 0.200f, 1.000f},
};

PlayScene::PlayScene(App &app, const bms::Chart &chart, bool b_automatic)
    : Scene(app), m_chart(chart), m_automatic(b_automatic) {}

PlayScene::~PlayScene() {
  SDL_DestroyTexture(m_bpm_display);
  SDL_DestroyTexture(m_speed_display);
  if (m_judge_display) {
    SDL_DestroyTexture(m_judge_display);
  }
  if (m_autoplay_display) {
    SDL_DestroyTexture(m_autoplay_display);
  }
}

void PlayScene::init() {
  m_font.load("res/fonts/NotoSansCJK-Regular.ttc");
  m_keys.load();

  for (int i = 0; i < 1296; i++) {
    if (!m_chart.wavs()[i].empty()) {
      m_audio.load_audio(i, m_chart.wavs()[i]);
    }
    if (!m_chart.bmps()[i].empty()) {
      m_bga.load(app().renderer(), i, m_chart.bmps()[i]);
    }
  }

  m_objs.assign(m_chart.objs().begin(), m_chart.objs().end());

  m_note_count =
      std::count_if(m_objs.begin(), m_objs.end(), [](const bms::Obj &a) {
        return a.type() == bms::Obj::Type::NOTE && !a.note().end;
      });

  m_timer = SDL_GetTicks() + 5000;

  m_speed = 4;
  m_speed_display =
      m_font.renderText(app().renderer(),
                        std::to_string(m_speed / 4) + "." +
                            std::to_string(m_speed * 10 / 4 % 10) +
                            std::to_string(m_speed * 100 / 4 % 10),
                        20);
  if (m_chart.type() == bms::Chart::Type::Single) {
    float w, h;
    SDL_GetTextureSize(m_speed_display, &w, &h);
    m_speed_display_rect = {160, 460, w / h * 20, 20};
  } else if (m_chart.type() == bms::Chart::Type::Dual) {
    float w, h;
    SDL_GetTextureSize(m_speed_display, &w, &h);
    m_speed_display_rect = {320, 460, w / h * 20, 20};
  }

  m_combo = 0;
  m_max_combo = 0;
  m_gauge = 20.0f;
  m_judge_count[0] = m_judge_count[1] = m_judge_count[2] = m_judge_count[3] =
      m_judge_count[4] = 0;

  m_judge_time = std::numeric_limits<float>().min();
  m_judge_display = nullptr;

  m_sector_index = 0;

  m_bgas[0] = -1;
  m_bgas[1] = -1;
  m_bgas[2] = 0;
  m_bga_rect = {
      (640 - (m_chart.type() == bms::Chart::Type::Single ? 155 : 315) - 256) *
              0.5f +
          (m_chart.type() == bms::Chart::Type::Single ? 155 : 315),
      (480 - 256) * 0.5f, 256, 256};

  m_bpm_display = m_font.renderText(
      app().renderer(),
      std::to_string((int)m_chart.sectors()[m_sector_index].bpm()).substr(0, 3),
      20);
  if (m_chart.type() == bms::Chart::Type::Single) {
    float w, h;
    SDL_GetTextureSize(m_bpm_display, &w, &h);
    m_bpm_display_rect = {400 - w / h * 10, 450, w / h * 20, 20};
  }
  if (m_chart.type() == bms::Chart::Type::Dual) {
    float w, h;
    SDL_GetTextureSize(m_bpm_display, &w, &h);
    m_bpm_display_rect = {480 - w / h * 10, 450, w / h * 20, 20};
  }

  for (int player = 1; player <= 2; player++) {
    for (int line = 1; line <= 9; line++) {
      m_pressed[{player, line}] = false;
    }
  }

  if (m_chart.type() == bms::Chart::Type::Single) {
    m_gauge_display_rect[0] = {165,
                               430 - 380 * std::min(m_gauge, 80.0f) * 0.01f, 10,
                               380 * std::min(m_gauge, 80.0f) * 0.01f};
    m_gauge_display_rect[1] = {
        165, 126 - 380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f, 10,
        380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f};
  } else if (m_chart.type() == bms::Chart::Type::Dual) {
    m_gauge_display_rect[0] = {325,
                               430 - 380 * std::min(m_gauge, 80.0f) * 0.01f, 10,
                               380 * std::min(m_gauge, 80.0f) * 0.01f};
    m_gauge_display_rect[1] = {
        325, 126 - 380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f, 10,
        380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f};
  }

  m_autoplay_display = nullptr;
  if (m_automatic) {
    float w, h;
    m_autoplay_display = m_font.renderText(app().renderer(), "autoplay", 20);
    SDL_GetTextureSize(m_autoplay_display, &w, &h);
    m_autoplay_display_rect = {77.5f - w / h * 10, 310, w / h * 20, 20};
  }
}

void PlayScene::draw() {
  float m_current_time = ((float)SDL_GetTicks() - (float)m_timer) * 0.001f;
  float current_pos = m_chart.get_pos_from_time(m_current_time);

  constexpr float base_height = 100;

  SDL_SetRenderDrawColor(app().renderer(), 0x80, 0x80, 0xff, 0x80);
  if (m_pressed[{1, 6}]) {
    SDL_FRect rect = {0, 0, 30, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 1}]) {
    SDL_FRect rect = {30, 0, 20, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 2}]) {
    SDL_FRect rect = {50, 0, 15, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 3}]) {
    SDL_FRect rect = {65, 0, 20, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 4}]) {
    SDL_FRect rect = {85, 0, 15, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 5}]) {
    SDL_FRect rect = {100, 0, 20, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 8}]) {
    SDL_FRect rect = {120, 0, 15, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_pressed[{1, 9}]) {
    SDL_FRect rect = {135, 0, 20, 480};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_chart.type() == bms::Chart::Type::Dual) {
    if (m_pressed[{2, 1}]) {
      SDL_FRect rect = {160, 0, 20, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 2}]) {
      SDL_FRect rect = {180, 0, 15, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 3}]) {
      SDL_FRect rect = {195, 0, 20, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 4}]) {
      SDL_FRect rect = {215, 0, 15, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 5}]) {
      SDL_FRect rect = {230, 0, 20, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 8}]) {
      SDL_FRect rect = {250, 0, 15, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 9}]) {
      SDL_FRect rect = {265, 0, 20, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
    if (m_pressed[{2, 6}]) {
      SDL_FRect rect = {285, 0, 30, 480};
      SDL_RenderFillRect(app().renderer(), &rect);
    }
  }

  SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);

  SDL_RenderLine(app().renderer(), 0, 0, 0, 480);
  SDL_RenderLine(app().renderer(), 30, 0, 30, 480);
  SDL_RenderLine(app().renderer(), 50, 0, 50, 480);
  SDL_RenderLine(app().renderer(), 65, 0, 65, 480);
  SDL_RenderLine(app().renderer(), 85, 0, 85, 480);
  SDL_RenderLine(app().renderer(), 100, 0, 100, 480);
  SDL_RenderLine(app().renderer(), 120, 0, 120, 480);
  SDL_RenderLine(app().renderer(), 135, 0, 135, 480);
  SDL_RenderLine(app().renderer(), 155, 0, 155, 480);
  {
    SDL_FRect rect{0, 480 - 5 - base_height, 155, 5};
    SDL_RenderFillRect(app().renderer(), &rect);
  }
  if (m_chart.type() == bms::Chart::Type::Dual) {
    SDL_FRect partition = {155, 0, 5, 480};
    SDL_RenderFillRect(app().renderer(), &partition);
    SDL_RenderLine(app().renderer(), 160, 0, 160, 480);
    SDL_RenderLine(app().renderer(), 180, 0, 180, 480);
    SDL_RenderLine(app().renderer(), 195, 0, 195, 480);
    SDL_RenderLine(app().renderer(), 215, 0, 215, 480);
    SDL_RenderLine(app().renderer(), 230, 0, 230, 480);
    SDL_RenderLine(app().renderer(), 250, 0, 250, 480);
    SDL_RenderLine(app().renderer(), 265, 0, 265, 480);
    SDL_RenderLine(app().renderer(), 285, 0, 285, 480);
    SDL_RenderLine(app().renderer(), 315, 0, 315, 480);

    SDL_FRect rect{160, 480 - 5 - base_height, 155, 5};
    SDL_RenderFillRect(app().renderer(), &rect);
  }

  for (int i = 0; i < 1000; i++) {
    float pos = m_chart.get_pos_from_frac(i);
    float pos_diff = pos - current_pos;
    SDL_RenderLine(app().renderer(), 0,
                   480 * (1 - pos_diff * m_speed * 0.25f) - base_height, 155,
                   480 * (1 - pos_diff * m_speed * 0.25f) - base_height);
    if (m_chart.type() == bms::Chart::Type::Dual) {
      SDL_RenderLine(app().renderer(), 160,
                     480 * (1 - pos_diff * m_speed * 0.25f) - base_height, 315,
                     480 * (1 - pos_diff * m_speed * 0.25f) - base_height);
    }
  }

  bool empty = true;
  for (Obj &obj : m_objs) {
    if (obj.is_executed()) {
      continue;
    }
    empty = false;

    if (obj.type() == bms::Obj::Type::NOTE) {
      float pos_diff = obj.pos() - current_pos;
      SDL_Rect src_rect;
      SDL_FRect dst_rect;
      dst_rect.y = 480 * (1 - pos_diff * m_speed * 0.25f) - 5 - base_height;
      dst_rect.h = 5;
      switch (obj.note().player) {
      case 1:
        switch (obj.note().line) {
        case 6:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0x00, 0x00, 0xff);
          dst_rect.w = 30;
          dst_rect.x = 0;
          break;
        case 1:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 30;
          break;
        case 2:
          SDL_SetRenderDrawColor(app().renderer(), 0x00, 0xff, 0xff, 0xff);
          dst_rect.w = 15;
          dst_rect.x = 50;
          break;
        case 3:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 65;
          break;
        case 4:
          SDL_SetRenderDrawColor(app().renderer(), 0x00, 0xff, 0xff, 0xff);
          dst_rect.w = 15;
          dst_rect.x = 85;
          break;
        case 5:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 100;
          break;
        case 8:
          SDL_SetRenderDrawColor(app().renderer(), 0x00, 0xff, 0xff, 0xff);
          dst_rect.w = 15;
          dst_rect.x = 120;
          break;
        case 9:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 135;
          break;
        }
        break;
      case 2:
        switch (obj.note().line) {
        case 6:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0x00, 0x00, 0xff);
          dst_rect.w = 30;
          dst_rect.x = 285;
          break;
        case 1:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 160;
          break;
        case 2:
          SDL_SetRenderDrawColor(app().renderer(), 0x00, 0xff, 0xff, 0xff);
          dst_rect.w = 15;
          dst_rect.x = 180;
          break;
        case 3:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 195;
          break;
        case 4:
          SDL_SetRenderDrawColor(app().renderer(), 0x00, 0xff, 0xff, 0xff);
          dst_rect.w = 15;
          dst_rect.x = 215;
          break;
        case 5:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 230;
          break;
        case 8:
          SDL_SetRenderDrawColor(app().renderer(), 0x00, 0xff, 0xff, 0xff);
          dst_rect.w = 15;
          dst_rect.x = 250;
          break;
        case 9:
          SDL_SetRenderDrawColor(app().renderer(), 0xff, 0xff, 0xff, 0xff);
          dst_rect.w = 20;
          dst_rect.x = 265;
          break;
        }
        break;
      }
      if (obj.note().end) {
        const bms::Obj &unt = *std::find_if(
            m_objs.crbegin(), m_objs.crend(), [&obj](const bms::Obj &a) {
              return a.type() == bms::Obj::Type::NOTE &&
                     a.note().player == obj.note().player &&
                     a.note().line == obj.note().line && a.pos() < obj.pos();
            });
        dst_rect.h = (obj.pos() - std::max(unt.pos(), current_pos)) * m_speed *
                     0.25f * 480;
        dst_rect.x += 5;
        dst_rect.w -= 10;
      }
      SDL_RenderFillRect(app().renderer(), &dst_rect);
    } else if (obj.type() == bms::Obj::Type::BOMB) {
      float pos_diff = obj.pos() - current_pos;
      SDL_FRect dst_rect;
      dst_rect.y = 480 * (1 - pos_diff * m_speed * 0.25f) - 5 - base_height;
      dst_rect.h = 5;
      SDL_SetRenderDrawColor(app().renderer(), 0xff, 0x80, 0x80, 0xff);
      switch (obj.note().player) {
      case 1:
        switch (obj.note().line) {
        case 6:
          dst_rect.w = 30;
          dst_rect.x = 0;
          break;
        case 1:
          dst_rect.w = 20;
          dst_rect.x = 30;
          break;
        case 2:
          dst_rect.w = 15;
          dst_rect.x = 50;
          break;
        case 3:
          dst_rect.w = 20;
          dst_rect.x = 65;
          break;
        case 4:
          dst_rect.w = 15;
          dst_rect.x = 85;
          break;
        case 5:
          dst_rect.w = 20;
          dst_rect.x = 100;
          break;
        case 8:
          dst_rect.w = 15;
          dst_rect.x = 120;
          break;
        case 9:
          dst_rect.w = 20;
          dst_rect.x = 135;
          break;
        }
        break;
      case 2:
        switch (obj.note().line) {
        case 6:
          dst_rect.w = 30;
          dst_rect.x = 285;
          break;
        case 1:
          dst_rect.w = 20;
          dst_rect.x = 160;
          break;
        case 2:
          dst_rect.w = 15;
          dst_rect.x = 180;
          break;
        case 3:
          dst_rect.w = 20;
          dst_rect.x = 195;
          break;
        case 4:
          dst_rect.w = 15;
          dst_rect.x = 215;
          break;
        case 5:
          dst_rect.w = 20;
          dst_rect.x = 230;
          break;
        case 8:
          dst_rect.w = 15;
          dst_rect.x = 250;
          break;
        case 9:
          dst_rect.w = 20;
          dst_rect.x = 265;
          break;
        }
        break;
      }
      SDL_RenderFillRect(app().renderer(), &dst_rect);
    }

    if (obj.time() > m_current_time) {
      continue;
    }
    switch (obj.type()) {
    case bms::Obj::Type::BGM:
      m_audio.play_audio(obj.bgm().key);
      obj.set_executed(true);
      break;
    case bms::Obj::Type::NOTE:
      if (m_automatic) {
        if (!obj.note().end) {
          keydown(obj.note().player, obj.note().line);
          std::vector<Obj>::iterator iter =
              std::find_if(m_objs.begin(), m_objs.end(), [&obj](const Obj &a) {
                return a.type() == bms::Obj::Type::NOTE &&
                       a.note().player == obj.note().player &&
                       a.note().line == obj.note().line &&
                       a.pos() > obj.pos() && !a.is_executed();
              });
          if (iter == m_objs.end() || !iter->note().end) {
            float a = 0.1f;
            if (iter != m_objs.end()) {
              a = std::min(a, (iter->time() - obj.time()) / 2.0f);
            }
            m_keyup_list.push_back(
                {m_current_time + a, {obj.note().player, obj.note().line}});
          }
        } else {
          keyup(obj.note().player, obj.note().line);
        }
      }
      if (!obj.note().end) {
        if (m_current_time - obj.time() > g_judge_line[m_chart.rank()][3]) {
          judge(JudgeType::POOR);
          obj.set_executed(true);
          std::vector<Obj>::iterator iter =
              std::find_if(m_objs.begin(), m_objs.end(), [&obj](const Obj &a) {
                return a.type() == bms::Obj::Type::NOTE &&
                       a.note().player == obj.note().player &&
                       a.note().line == obj.note().line &&
                       a.pos() > obj.pos() && !a.is_executed();
              });
          if (iter != m_objs.end() && iter->note().end) {
            iter->set_executed(true);
          }
        }
      } else {
        if (m_suspended_judge.find({obj.note().player, obj.note().line}) !=
                m_suspended_judge.end() &&
            m_suspended_judge[{obj.note().player, obj.note().line}] !=
                JudgeType::NONE) {
          judge(m_suspended_judge[{obj.note().player, obj.note().line}]);
        }
        obj.set_executed(true);
      }
      break;
    case bms::Obj::Type::BMP:
      if (obj.bmp().layer >= 0) {
        m_bgas[obj.bmp().layer] = obj.bmp().key;
        m_bga_started_time[obj.bmp().layer] = obj.time();
      } else {
        m_bgas[2] = obj.bmp().key;
        m_bga_started_time[2] = obj.time();
      }
      obj.set_executed(true);
      break;
    case bms::Obj::Type::BOMB:
      if (m_current_time - obj.time() > g_judge_line[m_chart.rank()][2]) {
        obj.set_executed(true);
      }
    case bms::Obj::Type::INVISIBLE:
      obj.set_executed(true);
      break;
    }
  }

  if (m_automatic) {
    for (std::vector<std::pair<float, std::pair<int, int>>>::iterator
             i = m_keyup_list.begin(),
             n = i;
         i != m_keyup_list.end(); i = n) {
      ++n;
      if (i->first < m_current_time) {
        keyup(i->second.first, i->second.second);
        n = m_keyup_list.erase(i);
      }
    }
  }

  size_t prev_sector_index = m_sector_index;
  while (m_sector_index + 1 < m_chart.sectors().size() &&
         (m_chart.sectors()[m_sector_index + 1].time() < m_current_time ||
          m_chart.sectors()[m_sector_index + 1].is_inclusive() &&
              m_chart.sectors()[m_sector_index + 1].time() == m_current_time)) {
    m_sector_index++;
  }
  if (m_sector_index != prev_sector_index) {
    SDL_DestroyTexture(m_bpm_display);
    if (m_chart.sectors()[m_sector_index].bpm() > 0) {
      m_bpm_display = m_font.renderText(
          app().renderer(),
          std::to_string((int)m_chart.sectors()[m_sector_index].bpm())
              .substr(0, 3),
          20);
    } else if (m_sector_index > 0) {
      m_bpm_display = m_font.renderText(
          app().renderer(),
          std::to_string((int)m_chart.sectors()[m_sector_index - 1].bpm())
              .substr(0, 3),
          20);
    } else {
      m_bpm_display = m_font.renderText(app().renderer(), "0", 20);
    }
    if (m_chart.type() == bms::Chart::Type::Single) {
      float w, h;
      SDL_GetTextureSize(m_bpm_display, &w, &h);
      m_bpm_display_rect = {400 - w / h * 10, 450, w / h * 20, 20};
    } else if (m_chart.type() == bms::Chart::Type::Dual) {
      float w, h;
      SDL_GetTextureSize(m_bpm_display, &w, &h);
      m_bpm_display_rect = {480 - w / h * 10, 450, w / h * 20, 20};
    }
  }
  SDL_RenderTexture(app().renderer(), m_bpm_display, nullptr,
                    &m_bpm_display_rect);
  if (m_judge_display) {
    SDL_RenderTexture(app().renderer(), m_judge_display, nullptr,
                      &m_judge_display_rect[0]);
    if (m_chart.type() == bms::Chart::Type::Dual) {
      SDL_RenderTexture(app().renderer(), m_judge_display, nullptr,
                        &m_judge_display_rect[1]);
    }
    if (m_judge_time < m_current_time) {
      SDL_DestroyTexture(m_judge_display);
      m_judge_display = nullptr;
    }
  }
  if (m_automatic) {
    SDL_RenderTexture(app().renderer(), m_autoplay_display, nullptr,
                      &m_autoplay_display_rect);
  }

  if (m_bgas[0] >= 0) {
    SDL_SetRenderDrawColor(app().renderer(), 0x00, 0x00, 0x00, 0xFF);
    SDL_RenderFillRect(app().renderer(), &m_bga_rect);
    SDL_Texture *bmp =
        m_bga.get(m_bgas[0], m_current_time - m_bga_started_time[0]);
    SDL_RenderTexture(app().renderer(), bmp, nullptr, &m_bga_rect);
  }
  if (m_bgas[1] >= 0) {
    SDL_Texture *bmp =
        m_bga.get(m_bgas[1], m_current_time - m_bga_started_time[1]);
    SDL_RenderTexture(app().renderer(), bmp, nullptr, &m_bga_rect);
  }
  if (m_bgas[2] >= 0 && m_current_time < m_judge_time &&
      (m_judge_type == JudgeType::POOR || m_judge_type == JudgeType::GPOOR)) {
    SDL_Texture *bmp =
        m_bga.get(m_bgas[2], m_current_time - m_bga_started_time[2]);
    SDL_RenderTexture(app().renderer(), bmp, nullptr, &m_bga_rect);
  }

  SDL_SetRenderDrawColor(app().renderer(), 0x33, 0xff, 0xff, 0xff);
  SDL_RenderFillRect(app().renderer(), &m_gauge_display_rect[0]);
  SDL_SetRenderDrawColor(app().renderer(), 0xff, 0x33, 0x33, 0xff);
  SDL_RenderFillRect(app().renderer(), &m_gauge_display_rect[1]);

  SDL_RenderTexture(app().renderer(), m_speed_display, nullptr,
                    &m_speed_display_rect);

  if (empty && !m_audio.is_playing_audio()) {
    if (m_automatic) {
      app().change_scene(new ListScene(app()));
    } else {
      app().change_scene(new ResultScene(
          app(), ResultScene::Result{m_gauge > 80,
                                     {m_judge_count[0], m_judge_count[1],
                                      m_judge_count[2], m_judge_count[3],
                                      m_judge_count[4]},
                                     m_max_combo,
                                     m_note_count}));
    }
  }
}

void PlayScene::onkeydown(const SDL_KeyboardEvent &key) {
  if (!key.repeat && !m_automatic) {
    if (m_chart.type() == bms::Chart::Type::Single) {
      if (key.key == m_keys.get(Keys::Type::S_SU) ||
          key.key == m_keys.get(Keys::Type::S_SD)) {
        keydown(1, 6);
      }
      if (key.key == m_keys.get(Keys::Type::S_1)) {
        keydown(1, 1);
      }
      if (key.key == m_keys.get(Keys::Type::S_2)) {
        keydown(1, 2);
      }
      if (key.key == m_keys.get(Keys::Type::S_3)) {
        keydown(1, 3);
      }
      if (key.key == m_keys.get(Keys::Type::S_4)) {
        keydown(1, 4);
      }
      if (key.key == m_keys.get(Keys::Type::S_5)) {
        keydown(1, 5);
      }
      if (key.key == m_keys.get(Keys::Type::S_8)) {
        keydown(1, 8);
      }
      if (key.key == m_keys.get(Keys::Type::S_9)) {
        keydown(1, 9);
      }
    } else if (m_chart.type() == bms::Chart::Type::Dual) {
      if (key.key == m_keys.get(Keys::Type::D1_SU) ||
          key.key == m_keys.get(Keys::Type::D1_SD)) {
        keydown(1, 6);
      }
      if (key.key == m_keys.get(Keys::Type::D1_1)) {
        keydown(1, 1);
      }
      if (key.key == m_keys.get(Keys::Type::D1_2)) {
        keydown(1, 2);
      }
      if (key.key == m_keys.get(Keys::Type::D1_3)) {
        keydown(1, 3);
      }
      if (key.key == m_keys.get(Keys::Type::D1_4)) {
        keydown(1, 4);
      }
      if (key.key == m_keys.get(Keys::Type::D1_5)) {
        keydown(1, 5);
      }
      if (key.key == m_keys.get(Keys::Type::D1_8)) {
        keydown(1, 8);
      }
      if (key.key == m_keys.get(Keys::Type::D1_9)) {
        keydown(1, 9);
      }
      if (key.key == m_keys.get(Keys::Type::D2_SU) ||
          key.key == m_keys.get(Keys::Type::D2_SD)) {
        keydown(2, 6);
      }
      if (key.key == m_keys.get(Keys::Type::D2_1)) {
        keydown(2, 1);
      }
      if (key.key == m_keys.get(Keys::Type::D2_2)) {
        keydown(2, 2);
      }
      if (key.key == m_keys.get(Keys::Type::D2_3)) {
        keydown(2, 3);
      }
      if (key.key == m_keys.get(Keys::Type::D2_4)) {
        keydown(2, 4);
      }
      if (key.key == m_keys.get(Keys::Type::D2_5)) {
        keydown(2, 5);
      }
      if (key.key == m_keys.get(Keys::Type::D2_8)) {
        keydown(2, 8);
      }
      if (key.key == m_keys.get(Keys::Type::D2_9)) {
        keydown(2, 9);
      }
    }
  }
  switch (key.key) {
  case SDLK_UP:
    m_speed = std::min(m_speed + 1, 40);
    SDL_DestroyTexture(m_speed_display);
    m_speed_display =
        m_font.renderText(app().renderer(),
                          std::to_string(m_speed / 4) + "." +
                              std::to_string(m_speed * 10 / 4 % 10) +
                              std::to_string(m_speed * 100 / 4 % 10),
                          20);
    if (m_chart.type() == bms::Chart::Type::Single) {
      float w, h;
      SDL_GetTextureSize(m_speed_display, &w, &h);
      m_speed_display_rect = {160, 460, w / h * 20, 20};
    } else if (m_chart.type() == bms::Chart::Type::Dual) {
      float w, h;
      SDL_GetTextureSize(m_speed_display, &w, &h);
      m_speed_display_rect = {320, 460, w / h * 20, 20};
    }
    break;
  case SDLK_DOWN:
    m_speed = std::max(m_speed - 1, 1);
    SDL_DestroyTexture(m_speed_display);
    m_speed_display =
        m_font.renderText(app().renderer(),
                          std::to_string(m_speed / 4) + "." +
                              std::to_string(m_speed * 10 / 4 % 10) +
                              std::to_string(m_speed * 100 / 4 % 10),
                          20);
    if (m_chart.type() == bms::Chart::Type::Single) {
      float w, h;
      SDL_GetTextureSize(m_speed_display, &w, &h);
      m_speed_display_rect = {160, 460, w / h * 20, 20};
    } else if (m_chart.type() == bms::Chart::Type::Dual) {
      float w, h;
      SDL_GetTextureSize(m_speed_display, &w, &h);
      m_speed_display_rect = {320, 460, w / h * 20, 20};
    }
    break;
  case SDLK_ESCAPE:
    app().change_scene(new ListScene(app()));
    break;
  }
}

void PlayScene::onkeyup(const SDL_KeyboardEvent &key) {
  if (!m_automatic) {
    if (m_chart.type() == bms::Chart::Type::Single) {
      if (key.key == m_keys.get(Keys::Type::S_SU) ||
          key.key == m_keys.get(Keys::Type::S_SD)) {
        keyup(1, 6);
      }
      if (key.key == m_keys.get(Keys::Type::S_1)) {
        keyup(1, 1);
      }
      if (key.key == m_keys.get(Keys::Type::S_2)) {
        keyup(1, 2);
      }
      if (key.key == m_keys.get(Keys::Type::S_3)) {
        keyup(1, 3);
      }
      if (key.key == m_keys.get(Keys::Type::S_4)) {
        keyup(1, 4);
      }
      if (key.key == m_keys.get(Keys::Type::S_5)) {
        keyup(1, 5);
      }
      if (key.key == m_keys.get(Keys::Type::S_8)) {
        keyup(1, 8);
      }
      if (key.key == m_keys.get(Keys::Type::S_9)) {
        keyup(1, 9);
      }
    } else if (m_chart.type() == bms::Chart::Type::Dual) {
      if (key.key == m_keys.get(Keys::Type::D1_SU) ||
          key.key == m_keys.get(Keys::Type::D1_SD)) {
        keyup(1, 6);
      }
      if (key.key == m_keys.get(Keys::Type::D1_1)) {
        keyup(1, 1);
      }
      if (key.key == m_keys.get(Keys::Type::D1_2)) {
        keyup(1, 2);
      }
      if (key.key == m_keys.get(Keys::Type::D1_3)) {
        keyup(1, 3);
      }
      if (key.key == m_keys.get(Keys::Type::D1_4)) {
        keyup(1, 4);
      }
      if (key.key == m_keys.get(Keys::Type::D1_5)) {
        keyup(1, 5);
      }
      if (key.key == m_keys.get(Keys::Type::D1_8)) {
        keyup(1, 8);
      }
      if (key.key == m_keys.get(Keys::Type::D1_9)) {
        keyup(1, 9);
      }
      if (key.key == m_keys.get(Keys::Type::D2_SU) ||
          key.key == m_keys.get(Keys::Type::D2_SD)) {
        keyup(2, 6);
      }
      if (key.key == m_keys.get(Keys::Type::D2_1)) {
        keyup(2, 1);
      }
      if (key.key == m_keys.get(Keys::Type::D2_2)) {
        keyup(2, 2);
      }
      if (key.key == m_keys.get(Keys::Type::D2_3)) {
        keyup(2, 3);
      }
      if (key.key == m_keys.get(Keys::Type::D2_4)) {
        keyup(2, 4);
      }
      if (key.key == m_keys.get(Keys::Type::D2_5)) {
        keyup(2, 5);
      }
      if (key.key == m_keys.get(Keys::Type::D2_8)) {
        keyup(2, 8);
      }
      if (key.key == m_keys.get(Keys::Type::D2_9)) {
        keyup(2, 9);
      }
    }
  }
}

void PlayScene::keydown(int player, int line) {
  m_pressed[{player, line}] = true;
  std::vector<Obj>::iterator iter =
      std::find_if(m_objs.begin(), m_objs.end(), [player, line](const Obj &a) {
        return a.type() == bms::Obj::Type::NOTE && a.note().player == player &&
               a.note().line == line && !a.note().end && !a.is_executed();
      });
  float current_time = ((float)SDL_GetTicks() - (float)m_timer) * 0.001f;
  if (iter != m_objs.end()) {
    Obj &note = *iter;
    JudgeType j = JudgeType::NONE;
    if (std::abs(note.time() - current_time) <
        g_judge_line[m_chart.rank()][0]) {
      j = JudgeType::JUST;
      note.set_executed(true);
    } else if (std::abs(note.time() - current_time) <
               g_judge_line[m_chart.rank()][1]) {
      j = JudgeType::GREAT;
      note.set_executed(true);
    } else if (std::abs(note.time() - current_time) <
               g_judge_line[m_chart.rank()][2]) {
      j = JudgeType::GOOD;
      note.set_executed(true);
    } else if (std::abs(note.time() - current_time) <
               g_judge_line[m_chart.rank()][3]) {
      j = JudgeType::BAD;
      note.set_executed(true);
    } else if (std::abs(note.time() - current_time) <
               g_judge_line[m_chart.rank()][4]) {
      j = JudgeType::GPOOR;
    }
    if (j != JudgeType::NONE) {
      std::vector<Obj>::iterator next =
          std::find_if(iter + 1, m_objs.end(), [player, line](const Obj &a) {
            return a.type() == bms::Obj::Type::NOTE &&
                   a.note().player == player && a.note().line == line &&
                   !a.is_executed();
          });
      if (next != m_objs.end() && next->note().end) {
        m_suspended_judge[{player, line}] = j;
      } else {
        judge(j);
      }
    }
    if (note.is_executed()) {
      m_audio.play_audio(note.note().key);
    } else {
      iter = std::find_if(m_objs.begin(), m_objs.end(),
                          [player, line](const Obj &a) {
                            return a.type() == bms::Obj::Type::BOMB &&
                                   a.misc().player == player &&
                                   a.misc().line == line && !a.is_executed();
                          });
      if (iter != m_objs.end()) {
        Obj &bomb = *iter;
        if (std::abs(note.time() - current_time) <
            g_judge_line[m_chart.rank()][2]) {
          bomb.set_executed(true);
        } else {
          goto none;
        }
      } else {
      none:
        std::vector<Obj>::reverse_iterator riter = std::find_if(
            m_objs.rbegin(), m_objs.rend(), [player, line](const Obj &a) {
              return (a.type() == bms::Obj::Type::NOTE &&
                          a.note().player == player && a.note().line == line ||
                      a.type() == bms::Obj::Type::INVISIBLE &&
                          a.misc().player == player && a.misc().line == line) &&
                     a.is_executed();
            });
        if (riter != m_objs.rend()) {
          switch (riter->type()) {
          case bms::Obj::Type::NOTE:
            m_audio.play_audio(riter->note().key);
            break;
          case bms::Obj::Type::INVISIBLE:
            m_audio.play_audio(riter->misc().key);
            break;
          default:
            break;
          }
        }
      }
    }
  }
}

void PlayScene::keyup(int player, int line) {
  m_pressed[{player, line}] = false;
  std::vector<Obj>::iterator iter = std::find_if(
      m_objs.begin(), m_objs.end(), [&player, &line](const Obj &a) {
        return a.type() == bms::Obj::Type::NOTE && a.note().player == player &&
               a.note().line == line && !a.is_executed();
      });
  float current_time = ((float)SDL_GetTicks() - (float)m_timer) * 0.001f;
  if (iter != m_objs.end() && iter->note().end) {
    Obj &note = *iter;
    if (note.time() - current_time > g_judge_line[m_chart.rank()][2]) {
      judge(JudgeType::POOR);
      std::vector<Obj>::reverse_iterator start =
          std::find_if(m_objs.rbegin(), m_objs.rend(), [&note](const Obj &a) {
            return a.type() == bms::Obj::Type::NOTE &&
                   a.note().player == note.note().player &&
                   a.note().line == note.note().line && a.time() < note.time();
          });
      if (start != m_objs.rend())
        m_audio.stop_audio(start->note().key);
    } else if (m_suspended_judge.find({note.note().player, note.note().line}) !=
                   m_suspended_judge.end() &&
               m_suspended_judge[{note.note().player, note.note().line}] !=
                   JudgeType::NONE) {
      judge(m_suspended_judge[{note.note().player, note.note().line}]);
    }
    note.set_executed(true);
  }
}

void PlayScene::judge(JudgeType j) {
  m_judge_type = j;
  m_judge_time = ((float)SDL_GetTicks() - (float)m_timer) * 0.001f + 1.0f;
  if (m_judge_display) {
    SDL_DestroyTexture(m_judge_display);
  }
  switch (j) {
  case JudgeType::JUST:
    m_combo++;
    m_gauge = std::min(m_gauge + m_chart.total() / m_note_count, 100.0f);
    m_judge_display = m_font.renderText(app().renderer(),
                                        "GREAT " + std::to_string(m_combo), 40);
    SDL_SetTextureColorMod(m_judge_display, 0xcc, 0xcc, 0xcc);
    m_judge_count[0]++;
    break;
  case JudgeType::GREAT:
    m_combo++;
    m_gauge = std::min(m_gauge + m_chart.total() / m_note_count, 100.0f);
    m_judge_display = m_font.renderText(app().renderer(),
                                        "GREAT " + std::to_string(m_combo), 40);
    SDL_SetTextureColorMod(m_judge_display, 0xff, 0xd7, 0x00);
    m_judge_count[1]++;
    break;
  case JudgeType::GOOD:
    m_combo++;
    m_gauge = std::min(m_gauge + m_chart.total() / m_note_count * 0.5f, 100.0f);
    m_judge_display = m_font.renderText(app().renderer(),
                                        "GOOD " + std::to_string(m_combo), 40);
    SDL_SetTextureColorMod(m_judge_display, 0xad, 0xff, 0x2f);
    m_judge_count[2]++;
    break;
  case JudgeType::BAD:
    m_combo = 0;
    m_gauge = std::max(m_gauge - 4, 0.0f);
    m_judge_display = m_font.renderText(app().renderer(), "BAD", 40);
    SDL_SetTextureColorMod(m_judge_display, 0xee, 0x82, 0xee);
    m_judge_count[3]++;
    break;
  case JudgeType::POOR:
    m_combo = 0;
    m_gauge = std::max(m_gauge - 6, 0.0f);
    m_judge_display = m_font.renderText(app().renderer(), "POOR", 40);
    SDL_SetTextureColorMod(m_judge_display, 0xdc, 0x14, 0x3c);
    m_judge_count[4]++;
    break;
  case JudgeType::GPOOR:
    m_gauge = std::max(m_gauge - 2, 0.0f);
    m_judge_display = m_font.renderText(app().renderer(), "POOR", 40);
    SDL_SetTextureColorMod(m_judge_display, 0xdc, 0x14, 0x3c);
    m_judge_count[4]++;
    break;
  default:
    break;
  }
  m_max_combo = std::max(m_max_combo, m_combo);
  float w, h;
  SDL_GetTextureSize(m_judge_display, &w, &h);
  m_judge_display_rect[0] = {77.5f - w / h * 20, 285, w / h * 40, 40};
  if (m_chart.type() == bms::Chart::Type::Dual) {
    m_judge_display_rect[1] = {237.5f - (float)w / h * 20, 285,
                               (float)w / h * 40, 40};
  }

  if (m_chart.type() == bms::Chart::Type::Single) {
    m_gauge_display_rect[0] = {165,
                               430 - 380 * std::min(m_gauge, 80.0f) * 0.01f, 10,
                               380 * std::min(m_gauge, 80.0f) * 0.01f};
    m_gauge_display_rect[1] = {
        165, 126 - 380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f, 10,
        380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f};
  } else if (m_chart.type() == bms::Chart::Type::Dual) {
    m_gauge_display_rect[0] = {325,
                               430 - 380 * std::min(m_gauge, 80.0f) * 0.01f, 10,
                               380 * std::min(m_gauge, 80.0f) * 0.01f};
    m_gauge_display_rect[1] = {
        325, 126 - 380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f, 10,
        380 * (std::max(m_gauge, 80.0f) - 80.0f) * 0.01f};
  }
}
