#include "video.hpp"
#include "file.hpp"
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
}

using namespace rl;

Video::Video(SDL_Renderer *renderer, const std::string &file)
    : m_abort(false), m_texture(nullptr), m_frame{}, m_timestamp(-1) {
  AVFormatContext *format_ctx = nullptr;
  for (const std::string &i : FileSystem::get_alt_files(file)) {
    if (avformat_open_input(&format_ctx, i.c_str(), nullptr, nullptr) == 0) {
      break;
    }
  }
  if (!format_ctx) {
    return;
  }

  avformat_find_stream_info(format_ctx, nullptr);

  const AVCodec *codec = nullptr;
  int stream_index =
      av_find_best_stream(format_ctx, AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
  AVCodecContext *codec_ctx = avcodec_alloc_context3(codec);
  avcodec_parameters_to_context(codec_ctx,
                                format_ctx->streams[stream_index]->codecpar);
  avcodec_open2(codec_ctx, codec, nullptr);

  m_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_IYUV,
                                SDL_TEXTUREACCESS_STREAMING, codec_ctx->width,
                                codec_ctx->height);

  m_decode_thread = std::thread(
      [this](AVFormatContext *format_ctx, AVCodecContext *codec_ctx,
             int stream_index) -> void {
        AVPacket packet = {};
        AVFrame frame = {};

        while (!m_abort && av_read_frame(format_ctx, &packet) == 0) {
          if (packet.stream_index == stream_index) {
            avcodec_send_packet(codec_ctx, &packet);

            while (!m_abort && avcodec_receive_frame(codec_ctx, &frame) == 0) {
              std::unique_lock lock(m_decode_mutex);

              float timestamp =
                  frame.best_effort_timestamp *
                  av_q2d(format_ctx->streams[stream_index]->time_base);
              av_frame_move_ref(&m_frame, &frame);

              m_decode_cond.wait(lock, [this, &timestamp]() -> bool {
                return timestamp <= m_timestamp;
              });
            }
          }

          av_packet_unref(&packet);
        }

        av_frame_unref(&frame);

        avcodec_free_context(&codec_ctx);
        avformat_close_input(&format_ctx);
      },
      format_ctx, codec_ctx, stream_index);
}

Video::~Video() {
  m_abort = true;
  {
    std::lock_guard lock(m_decode_mutex);
    m_timestamp = INFINITY;
  }
  m_decode_cond.notify_one();
  m_decode_thread.join();

  SDL_DestroyTexture(m_texture);
}

SDL_Texture *Video::get(float time) {
  std::unique_lock lock(m_decode_mutex);
  m_timestamp = time;

  lock.unlock();
  m_decode_cond.notify_one();

  lock.lock();
  SDL_UpdateYUVTexture(m_texture, nullptr, m_frame.data[0], m_frame.linesize[0],
                       m_frame.data[1], m_frame.linesize[1], m_frame.data[2],
                       m_frame.linesize[2]);

  return m_texture;
}
