cmake_minimum_required(VERSION 3.20)
project(usv_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(spdlog GIT_REPOSITORY https://github.com/gabime/spdlog.git GIT_TAG v1.14.1)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(spdlog json)

find_package(Threads REQUIRED)
file(GLOB SOURCES src/*.cpp)

add_executable(usv ${SOURCES})
target_include_directories(usv PRIVATE include)
target_link_libraries(usv PRIVATE spdlog::spdlog nlohmann_json::nlohmann_json Threads::Threads)