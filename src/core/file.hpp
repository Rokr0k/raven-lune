#pragma once

#include <bmsparser.hpp>
#include <future>
#include <vector>

namespace rl {
namespace file {
extern std::vector<bms::Chart *> charts;
extern std::future<void> loading;

void initialise();

void release();

std::vector<std::string> getAltFiles(const std::string &file);
} // namespace file
} // namespace rl