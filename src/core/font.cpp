#include "font.hpp"
#include <string>

using namespace rl;

Font::Font() : m_font(nullptr) {}

Font::~Font() {
  TTF_CloseFont(m_font);
  TTF_Quit();
}

void Font::load(std::string_view filename) {
  TTF_Init();
  m_font = TTF_OpenFont(std::string(filename).c_str(), 1);
}

SDL_Surface *Font::renderText(std::string_view text, float size) {
  TTF_SetFontSize(m_font, size);
  SDL_Surface *surface = TTF_RenderText_Blended(
      m_font, text.data(), text.length(), {0xff, 0xff, 0xff, 0xff});
  return surface;
}

SDL_Texture *Font::renderText(SDL_Renderer *renderer, std::string_view text,
                              float size) {
  SDL_Surface *surface = renderText(text, size);
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_DestroySurface(surface);
  return texture;
}
