#pragma once

#include "../core/Scene.hpp"
#include "../core/file.hpp"
#include <bmsparser.hpp>
#include <vector>

namespace rl {
class ListScene : public Scene {
public:
  ListScene(App &app);

  ~ListScene() override;

  void init() override;
  void draw() override;
  void onkeydown(const SDL_KeyboardEvent &event) override;

private:
  FileSystem file;

  bool loaded;
  bool selected;
  bool autoSelected;
  Uint32 timer;
  SDL_Texture *loading;
  SDL_FRect loadingRect;
  SDL_Texture *noCharts;
  SDL_FRect noChartsRect;

  struct info_t {
    SDL_Texture *genre;
    SDL_FRect genreRect;
    SDL_Texture *title;
    SDL_FRect titleRect;
    SDL_Texture *subtitle;
    SDL_FRect subtitleRect;
    SDL_Texture *artist;
    SDL_FRect artistRect;
    SDL_Texture *level;
    SDL_FRect levelRect;
    SDL_Texture *banner;
    SDL_FRect bannerRect;
    SDL_Texture *stagefile;
    SDL_FRect stagefileRect;
    SDL_Texture *filename;
    SDL_FRect filenameRect;

    info_t();

    info_t(const info_t &) = delete;
    info_t &operator=(const info_t &) = delete;

    info_t(info_t &&rhs) noexcept;
    info_t &operator=(info_t &&rhs) noexcept;

    ~info_t();
  };
  std::vector<info_t> infos;
  size_t index;

  static size_t gindex;

  void onload();
};
} // namespace rl
