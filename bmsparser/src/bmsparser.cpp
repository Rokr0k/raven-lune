#include <algorithm>
#include <bmsparser.hpp>
#include <fstream>
#include <map>
#include <random>
#include <sstream>
#include <stack>

using namespace bms;

Chart::Chart()
    : m_type(Type::Single), m_playLevel(0), m_difficulty(2), m_total(160),
      m_rank(2) {
  m_wavs = new std::string[1296];
  m_bmps = new std::string[1296];
  m_signatures = new float[1000];
  for (int i = 0; i < 1000; i++) {
    m_signatures[i] = 1;
  }
  m_sectors.emplace_back(0, 0, 130, true);
}

Chart::Chart(const Chart &rhs)
    : m_type(rhs.m_type), m_filename(rhs.m_filename), m_genre(rhs.m_genre),
      m_title(rhs.m_title), m_artist(rhs.m_artist), m_subtitle(rhs.m_subtitle),
      m_stagefile(rhs.m_stagefile), m_banner(rhs.m_banner),
      m_playLevel(rhs.m_playLevel), m_difficulty(rhs.m_difficulty),
      m_total(rhs.m_total), m_rank(rhs.m_rank), m_objs(rhs.m_objs),
      m_sectors(rhs.m_sectors) {
  m_wavs = new std::string[1296];
  m_bmps = new std::string[1296];
  for (int i = 0; i < 1296; i++) {
    m_wavs[i] = rhs.m_wavs[i];
    m_bmps[i] = rhs.m_bmps[i];
  }
  m_signatures = new float[1000];
  for (int i = 0; i < 1000; i++) {
    m_signatures[i] = rhs.m_signatures[i];
  }
}

Chart &Chart::operator=(const Chart &rhs) {
  m_type = rhs.m_type;
  m_filename = rhs.m_filename;
  m_genre = rhs.m_genre;
  m_title = rhs.m_title;
  m_artist = rhs.m_artist;
  m_subtitle = rhs.m_subtitle;
  m_stagefile = rhs.m_stagefile;
  m_banner = rhs.m_banner;
  m_playLevel = rhs.m_playLevel;
  m_difficulty = rhs.m_difficulty;
  m_total = rhs.m_total;
  m_rank = rhs.m_rank;
  m_objs = rhs.m_objs;
  m_sectors = rhs.m_sectors;

  m_wavs = new std::string[1296];
  m_bmps = new std::string[1296];
  for (int i = 0; i < 1296; i++) {
    m_wavs[i] = rhs.m_wavs[i];
    m_bmps[i] = rhs.m_bmps[i];
  }
  m_signatures = new float[1000];
  for (int i = 0; i < 1000; i++) {
    m_signatures[i] = rhs.m_signatures[i];
  }

  return *this;
}

Chart::Chart(Chart &&rhs) noexcept
    : m_type(rhs.m_type), m_filename(std::move(rhs.m_filename)),
      m_genre(std::move(rhs.m_genre)), m_title(std::move(rhs.m_title)),
      m_artist(std::move(rhs.m_artist)), m_subtitle(std::move(rhs.m_subtitle)),
      m_stagefile(std::move(rhs.m_stagefile)),
      m_banner(std::move(rhs.m_banner)), m_playLevel(rhs.m_playLevel),
      m_difficulty(rhs.m_difficulty), m_total(rhs.m_total), m_rank(rhs.m_rank),
      m_wavs(rhs.m_wavs), m_bmps(rhs.m_bmps), m_signatures(rhs.m_signatures),
      m_objs(std::move(rhs.m_objs)), m_sectors(std::move(rhs.m_sectors)) {
  rhs.m_wavs = nullptr;
  rhs.m_bmps = nullptr;
  rhs.m_signatures = nullptr;
}

