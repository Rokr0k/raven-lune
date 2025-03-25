#pragma once

#include <SDL3/SDL.h>
#include <string>

namespace rl {
namespace bga {
void load(SDL_Renderer *renderer, int key, const std::string &file);
SDL_Texture *get(int key, float time);
void release();
} // namespace bga
} // namespace rl
