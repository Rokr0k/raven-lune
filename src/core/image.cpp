#include "image.hpp"
#include "file.hpp"
#include <SDL3_image/SDL_image.h>

using namespace rl;

SDL_Surface *image::load_image(std::string_view file) {
  for (const std::string &i : FileSystem::get_alt_files(file)) {
    SDL_Surface *img = IMG_Load(i.c_str());
    if (img) {
      return img;
    }
  }
  return nullptr;
}

SDL_Texture *image::load_image(SDL_Renderer *renderer, std::string_view file) {
  SDL_Surface *surface = load_image(file);
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_DestroySurface(surface);
  return texture;
}
