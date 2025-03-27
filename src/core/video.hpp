#pragma once

#include <SDL3/SDL.h>
#include <string>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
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
  SDL_Texture *m_texture;
  AVFormatContext *m_format_ctx;
  int m_stream_index;
  AVCodecContext *m_codec_ctx;
  float m_last_decoded_frame_time;
};
} // namespace rl
