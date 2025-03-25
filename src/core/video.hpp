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
private:
  SDL_Texture *texture;
  AVFormatContext *formatCtx;
  int streamIndex;
  AVCodecContext *codecCtx;
  float lastDecodedFrameTime;

public:
  Video(SDL_Renderer *renderer, const std::string &file);
  SDL_Texture *operator()(float time);
  ~Video();
};
} // namespace rl
