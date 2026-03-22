cmake_minimum_required(VERSION 3.16)

project(limit_order_book_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Werror)

add_library(lob
    src/csv_reader.cpp
    src/order_book.cpp
    src/matching_engine.cpp
    src/stats.cpp
)

target_include_directories(lob PUBLIC include)

add_executable(lob_engine
    app/main.cpp
)

target_link_libraries(lob_engine PRIVATE lob)