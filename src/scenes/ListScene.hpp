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
  struct ChartInfo {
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

    ChartInfo();

    ChartInfo(const ChartInfo &) = delete;
    ChartInfo &operator=(const ChartInfo &) = delete;

    ChartInfo(ChartInfo &&rhs) noexcept;
    ChartInfo &operator=(ChartInfo &&rhs) noexcept;

    ~ChartInfo();
  };

  FileSystem m_file;

  bool m_loaded;
  bool m_selected;
  bool m_auto_selected;
  Uint32 m_timer;
  SDL_Texture *m_loading;
  SDL_FRect m_loading_rect;
  SDL_Texture *m_no_charts;
  SDL_FRect m_no_charts_rect;

  std::vector<ChartInfo> m_infos;
  size_t m_index;

  static size_t s_index;

  void onload();
};
} // namespace rl
