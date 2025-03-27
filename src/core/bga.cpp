#include "bga.hpp"
#include "image.hpp"

using namespace rl;

BGA::BGA() {}

BGA::~BGA() {}

void BGA::load(SDL_Renderer *renderer, int key, const std::string &file) {
  SDL_Surface *img = image::load_image(file);
  if (img) {
    SDL_SetSurfaceColorKey(img, true, SDL_MapSurfaceRGB(img, 0x00, 0x00, 0x00));
    m_bmps[key] = SDL_CreateTextureFromSurface(renderer, img);
    SDL_DestroySurface(img);
  } else {
    m_bmps[key] = new Video(renderer, file);
  }
}

SDL_Texture *BGA::get(int key, float time) {
  if (m_bmps.find(key) != m_bmps.end()) {
    switch (m_bmps[key].type()) {
    case BMP::Type::IMAGE:
      return m_bmps[key].image();
    case BMP::Type::VIDEO:
      return m_bmps[key].video()->get(time);
    default:
      return nullptr;
    }
  }
  return nullptr;
}
