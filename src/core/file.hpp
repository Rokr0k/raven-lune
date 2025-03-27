#pragma once

#include <bmsparser.hpp>
#include <future>
#include <span>
#include <string_view>
#include <vector>

namespace rl {
class FileSystem {
public:
  FileSystem();

  FileSystem(const FileSystem &) = delete;
  FileSystem &operator=(const FileSystem &) = delete;

  ~FileSystem();

  std::span<const bms::Chart> charts() const { return m_charts; }
  bool is_loading() const;

  void load(std::string_view basepath);

  static std::vector<std::string> get_alt_files(std::string_view filename);

private:
  std::vector<bms::Chart> m_charts;
  std::future<void> m_loading;
};
} // namespace rl
