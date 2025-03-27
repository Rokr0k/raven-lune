#ifndef __BMSPARSER_CONVERT_HPP__
#define __BMSPARSER_CONVERT_HPP__

#include <string>
#include <string_view>

namespace bms {
std::string sjis_to_utf8(std::string_view input);
}

#endif
