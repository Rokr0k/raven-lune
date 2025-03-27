#pragma once

#include "video.hpp"
#include <SDL3/SDL.h>
#include <map>

namespace rl {
class BGA {
public:
  BGA();

  BGA(const BGA &) = delete;
  BGA &operator=(const BGA &) = delete;

  ~BGA();

  void load(SDL_Renderer *renderer, int key, const std::string &file);

  SDL_Texture *get(int key, float time);

private:
  class BMP {
  public:
    enum class Type { NONE, IMAGE, VIDEO };

    BMP() : m_type(Type::NONE), m_image(nullptr) {}

    BMP(SDL_Texture *image) : m_type(Type::IMAGE), m_image(image) {}
    BMP(Video *video) : m_type(Type::VIDEO), m_video(video) {}

    BMP(BMP &&rhs) noexcept : m_type(rhs.m_type), m_image(rhs.m_image) {
        rhs.m_image=nullptr;
    }
    BMP &operator=(BMP &&rhs) noexcept {
      std::swap(m_type, rhs.m_type);
      std::swap(m_image, rhs.m_image);

      return *this;
    }

    ~BMP() {
      switch (m_type) {
      case Type::IMAGE:
        SDL_DestroyTexture(m_image);
        break;
      case Type::VIDEO:
        delete m_video;
        break;
      default:
        break;
      }
    }

    Type type() const { return m_type; }

    SDL_Texture *image() const { return m_image; }
    Video *video() const { return m_video; }

  private:
    Type m_type;
    union {
      SDL_Texture *m_image;
      Video *m_video;
    };
  };

  std::map<int, BMP> m_bmps;
};
} // namespace rl
