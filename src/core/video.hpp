#pragma once

#include <SDL3/SDL.h>
#include <condition_variable>
#include <string>
#include <thread>

extern "C" {
#include <libavutil/frame.h>
}

namespace rl {
class Video {
public:
  Video(SDL_Renderer *renderer, const std::string &file);

  Video(const Video &) = delete;
  Video &operator=(const Video &) = delete;

  ~Video();

  SDL_Texture *get(float time);

private:
  std::thread m_decode_thread;
  std::mutex m_decode_mutex;
  std::condition_variable m_decode_cond;

  bool m_abort;

  float m_timestamp;
  AVFrame m_frame;

  SDL_Texture *m_texture;
};
} // namespace rl