Chart &Chart::operator=(Chart &&rhs) noexcept {
  m_type = rhs.m_type;
  m_filename = std::move(rhs.m_filename);
  m_genre = std::move(rhs.m_genre);
  m_title = std::move(rhs.m_title);
  m_artist = std::move(rhs.m_artist);
  m_subtitle = std::move(rhs.m_subtitle);
  m_stagefile = std::move(rhs.m_stagefile);
  m_banner = std::move(rhs.m_banner);
  m_playLevel = rhs.m_playLevel;
  m_difficulty = rhs.m_difficulty;
  m_total = rhs.m_total;
  m_rank = rhs.m_rank;
  m_objs = std::move(rhs.m_objs);
  m_sectors = std::move(rhs.m_sectors);

  std::swap(m_wavs, rhs.m_wavs);
  std::swap(m_bmps, rhs.m_bmps);
  std::swap(m_signatures, rhs.m_signatures);

  return *this;
}

Chart::~Chart() {
  delete[] m_wavs;
  delete[] m_bmps;
  delete[] m_signatures;
}

void Chart::parse_bms(const std::string &file) {
  m_filename = file;

  std::string parent = file.substr(0, file.find_last_of("/\\") + 1);

  std::vector<int> lnobj;
  std::map<int, bool> ln;
  float *bpms = new float[1296];
  float *stops = new float[1296];
  struct speedcore_t {
    float fraction;
    enum class Type {
      BPM,
      STP,
    } type;
    float value;
  };
  std::vector<speedcore_t> speedcore;

  std::random_device rd;
  int random;
  std::stack<bool> skip;
  skip.push(false);

  std::ifstream input(file);
  std::string line;

  while (std::getline(input, line)) {
    line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());

    if (line.empty() || line[0] != '#') {
      continue;
    }

    std::string content = line.substr(1);
    if (std::isalpha(content[0])) {
      std::string header;
      std::string data;
      std::getline(std::stringstream(content) >> header >> std::ws, data);

      std::transform(header.begin(), header.end(), header.begin(), ::toupper);

      if (header == "RANDOM") {
        random = std::uniform_int_distribution(1, std::stoi(data))(rd);
      } else if (header == "IF") {
        skip.push(random != std::stoi(data));
      } else if (header == "ELSE") {
        bool top = skip.top();
        skip.pop();
        skip.push(!top);
      } else if (header == "ENDIF") {
        skip.pop();
      }

      if (skip.top()) {
        continue;
      }

      if (header == "GENRE") {
        m_genre = data;
      } else if (header == "TITLE") {
        m_title = data;
        const std::vector<std::pair<char, char>> brackets = {
            {'[', ']'}, {'{', '}'}, {'(', ')'}, {'<', '>'}, {'-', '-'},
        };
        for (const std::pair<char, char> &bracket : brackets) {
          size_t begin = m_title.find_first_of(bracket.first);
          size_t end = m_title.find_last_of(bracket.second);
          if (begin != std::string::npos && end != std::string::npos &&
              begin < end) {
            m_subtitle = "[" + m_title.substr(begin + 1, end - begin - 1) + "]";
            m_title = m_title.substr(0, begin);
            break;
          }
        }
      } else if (header == "ARTIST") {
        m_artist = data;
      } else if (header == "SUBTITLE") {
        m_subtitle = data;
      } else if (header == "SUBARTIST") {
        m_subartist = data;
      } else if (header == "STAGEFILE") {
        m_stagefile = parent + data;
      } else if (header == "BANNER") {
        m_banner = parent + data;
      } else if (header == "PLAYLEVEL") {
        m_playLevel = std::stoi(data);
      } else if (header == "DIFFICULTY") {
        m_difficulty = std::stoi(data);
      } else if (header == "TOTAL") {
        m_total = std::stof(data);
      } else if (header == "RANK") {
        m_rank = std::stoi(data);
      } else if (header.length() == 5 && header.substr(0, 3) == "WAV") {
        int key = std::stoi(header.substr(3, 2), nullptr, 36);
        m_wavs[key] = parent + data;
      } else if (header.length() == 5 && header.substr(0, 3) == "BMP") {
        int key = std::stoi(header.substr(3, 2), nullptr, 36);
        m_bmps[key] = parent + data;
      } else if (header == "LNOBJ") {
        lnobj.push_back(std::stoi(data, nullptr, 36));
      } else if (header == "BPM") {
        m_sectors[0] = Sector(0, 0, std::stof(data), true);
      } else if (header.length() == 5 && header.substr(0, 3) == "BPM") {
        int key = std::stoi(header.substr(3, 2), nullptr, 36);
        bpms[key] = std::stof(data);
      } else if (header.length() == 6 && header.substr(0, 4) == "STOP") {
        int key = std::stoi(header.substr(4, 2), nullptr, 36);
        stops[key] = std::stoi(data) / 192.0f;
      }
    } else {
      if (skip.top()) {
        continue;
      }

      if (content[5] == ':') {
        int measure = std::stoi(content.substr(0, 3));
        if (content.substr(3, 2) == "02") {
          m_signatures[measure] = std::stof(content.substr(6));
        } else {
          int channel = std::stoi(content.substr(3, 2), nullptr, 36);
          std::string objs = content.substr(6);
          unsigned long long l = objs.length() / 2;
          for (unsigned long long i = 0; i < l; i++) {
            int key = std::stoi(objs.substr(i * 2, 2), nullptr, 36);
            if (key) {
              float fraction = measure + (float)i / l;
              switch (channel) {
              case 1: // 01
                m_objs.emplace_back(fraction, 0, Obj::BGMData{key});
                break;
              case 3: // 03
                speedcore.emplace_back(
                    fraction, speedcore_t::Type::BPM,
                    (float)std::stoi(objs.substr(i * 2, 2), nullptr, 16));
                break;
              case 4: // 04
                m_objs.emplace_back(fraction, 0, Obj::BMPData{key, 0});
                break;
              case 6: // 06
                m_objs.emplace_back(fraction, 0, Obj::BMPData{key, -1});
                break;
              case 7: // 07
                m_objs.emplace_back(fraction, 0, Obj::BMPData{key, 1});
                break;
              case 8: // 08
                speedcore.emplace_back(fraction, speedcore_t::Type::BPM,
                                       bpms[key]);
                break;
              case 9: // 09
                speedcore.emplace_back(fraction, speedcore_t::Type::STP,
                                       stops[key]);
                break;
              case 37: // 11
              case 38: // 12
              case 39: // 13
              case 40: // 14
              case 41: // 15
              case 42: // 16
              case 43: // 17
              case 44: // 18
              case 45: // 19
              case 73: // 21
              case 74: // 22
              case 75: // 23
              case 76: // 24
              case 77: // 25
              case 78: // 26
              case 79: // 27
              case 80: // 28
              case 81: // 29
                if (std::find(lnobj.begin(), lnobj.end(), key) == lnobj.end()) {
                  m_objs.emplace_back(
                      fraction, 0,
                      Obj::NoteData{channel / 36, channel % 36, key, false});
                } else {
                  m_objs.emplace_back(
                      fraction, 0,
                      Obj::NoteData{channel / 36, channel % 36, key, true});
                  m_objs.emplace_back(fraction, 0, Obj::BGMData{key});
                }
                break;
              case 109: // 31
              case 110: // 32
              case 111: // 33
              case 112: // 34
              case 113: // 35
              case 114: // 36
              case 115: // 37
              case 116: // 38
              case 117: // 39
              case 145: // 41
              case 146: // 42
              case 147: // 43
              case 148: // 44
              case 149: // 45
              case 150: // 46
              case 151: // 47
              case 152: // 48
              case 153: // 49
                m_objs.emplace_back(
                    Obj(Obj::Type::INVISIBLE, fraction, 0,
                        Obj::MiscData{channel / 36 - 2, channel % 36, key}));
                break;
              case 181: // 51
              case 182: // 52
              case 183: // 53
              case 184: // 54
              case 185: // 55
              case 186: // 56
              case 187: // 57
              case 188: // 58
              case 189: // 59
              case 217: // 61
              case 218: // 62
              case 219: // 63
              case 220: // 64
              case 221: // 65
              case 222: // 66
              case 223: // 67
              case 224: // 68
              case 225: // 69
                if (ln.find(channel) == ln.end()) {
                  ln[channel] = false;
                }
                m_objs.emplace_back(fraction, 0,
                                    Obj::NoteData{channel / 36 - 4,
                                                  channel % 36, key,
                                                  ln[channel]});
                ln[channel] = !ln[channel];
                break;
              case 469: // D1
              case 470: // D2
              case 471: // D3
              case 472: // D4
              case 473: // D5
              case 474: // D6
              case 475: // D7
              case 476: // D8
              case 477: // D9
              case 505: // E1
              case 506: // E2
              case 507: // E3
              case 508: // E4
              case 509: // E5
              case 510: // E6
              case 511: // E7
              case 512: // E8
              case 513: // E9
                m_objs.emplace_back(
                    Obj(Obj::Type::BOMB, fraction, 0,
                        Obj::MiscData{channel / 36 - 12, channel % 36, key}));
                break;
              }
            }
          }
        }
      }
    }
  }

  input.close();

  std::stable_sort(speedcore.begin(), speedcore.end(),
                   [](const speedcore_t &a, const speedcore_t &b) {
                     return a.fraction < b.fraction;
                   });
  for (speedcore_t &core : speedcore) {
    const Sector &last = m_sectors.back();
    float pos = get_pos_from_frac(core.fraction);
    float time = last.pos2time(pos);
    switch (core.type) {
    case speedcore_t::Type::BPM:
      m_sectors.push_back(Sector(pos, time, core.value, true));
      break;
    case speedcore_t::Type::STP:
      m_sectors.push_back(Sector(pos, time, 0, true));
      m_sectors.push_back(Sector(
          pos, time + last.pos2time(core.value + last.pos()) - last.time(),
          last.bpm(), false));
      break;
    }
  }

  delete[] bpms;
  delete[] stops;

  std::stable_sort(
      m_objs.begin(), m_objs.end(),
      [](const Obj &a, const Obj &b) { return a.pos() < b.pos(); });
  bool p2 = false;
  for (Obj &obj : m_objs) {
    float pos = get_pos_from_frac(obj.pos());
    float time = get_time_from_pos(pos);

    switch (obj.type()) {
    case Obj::Type::BGM:
      obj = Obj(pos, time, obj.bgm());
      break;
    case Obj::Type::BMP:
      obj = Obj(pos, time, obj.bmp());
      break;
    case Obj::Type::NOTE:
      if (obj.note().player > 1) {
        p2 = true;
      }
      obj = Obj(pos, time, obj.note());
      break;
    case Obj::Type::INVISIBLE:
    case Obj::Type::BOMB:
      if (obj.misc().player > 1) {
        p2 = true;
      }
      obj = Obj(obj.type(), pos, time, obj.misc());
      break;
    }
  }

  m_type = (!p2) ? Chart::Type::Single : Chart::Type::Dual;
}

