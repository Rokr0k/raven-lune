#ifndef BMSPARSER_H
#define BMSPARSER_H

#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace bms {
class Obj {
public:
  enum class Type {
    BGM,
    BMP,
    NOTE,
    INVISIBLE,
    BOMB,
  };

  struct BGMData {
    int key;
  };
  struct BMPData {
    int key;
    int layer;
  };
  struct NoteData {
    int player;
    int line;
    int key;
    bool end;
  };
  struct MiscData {
    int player;
    int line;
    int key;
  };

  Obj(float pos, float time, const BGMData &bgm)
      : m_type(Type::BGM), m_pos(pos), m_time(time), m_bgm(bgm) {}
  Obj(float pos, float time, const BMPData &bmp)
      : m_type(Type::BMP), m_pos(pos), m_time(time), m_bmp(bmp) {}
  Obj(float pos, float time, const NoteData &note)
      : m_type(Type::NOTE), m_pos(pos), m_time(time), m_note(note) {}
  Obj(Type type, float pos, float time, const MiscData &misc)
      : m_type(type), m_pos(pos), m_time(time), m_misc(misc) {}

  Obj(const Obj &rhs)
      : m_type(rhs.m_type), m_pos(rhs.m_pos), m_time(rhs.m_time) {
    switch (m_type) {
    case Type::BGM:
      m_bgm = rhs.m_bgm;
      break;
    case Type::BMP:
      m_bmp = rhs.m_bmp;
      break;
    case Type::NOTE:
      m_note = rhs.m_note;
      break;
    case Type::INVISIBLE:
    case Type::BOMB:
      m_misc = rhs.m_misc;
      break;
    }
  }

  Obj &operator=(const Obj &rhs) {
    m_type = rhs.m_type;
    m_pos = rhs.m_pos;
    m_time = rhs.m_time;

    switch (m_type) {
    case Type::BGM:
      m_bgm = rhs.m_bgm;
      break;
    case Type::BMP:
      m_bmp = rhs.m_bmp;
      break;
    case Type::NOTE:
      m_note = rhs.m_note;
      break;
    case Type::INVISIBLE:
    case Type::BOMB:
      m_misc = rhs.m_misc;
      break;
    }

    return *this;
  }

  Type type() const { return m_type; }
  float pos() const { return m_pos; }
  float time() const { return m_time; }
  const BGMData &bgm() const { return m_bgm; }
  const BMPData &bmp() const { return m_bmp; }
  const NoteData &note() const { return m_note; }
  const MiscData &misc() const { return m_misc; }

private:
  Type m_type;
  float m_pos;
  float m_time;

  union {
    BGMData m_bgm;
    BMPData m_bmp;
    NoteData m_note;
    MiscData m_misc;
  };
};

class Sector {
public:
  Sector(float pos, float time, float bpm, bool inclusive)
      : m_pos(pos), m_time(time), m_bpm(bpm), m_inclusive(inclusive) {}

  Sector(const Sector &) = default;
  Sector &operator=(const Sector &) = default;

  float pos() const { return m_pos; }
  float time() const { return m_time; }
  float bpm() const { return m_bpm; }
  float is_inclusive() const { return m_inclusive; }

  float pos2time(float pos) const;
  float time2pos(float time) const;

private:
  float m_pos;
  float m_time;
  float m_bpm;
  bool m_inclusive;
};

class Chart {
public:
  enum class Type {
    Single,
    Dual,
  };

  Chart();

  Chart(const Chart &rhs);
  Chart &operator=(const Chart &rhs);

  Chart(Chart &&rhs) noexcept;
  Chart &operator=(Chart &&rhs) noexcept;

  ~Chart();

  Type type() const { return m_type; }
  std::string_view filename() const { return m_filename; }
  std::string_view genre() const { return m_genre; }
  std::string_view title() const { return m_title; }
  std::string_view artist() const { return m_artist; }
  std::string_view subtitle() const { return m_subtitle; }
  std::string_view subartist() const { return m_subartist; }
  std::string_view stagefile() const { return m_stagefile; }
  std::string_view banner() const { return m_banner; }
  int playLevel() const { return m_playLevel; }
  int difficulty() const { return m_difficulty; }
  float total() const { return m_total; }
  int rank() const { return m_rank; }
  std::span<const std::string> wavs() const { return {m_wavs, 1296}; }
  std::span<const std::string> bmps() const { return {m_bmps, 1296}; }
  std::span<const float> signatures() const { return {m_signatures, 1000}; }
  std::span<const Obj> objs() const { return m_objs; }
  std::span<const Sector> sectors() const { return m_sectors; }

  float get_pos_from_frac(float frac) const;
  float get_frac_from_pos(float pos) const;
  float get_time_from_pos(float pos) const;
  float get_pos_from_time(float time) const;

  void parse_bms(const std::string &filename);

private:
  Type m_type;
  std::string m_filename;
  std::string m_genre;
  std::string m_title;
  std::string m_artist;
  std::string m_subtitle;
  std::string m_subartist;
  std::string m_stagefile;
  std::string m_banner;
  int m_playLevel;
  int m_difficulty;
  float m_total;
  int m_rank;
  std::string *m_wavs;
  std::string *m_bmps;
  float *m_signatures;
  std::vector<Obj> m_objs;
  std::vector<Sector> m_sectors;
};
} // namespace bms
#endif
