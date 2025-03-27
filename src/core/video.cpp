#include "video.hpp"
#include "file.hpp"

using namespace rl;

Video::Video(SDL_Renderer *renderer, const std::string &file)
    : m_texture(nullptr), m_format_ctx(nullptr), m_stream_index(-1),
      m_codec_ctx(nullptr), m_last_decoded_frame_time(-1) {
  for (const std::string &i : FileSystem::get_alt_files(file)) {
    if (avformat_open_input(&m_format_ctx, i.c_str(), nullptr, nullptr) == 0) {
      break;
    }
  }
  if (!m_format_ctx) {
    return;
  }

  avformat_find_stream_info(m_format_ctx, nullptr);

  const AVCodec *codec = nullptr;
  m_stream_index =
      av_find_best_stream(m_format_ctx, AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
  m_codec_ctx = avcodec_alloc_context3(codec);
  avcodec_parameters_to_context(
      m_codec_ctx, m_format_ctx->streams[m_stream_index]->codecpar);
  avcodec_open2(m_codec_ctx, codec, nullptr);

  m_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_IYUV,
                                SDL_TEXTUREACCESS_STREAMING, m_codec_ctx->width,
                                m_codec_ctx->height);
}

Video::~Video() {
  SDL_DestroyTexture(m_texture);

  avcodec_free_context(&m_codec_ctx);
  avformat_close_input(&m_format_ctx);
}

SDL_Texture *Video::get(float time) {
  AVPacket packet = {};
  AVFrame frame = {};

  while (m_last_decoded_frame_time < time &&
         av_read_frame(m_format_ctx, &packet) == 0) {
    if (packet.stream_index == m_stream_index) {
      avcodec_send_packet(m_codec_ctx, &packet);

      while (m_last_decoded_frame_time < time &&
             avcodec_receive_frame(m_codec_ctx, &frame) == 0) {
        m_last_decoded_frame_time =
            frame.best_effort_timestamp *
            av_q2d(m_format_ctx->streams[m_stream_index]->time_base);

        SDL_UpdateYUVTexture(
            m_texture, nullptr, frame.data[0], frame.linesize[0], frame.data[1],
            frame.linesize[1], frame.data[2], frame.linesize[2]);
      }
    }

    av_packet_unref(&packet);
  }

  av_frame_unref(&frame);

  return m_texture;
}
