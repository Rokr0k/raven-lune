#include "file.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>

using namespace rl;

FileSystem::FileSystem() {}

FileSystem::~FileSystem() { m_loading.wait(); }

bool FileSystem::is_loading() const {
  return m_loading.wait_for(std::chrono::nanoseconds(1)) ==
         std::future_status::ready;
}

void FileSystem::load(std::string_view basepath) {
  m_charts.clear();

  m_loading = std::async(std::launch::async, [this, basepath]() {
    std::ifstream list(std::filesystem::path(basepath) / "res/data/list.txt");
    std::string dir;
    std::vector<std::future<void>> tasks;
    std::mutex mutex;
    while (std::getline(list, dir)) {
      if (std::filesystem::exists(dir)) {
        for (const std::filesystem::directory_entry &i :
             std::filesystem::recursive_directory_iterator(
                 dir,
                 std::filesystem::directory_options::follow_directory_symlink |
                     std::filesystem::directory_options::
                         skip_permission_denied)) {
          if (i.is_regular_file() &&
              std::regex_match(i.path().extension().string(),
                               std::regex(R"(\.bm[sel])"))) {
            tasks.push_back(std::async(
                std::launch::async,
                [this, &mutex](std::string file) {
                  bms::Chart chart;
                  chart.parse_bms(file);

                  std::lock_guard lock(mutex);
                  m_charts.push_back(std::move(chart));
                },
                i.path().string()));
          }
        }
      }
    }
    list.close();
    for (const std::future<void> &task : tasks) {
      task.wait();
    }
    std::stable_sort(m_charts.begin(), m_charts.end(),
                     [](const bms::Chart &a, const bms::Chart &b) {
                       return a.filename() < b.filename();
                     });
  });
}

std::vector<std::string> FileSystem::get_alt_files(std::string_view filename) {
  std::vector<std::string> res;
  std::filesystem::path path(filename);
  std::filesystem::path parent(path.parent_path());
  if (std::filesystem::exists(parent)) {
    for (const std::filesystem::directory_entry &i :
         std::filesystem::directory_iterator(parent)) {
      if (i.path().stem() == path.stem()) {
        res.push_back(i.path().string());
      }
    }
  }
  return res;
}
