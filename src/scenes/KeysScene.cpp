#include "KeysScene.hpp"
#include "ListScene.hpp"

using namespace rl;

KeysScene::KeysScene(App &app)
    : Scene(app), m_key_type(0), m_mode(0), m_selected(false), m_pressed{},
      m_ranges{{0, 9}, {9, 27}} {}

KeysScene::~KeysScene() { m_keys.save(); }

void KeysScene::init() {
  m_keys.load();

  m_key_rects[0] = {50, 50, 30, 20};
  m_key_rects[1] = {50, 70, 30, 20};
  m_key_rects[2] = {80, 50, 20, 40};
  m_key_rects[3] = {100, 50, 15, 40};
  m_key_rects[4] = {115, 50, 20, 40};
  m_key_rects[5] = {135, 50, 15, 40};
  m_key_rects[6] = {150, 50, 20, 40};
  m_key_rects[7] = {170, 50, 15, 40};
  m_key_rects[8] = {185, 50, 20, 40};

  m_key_rects[9] = {50, 50, 30, 20};
  m_key_rects[10] = {50, 70, 30, 20};
  m_key_rects[11] = {80, 50, 20, 40};
  m_key_rects[12] = {100, 50, 15, 40};
  m_key_rects[13] = {115, 50, 20, 40};
  m_key_rects[14] = {135, 50, 15, 40};
  m_key_rects[15] = {150, 50, 20, 40};
  m_key_rects[16] = {170, 50, 15, 40};
  m_key_rects[17] = {185, 50, 20, 40};
  m_key_rects[18] = {205, 50, 20, 40};
  m_key_rects[19] = {225, 50, 15, 40};
  m_key_rects[20] = {240, 50, 20, 40};
  m_key_rects[21] = {260, 50, 15, 40};
  m_key_rects[22] = {275, 50, 20, 40};
  m_key_rects[23] = {295, 50, 15, 40};
  m_key_rects[24] = {310, 50, 20, 40};
  m_key_rects[25] = {330, 50, 30, 20};
  m_key_rects[26] = {330, 70, 30, 20};

  m_key_colors[0] = m_key_colors[1] = m_key_colors[9] = m_key_colors[10] =
      m_key_colors[25] = m_key_colors[26] = {0xff, 0x00, 0x00};
  m_key_colors[2] = m_key_colors[4] = m_key_colors[6] = m_key_colors[8] =
      m_key_colors[11] = m_key_colors[13] = m_key_colors[15] =
          m_key_colors[17] = m_key_colors[18] = m_key_colors[20] =
              m_key_colors[22] = m_key_colors[24] = {0xff, 0xff, 0xff};
  m_key_colors[3] = m_key_colors[5] = m_key_colors[7] = m_key_colors[12] =
      m_key_colors[14] = m_key_colors[16] = m_key_colors[19] =
          m_key_colors[21] = m_key_colors[23] = {0x00, 0xff, 0xff};
}

void KeysScene::draw() {
  SDL_FRect rect;
  for (int i = m_ranges[m_mode].first; i < m_ranges[m_mode].second; i++) {
    SDL_SetRenderDrawColor(app().renderer(), m_key_colors[i].r,
                           m_key_colors[i].g, m_key_colors[i].b, 0xff);
    SDL_RenderFillRect(app().renderer(), &m_key_rects[i]);
    if (m_pressed[i]) {
      rect = {m_key_rects[i].x + 2, m_key_rects[i].y + 2, m_key_rects[i].w - 4,
              m_key_rects[i].h - 4};
      SDL_SetRenderDrawColor(app().renderer(), 0x80, 0x80, 0x80, 0xff);
      SDL_RenderRect(app().renderer(), &rect);
    }
  }
  if (m_selected) {
    SDL_SetRenderDrawColor(app().renderer(), 0xf, 0xff, 0x00, 0xff);
  } else {
    SDL_SetRenderDrawColor(app().renderer(), 0x00, 0x00, 0x00, 0xff);
  }
  rect = {m_key_rects[m_key_type].x + 5, m_key_rects[m_key_type].y + 5,
          m_key_rects[m_key_type].w - 10, m_key_rects[m_key_type].h - 10};
  SDL_RenderFillRect(app().renderer(), &rect);
}

void KeysScene::onkeydown(const SDL_KeyboardEvent &key) {
  if (m_selected) {
    if (key.key == SDLK_ESCAPE) {
      m_selected = false;
    } else if (key.key != SDLK_UP && key.key != SDLK_DOWN &&
               key.key != SDLK_RETURN && key.key != SDLK_BACKSPACE) {
      m_keys.set((Keys::Type)m_key_type, key.key);
      m_selected = false;
    }
  } else {
    for (int i = m_ranges[m_mode].first; i < m_ranges[m_mode].second; i++) {
      if (key.key == m_keys.get((Keys::Type)i)) {
        m_pressed[i] = true;
        break;
      }
    }
    if (key.key == SDLK_RETURN) {
      m_selected = true;
    }
    if (key.key == SDLK_ESCAPE) {
      app().change_scene(new ListScene(app()));
    }
    if (key.key == SDLK_UP) {
      m_key_type = (m_key_type - m_ranges[m_mode].first + 1) %
                       (m_ranges[m_mode].second - m_ranges[m_mode].first) +
                   m_ranges[m_mode].first;
    }
    if (key.key == SDLK_DOWN) {
      m_key_type = (m_key_type - m_ranges[m_mode].first +
                    m_ranges[m_mode].second - m_ranges[m_mode].first - 1) %
                       (m_ranges[m_mode].second - m_ranges[m_mode].first) +
                   m_ranges[m_mode].first;
    }
    if (key.key == SDLK_BACKSPACE) {
      m_mode = (m_mode + 1) % m_ranges.size();
      m_key_type = m_ranges[m_mode].first;
    }
  }
}

void KeysScene::onkeyup(const SDL_KeyboardEvent &key) {
  if (!m_selected) {
    for (int i = m_ranges[m_mode].first; i < m_ranges[m_mode].second; i++) {
      if (key.key == m_keys.get((Keys::Type)i)) {
        m_pressed[i] = false;
        break;
      }
    }
  }
}
