#include "audio.hpp"
#include "file.hpp"

using namespace rl;

Audio::Audio() : audios{}, music(nullptr) {}

Audio::~Audio() {
  release_audio();
  stop_music();
}

void Audio::load_audio(int index, std::string_view file) {
  if (audios[index]) {
    Mix_FreeChunk(audios[index]);
    audios[index] = nullptr;
  }
  for (const std::string &i : FileSystem::get_alt_files(file)) {
    audios[index] = Mix_LoadWAV(i.c_str());
    if (audios[index]) {
      break;
    }
  }
}

void Audio::play_audio(int index) {
  if (audios[index]) {
    if (channelMap.find(index) != channelMap.end() &&
        Mix_Playing(channelMap[index])) {
      Mix_HaltChannel(channelMap[index]);
    }
    int channel = Mix_PlayChannel(-1, audios[index], 0);
    if (channel == -1) {
      int len = Mix_AllocateChannels(-1);
      Mix_AllocateChannels(len * 2);
      channel = Mix_PlayChannel(-1, audios[index], 0);
    }
    if (channel >= 0) {
      for (std::map<int, int>::iterator i = channelMap.begin(), n = i;
           i != channelMap.end(); i = n) {
        ++n;
        if (i->second == channel) {
          channelMap.erase(i);
        }
      }
      channelMap[index] = channel;
    }
  }
}

void Audio::stop_audio(int index) {
  if (audios[index]) {
    if (channelMap.find(index) != channelMap.end() &&
        Mix_Playing(channelMap[index])) {
      Mix_HaltChannel(channelMap[index]);
      channelMap.erase(index);
    }
  }
}

bool Audio::is_playing_audio() { return Mix_Playing(-1) > 0; }

void Audio::release_audio() {
  for (int i = 0; i < 2000; i++) {
    if (audios[i]) {
      Mix_FreeChunk(audios[i]);
      audios[i] = nullptr;
    }
  }
  Mix_AllocateChannels(2);
}

void Audio::play_music(std::string_view file) {
  if (music) {
    Mix_FreeMusic(music);
    music = nullptr;
  }
  music = Mix_LoadMUS(std::string(file).c_str());
  Mix_PlayMusic(music, -1);
}

void Audio::stop_music() {
  Mix_HaltMusic();
  if (music) {
    Mix_FreeMusic(music);
    music = nullptr;
  }
}
