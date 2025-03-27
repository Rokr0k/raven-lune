#pragma once

#include <SDL3/SDL.h>
#include <string_view>

namespace rl {
namespace font {
void initialise(std::string_view file);
void loadSize(int size);
void unloadSize(int size);
SDL_Surface *renderText(std::string_view text, int size);
SDL_Texture *renderText(SDL_Renderer *renderer, std::string_view text,
                        int size);
void release();
} // namespace font
} // namespace rl