float Chart::get_pos_from_frac(float frac) const {
  int measure = (int)frac;
  float f = frac - measure;
  float pos = f * m_signatures[measure];
  for (int m = 0; m < measure; m++) {
    pos += m_signatures[m];
  }
  return pos;
}

float Chart::get_frac_from_pos(float pos) const {
  int measure = 0;
  while (pos > 0) {
    pos -= m_signatures[measure++];
  }
  while (pos < 0) {
    pos += m_signatures[--measure];
  }
  return measure + pos / m_signatures[measure];
}

float Chart::get_time_from_pos(float pos) const {
  const std::vector<Sector>::const_reverse_iterator &i = std::find_if(
      m_sectors.crbegin(), m_sectors.crend(), [&pos](const Sector &a) {
        return a.pos() < pos || (a.is_inclusive() && a.pos() == pos);
      });
  if (i != m_sectors.crend()) {
    return i->pos2time(pos);
  } else {
    return m_sectors.begin()->pos2time(pos);
  }
}

float Chart::get_pos_from_time(float time) const {
  const std::vector<Sector>::const_reverse_iterator &i = std::find_if(
      m_sectors.crbegin(), m_sectors.crend(), [&time](const Sector &a) {
        return a.time() < time || (a.is_inclusive() && a.time() == time);
      });
  if (i != m_sectors.crend()) {
    return i->time2pos(time);
  } else {
    return m_sectors.begin()->time2pos(time);
  }
}

float Sector::pos2time(float pos) const {
  return m_time + (m_bpm > 0 ? (pos - m_pos) * 240 / m_bpm : 0);
}

float Sector::time2pos(float time) const {
  return m_pos + (time - m_time) / 240 * m_bpm;
}
