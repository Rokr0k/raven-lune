#pragma once

#include <SDL3/SDL.h>
#include <string>

namespace rl {
namespace image {
SDL_Surface *load_image(const std::string &file);
SDL_Texture *load_image(SDL_Renderer *renderer, const std::string &file);
} // namespace image
} // namespace rl
