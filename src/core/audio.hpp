#pragma once

#include <SDL3_mixer/SDL_mixer.h>
#include <map>
#include <string_view>

namespace rl {
class Audio {
public:
  Audio();

  Audio(const Audio &) = delete;
  Audio &operator=(const Audio &) = delete;

  ~Audio();

  void load_audio(int index, std::string_view file);
  void play_audio(int index);
  void stop_audio(int index);
  bool is_playing_audio();
  void release_audio();

  void play_music(std::string_view file);
  void stop_music();

private:
  Mix_Chunk *audios[2000];
  Mix_Music *music;

  std::map<int, int> channelMap;
};
} // namespace rl
