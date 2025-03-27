#include "ListScene.hpp"
#include "../core/file.hpp"
#include "../core/font.hpp"
#include "../core/image.hpp"
#include "KeysScene.hpp"
#include "PlayScene.hpp"
#include "TitleScene.hpp"
#include <bmsparser/convert.hpp>

using namespace rl;

std::size_t ListScene::s_index = 0;

ListScene::ListScene(App &app)
    : Scene(app), m_loaded(false), m_selected(false), m_loading(nullptr),
      m_no_charts(nullptr), m_index(0) {}

ListScene::~ListScene() {
  s_index = m_index;
  SDL_DestroyTexture(m_loading);
  SDL_DestroyTexture(m_no_charts);
}

void ListScene::init() {
  m_file.load(SDL_GetBasePath());

  Font font;
  font.load("res/fonts/NotoSansCJK-Regular.ttc");

  float w, h;
  m_loading = font.renderText(app().renderer(), "Loading...", 40);
  SDL_GetTextureSize(m_loading, &w, &h);
  m_loading_rect = {0, 0, w / h * 40, 40};
  m_no_charts = font.renderText(app().renderer(), "No charts available.", 40);
  SDL_GetTextureSize(m_no_charts, &w, &h);
  m_no_charts_rect = {0, 0, w / h * 40, 40};
}

void ListScene::draw() {
  if (!m_loaded) {
    m_loaded = m_file.is_loading();
    SDL_RenderTexture(app().renderer(), m_loading, nullptr, &m_loading_rect);
    if (m_loaded) {
      onload();
    }
  } else if (!m_selected) {
    if (m_infos.empty()) {
      SDL_RenderTexture(app().renderer(), m_no_charts, nullptr,
                        &m_no_charts_rect);
    } else if (m_index < m_infos.size()) {
      SDL_RenderTexture(app().renderer(), m_infos[m_index].genre, nullptr,
                        &m_infos[m_index].genreRect);
      SDL_RenderTexture(app().renderer(), m_infos[m_index].title, nullptr,
                        &m_infos[m_index].titleRect);
      SDL_RenderTexture(app().renderer(), m_infos[m_index].subtitle, nullptr,
                        &m_infos[m_index].subtitleRect);
      SDL_RenderTexture(app().renderer(), m_infos[m_index].artist, nullptr,
                        &m_infos[m_index].artistRect);
      SDL_RenderTexture(app().renderer(), m_infos[m_index].level, nullptr,
                        &m_infos[m_index].levelRect);
      SDL_RenderTexture(app().renderer(), m_infos[m_index].banner, nullptr,
                        &m_infos[m_index].bannerRect);
      SDL_RenderTexture(app().renderer(), m_infos[m_index].filename, nullptr,
                        &m_infos[m_index].filenameRect);
    }
  } else {
    SDL_RenderTexture(app().renderer(), m_infos[m_index].stagefile, nullptr,
                      &m_infos[m_index].stagefileRect);
    if (m_timer < SDL_GetTicks()) {
      app().change_scene(
          new PlayScene(app(), m_file.charts()[m_index], m_auto_selected));
    }
  }
}

void ListScene::onkeydown(const SDL_KeyboardEvent &key) {
  switch (key.key) {
  case SDLK_LEFT:
    if (m_loaded && !m_selected) {
      m_index = (m_index + m_infos.size() - 1) % m_infos.size();
    }
    break;
  case SDLK_RIGHT:
    if (m_loaded && !m_selected) {
      m_index = (m_index + 1) % m_infos.size();
    }
    break;
  case SDLK_RETURN:
    if (m_loaded && !m_selected && m_index < m_infos.size()) {
      m_selected = true;
      m_auto_selected = key.mod & SDL_KMOD_SHIFT;
      m_timer = SDL_GetTicks() + 2000;
    }
    break;
  case SDLK_R:
    if (m_loaded && !m_selected) {
      m_loaded = false;
      m_file.load(SDL_GetBasePath());
      m_index = 0;
    }
    break;
  case SDLK_K:
    if (!m_selected) {
      app().change_scene(new KeysScene(app()));
    }
    break;
  case SDLK_ESCAPE:
    app().change_scene(new TitleScene(app()));
    break;
  }
}

ListScene::ChartInfo::ChartInfo()
    : genre(nullptr), title(nullptr), subtitle(nullptr), artist(nullptr),
      level(nullptr), banner(nullptr), stagefile(nullptr), filename(nullptr) {}

