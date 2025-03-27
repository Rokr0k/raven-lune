#include "bga.hpp"
#include "image.hpp"
#include "video.hpp"
#include <map>

using namespace rl;

struct BGA {
public:
  union {
    SDL_Texture *image;
    Video *video;
  };
  enum class Type { IMAGE, VIDEO } type;

  BGA() {}

  BGA(SDL_Texture *image) {
    this->image = image;
    type = Type::IMAGE;
  }

  BGA(Video *video) {
    this->video = video;
    type = Type::VIDEO;
  }
};

static std::map<int, BGA> textures;

void bga::load(SDL_Renderer *renderer, int key, const std::string &file) {
  SDL_Surface *img = image::load_image(file);
  if (img) {
    SDL_SetSurfaceColorKey(img, true, SDL_MapSurfaceRGB(img, 0x00, 0x00, 0x00));
    textures[key] = SDL_CreateTextureFromSurface(renderer, img);
    SDL_DestroySurface(img);
  } else {
    textures[key] = new Video(renderer, file);
  }
}

SDL_Texture *bga::get(int key, float time) {
  if (textures.find(key) != textures.end()) {
    switch (textures[key].type) {
    case BGA::Type::IMAGE:
      return textures[key].image;
    case BGA::Type::VIDEO:
      return (*textures[key].video)(time);
    }
  }
  return NULL;
}

void bga::release() {
  for (const std::pair<int, BGA> &a : textures) {
    switch (a.second.type) {
    case BGA::Type::IMAGE:
      SDL_DestroyTexture(a.second.image);
      break;
    case BGA::Type::VIDEO:
      delete a.second.video;
      break;
    }
  }
  textures.clear();
}
