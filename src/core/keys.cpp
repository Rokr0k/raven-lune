#include "keys.hpp"
#include <fstream>
#include <map>

using namespace rl;

Keys::Keys() {}

Keys::~Keys() {}

void Keys::load() {
  std::ifstream input("res/data/keys.txt");
  for (int i = 0; i < 27; i++) {
    input >> m_keymap[(Keys::Type)i];
  }
  input.close();
}

void Keys::save() {
  std::ofstream output("res/data/keys.txt");
  for (int i = 0; i < 27; i++) {
    output << m_keymap[(Keys::Type)i] << std::endl;
  }
  output.close();
}

void Keys::set(Keys::Type type, SDL_Keycode key) { m_keymap[type] = key; }

SDL_Keycode Keys::get(Keys::Type type) {
  if (m_keymap.find(type) != m_keymap.end()) {
    return m_keymap[type];
  } else {
    return -1;
  }
}