ListScene::ChartInfo::ChartInfo(ChartInfo &&rhs) noexcept
    : genre(rhs.genre), genreRect(rhs.genreRect), title(rhs.title),
      titleRect(rhs.titleRect), subtitle(rhs.subtitle),
      subtitleRect(rhs.subtitleRect), artist(rhs.artist),
      artistRect(rhs.artistRect), level(rhs.level), levelRect(rhs.levelRect),
      banner(rhs.banner), bannerRect(rhs.bannerRect), stagefile(rhs.stagefile),
      stagefileRect(rhs.stagefileRect), filename(rhs.filename),
      filenameRect(rhs.filenameRect) {
  rhs.genre = nullptr;
  rhs.title = nullptr;
  rhs.subtitle = nullptr;
  rhs.artist = nullptr;
  rhs.level = nullptr;
  rhs.banner = nullptr;
  rhs.stagefile = nullptr;
  rhs.filename = nullptr;
}

ListScene::ChartInfo &
ListScene::ChartInfo::operator=(ChartInfo &&rhs) noexcept {
  std::swap(genre, rhs.genre);
  genreRect = rhs.genreRect;
  std::swap(title, rhs.title);
  titleRect = rhs.titleRect;
  std::swap(subtitle, rhs.subtitle);
  subtitleRect = rhs.subtitleRect;
  std::swap(artist, rhs.artist);
  artistRect = rhs.artistRect;
  std::swap(level, rhs.level);
  levelRect = rhs.levelRect;
  std::swap(banner, rhs.banner);
  bannerRect = rhs.bannerRect;
  std::swap(stagefile, rhs.stagefile);
  stagefileRect = rhs.stagefileRect;
  std::swap(filename, rhs.filename);
  filenameRect = rhs.filenameRect;

  return *this;
}

ListScene::ChartInfo::~ChartInfo() {
  SDL_DestroyTexture(genre);
  SDL_DestroyTexture(title);
  SDL_DestroyTexture(subtitle);
  SDL_DestroyTexture(artist);
  SDL_DestroyTexture(level);
  SDL_DestroyTexture(banner);
  SDL_DestroyTexture(stagefile);
  SDL_DestroyTexture(filename);
}

void ListScene::onload() {
  Font font;
  font.load("res/fonts/NotoSansCJK-Regular.ttc");

  m_index = s_index;
  for (const bms::Chart &chart : m_file.charts()) {
    ChartInfo info = {};
    float w, h;
    info.genre =
        font.renderText(app().renderer(), bms::sjis_to_utf8(chart.genre()), 40);
    SDL_GetTextureSize(info.genre, &w, &h);
    info.genreRect = {20, 20, std::min(w / h * 40, 600.0f), 40};
    info.title =
        font.renderText(app().renderer(), bms::sjis_to_utf8(chart.title()), 60);
    SDL_GetTextureSize(info.title, &w, &h);
    info.titleRect = {20, 60, std::min(w / h * 60, 600.0f), 60};
    info.subtitle = font.renderText(app().renderer(),
                                    bms::sjis_to_utf8(chart.subtitle()), 40);
    SDL_GetTextureSize(info.subtitle, &w, &h);
    info.subtitleRect = {20, 120, std::min(w / h * 40, 600.0f), 40};
    info.artist = font.renderText(app().renderer(),
                                  bms::sjis_to_utf8(chart.artist()), 40);
    SDL_GetTextureSize(info.artist, &w, &h);
    info.artistRect = {20, 160, std::min(w / h * 40, 600.0f), 40};
    info.level = font.renderText(app().renderer(),
                                 std::to_string(chart.playLevel()), 60);
    SDL_GetTextureSize(info.level, &w, &h);
    info.levelRect = {20, 200, std::min(w / h * 60, 600.0f), 60};
    info.banner = image::load_image(app().renderer(), chart.banner());
    info.bannerRect = {0, 480 - 1024.0f / 6, 640, 1024.0f / 6};
    info.stagefile = image::load_image(app().renderer(), chart.stagefile());
    info.stagefileRect = {0, 0, 640, 480};
    info.filename = font.renderText(app().renderer(), chart.filename(), 20);
    SDL_GetTextureSize(info.filename, &w, &h);
    info.filenameRect = {0, 460 - 1024.0f / 6, std::min(w / h * 20, 640.0f),
                         20};
    switch (chart.difficulty()) {
    case 0:
      SDL_SetTextureColorMod(info.level, 0x80, 0xff, 0x80);
      break;
    case 1:
      SDL_SetTextureColorMod(info.level, 0x80, 0x80, 0xff);
      break;
    case 2:
      SDL_SetTextureColorMod(info.level, 0xff, 0xff, 0x80);
      break;
    case 3:
      SDL_SetTextureColorMod(info.level, 0xff, 0x80, 0x80);
      break;
    case 4:
      SDL_SetTextureColorMod(info.level, 0xff, 0x80, 0xff);
      break;
    case 5:
      SDL_SetTextureColorMod(info.level, 0xff, 0x00, 0x00);
      break;
    }
    m_infos.push_back(std::move(info));
  }
}
