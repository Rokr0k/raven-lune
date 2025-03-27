#include "ListScene.hpp"
#include "../core/file.hpp"
#include "../core/font.hpp"
#include "../core/image.hpp"
#include "KeysScene.hpp"
#include "PlayScene.hpp"
#include "TitleScene.hpp"
#include <bmsparser/convert.hpp>

using namespace rl;

std::size_t ListScene::gindex = 0;

ListScene::ListScene(App &app)
    : Scene(app), loaded(false), selected(false), loading(nullptr),
      noCharts(nullptr), index(0) {}

ListScene::~ListScene() {
  gindex = index;
  SDL_DestroyTexture(loading);
  SDL_DestroyTexture(noCharts);
}

void ListScene::init() {
  float w, h;
  loading = font::renderText(app().renderer(), "Loading...", 40);
  SDL_GetTextureSize(loading, &w, &h);
  loadingRect = {0, 0, w / h * 40, 40};
  noCharts = font::renderText(app().renderer(), "No charts available.", 40);
  SDL_GetTextureSize(noCharts, &w, &h);
  noChartsRect = {0, 0, w / h * 40, 40};
}

void ListScene::draw() {
  if (!loaded) {
    loaded = file::loading.wait_for(std::chrono::nanoseconds(1)) ==
             std::future_status::ready;
    SDL_RenderTexture(app().renderer(), loading, NULL, &loadingRect);
    if (loaded) {
      onload();
    }
  } else if (!selected) {
    if (infos.empty()) {
      SDL_RenderTexture(app().renderer(), noCharts, NULL, &noChartsRect);
    } else if (index < infos.size()) {
      SDL_RenderTexture(app().renderer(), infos[index].genre, NULL,
                        &infos[index].genreRect);
      SDL_RenderTexture(app().renderer(), infos[index].title, NULL,
                        &infos[index].titleRect);
      SDL_RenderTexture(app().renderer(), infos[index].subtitle, NULL,
                        &infos[index].subtitleRect);
      SDL_RenderTexture(app().renderer(), infos[index].artist, NULL,
                        &infos[index].artistRect);
      SDL_RenderTexture(app().renderer(), infos[index].level, NULL,
                        &infos[index].levelRect);
      SDL_RenderTexture(app().renderer(), infos[index].banner, NULL,
                        &infos[index].bannerRect);
      SDL_RenderTexture(app().renderer(), infos[index].filename, NULL,
                        &infos[index].filenameRect);
    }
  } else {
    SDL_RenderTexture(app().renderer(), infos[index].stagefile, NULL,
                      &infos[index].stagefileRect);
    if (timer < SDL_GetTicks()) {
      app().change_scene(
          new PlayScene(app(), file::charts[index], autoSelected));
    }
  }
}

void ListScene::onkeydown(const SDL_KeyboardEvent &key) {
  switch (key.key) {
  case SDLK_LEFT:
    if (loaded && !selected) {
      index = (index + infos.size() - 1) % infos.size();
    }
    break;
  case SDLK_RIGHT:
    if (loaded && !selected) {
      index = (index + 1) % infos.size();
    }
    break;
  case SDLK_RETURN:
    if (loaded && !selected && index < infos.size()) {
      selected = true;
      autoSelected = key.mod & SDL_KMOD_SHIFT;
      timer = SDL_GetTicks() + 2000;
    }
    break;
  case SDLK_R:
    if (loaded && !selected) {
      loaded = false;
      file::release();
      file::initialise();
      index = 0;
    }
    break;
  case SDLK_K:
    if (!selected) {
      app().change_scene(new KeysScene(app()));
    }
    break;
  case SDLK_ESCAPE:
    app().change_scene(new TitleScene(app()));
    break;
  }
}

ListScene::info_t::info_t()
    : genre(nullptr), title(nullptr), subtitle(nullptr), artist(nullptr),
      level(nullptr), banner(nullptr), stagefile(nullptr), filename(nullptr) {}

ListScene::info_t::info_t(info_t &&rhs) noexcept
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

ListScene::info_t &ListScene::info_t::operator=(info_t &&rhs) noexcept {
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

ListScene::info_t::~info_t() {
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
  index = gindex;
  font::loadSize(60);
  font::loadSize(40);
  font::loadSize(20);
  for (const bms::Chart *chart : file::charts) {
    info_t info = {};
    float w, h;
    info.genre =
        font::renderText(app().renderer(), bms::sjis_to_utf8(chart->genre), 40);
    SDL_GetTextureSize(info.genre, &w, &h);
    info.genreRect = {20, 20, std::min(w / h * 40, 600.0f), 40};
    info.title =
        font::renderText(app().renderer(), bms::sjis_to_utf8(chart->title), 60);
    SDL_GetTextureSize(info.title, &w, &h);
    info.titleRect = {20, 60, std::min(w / h * 60, 600.0f), 60};
    info.subtitle = font::renderText(app().renderer(),
                                     bms::sjis_to_utf8(chart->subtitle), 40);
    SDL_GetTextureSize(info.subtitle, &w, &h);
    info.subtitleRect = {20, 120, std::min(w / h * 40, 600.0f), 40};
    info.artist = font::renderText(app().renderer(),
                                   bms::sjis_to_utf8(chart->artist), 40);
    SDL_GetTextureSize(info.artist, &w, &h);
    info.artistRect = {20, 160, std::min(w / h * 40, 600.0f), 40};
    info.level = font::renderText(app().renderer(),
                                  std::to_string(chart->playLevel), 60);
    SDL_GetTextureSize(info.level, &w, &h);
    info.levelRect = {20, 200, std::min(w / h * 60, 600.0f), 60};
    info.banner = image::loadImage(app().renderer(), chart->banner);
    info.bannerRect = {0, 480 - 1024.0f / 6, 640, 1024.0f / 6};
    info.stagefile = image::loadImage(app().renderer(), chart->stagefile);
    info.stagefileRect = {0, 0, 640, 480};
    info.filename = font::renderText(app().renderer(), chart->filename, 20);
    SDL_GetTextureSize(info.filename, &w, &h);
    info.filenameRect = {0, 460 - 1024.0f / 6, std::min(w / h * 20, 640.0f),
                         20};
    switch (chart->difficulty) {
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
    infos.push_back(std::move(info));
  }
  font::unloadSize(60);
  font::unloadSize(40);
  font::unloadSize(20);
}
