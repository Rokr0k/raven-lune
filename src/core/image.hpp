#pragma once

#include <SDL3/SDL.h>
#include <string_view>

namespace rl {
namespace image {
SDL_Surface *load_image(std::string_view file);
SDL_Texture *load_image(SDL_Renderer *renderer, std::string_view file);
} // namespace image
} // namespace rl
