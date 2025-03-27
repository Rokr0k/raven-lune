#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string_view>

namespace rl {
class Font {
public:
  Font();

  Font(const Font &) = delete;
  Font &operator=(const Font &) = delete;

  ~Font();

  void load(std::string_view filename);

  SDL_Surface *renderText(std::string_view text, float size);
  SDL_Texture *renderText(SDL_Renderer *renderer, std::string_view text,
                          float size);

private:
  TTF_Font *m_font;
};
} // namespace rl
