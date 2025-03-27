#include "video.hpp"
#include "file.hpp"

using namespace rl;

Video::Video(SDL_Renderer *renderer, const std::string &file)
    : texture(nullptr), formatCtx(nullptr), streamIndex(-1), codecCtx(nullptr),
      lastDecodedFrameTime(-1) {
  for (const std::string &i : FileSystem::get_alt_files(file)) {
    if (avformat_open_input(&formatCtx, i.c_str(), nullptr, nullptr) == 0) {
      break;
    }
  }
  if (!formatCtx) {
    return;
  }

  avformat_find_stream_info(formatCtx, nullptr);

  const AVCodec *codec = nullptr;
  streamIndex =
      av_find_best_stream(formatCtx, AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
  codecCtx = avcodec_alloc_context3(codec);
  avcodec_parameters_to_context(codecCtx,
                                formatCtx->streams[streamIndex]->codecpar);
  avcodec_open2(codecCtx, codec, nullptr);

  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_IYUV,
                              SDL_TEXTUREACCESS_STREAMING, codecCtx->width,
                              codecCtx->height);
}

SDL_Texture *Video::operator()(float time) {
  AVPacket packet = {};
  AVFrame frame = {};

  while (lastDecodedFrameTime < time &&
         av_read_frame(formatCtx, &packet) == 0) {
    if (packet.stream_index == streamIndex) {
      avcodec_send_packet(codecCtx, &packet);

      while (lastDecodedFrameTime < time &&
             avcodec_receive_frame(codecCtx, &frame) == 0) {
        lastDecodedFrameTime =
            frame.best_effort_timestamp *
            av_q2d(formatCtx->streams[streamIndex]->time_base);

        SDL_UpdateYUVTexture(texture, nullptr, frame.data[0], frame.linesize[0],
                             frame.data[1], frame.linesize[1], frame.data[2],
                             frame.linesize[2]);
      }
    }

    av_packet_unref(&packet);
  }

  av_packet_unref(&packet);
  av_frame_unref(&frame);

  return texture;
}

Video::~Video() {
  SDL_DestroyTexture(texture);

  avcodec_free_context(&codecCtx);
  avformat_close_input(&formatCtx);
}
