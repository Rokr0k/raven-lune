add_library(bmsparser
    "src/bmsparser.cpp"
    "src/convert.cpp"
    "src/table.hpp"
)
target_include_directories(bmsparser PUBLIC "include/")
