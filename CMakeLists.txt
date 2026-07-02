cmake_minimum_required(VERSION 3.16)
project(RPGCampusAdventure VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === MinGW 环境（D:/mingw64） ===
set(CMAKE_PREFIX_PATH "D:/mingw64" ${CMAKE_PREFIX_PATH})
set(SDL3_DIR "D:/mingw64/lib/cmake/SDL3")

# === 依赖 ===
find_package(SDL3 REQUIRED)

# === 核心源文件 ===
set(CORE_SOURCES
    src/core/node.cpp
    src/core/node_2d.cpp
    src/core/scene.cpp
    src/core/scene_tree.cpp
    src/core/sprite.cpp
    src/core/game_manager.cpp
)

set(UI_SOURCES
    src/ui/button.cpp
)

set(UTIL_SOURCES
    src/utils/log.cpp
)

set(ALL_SOURCES
    ${CORE_SOURCES}
    ${UI_SOURCES}
    ${UTIL_SOURCES}
)

# === 主库 ===
add_library(rpg_core ${ALL_SOURCES})
target_include_directories(rpg_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    "D:/mingw64/include"
)
target_link_libraries(rpg_core PUBLIC SDL3::SDL3)

# === 可执行文件（后续添加 main.cpp） ===
# add_executable(rpg_game src/main.cpp)
# target_link_libraries(rpg_game rpg_core)

# === 测试（gtest） ===
option(BUILD_TESTS "Build unit tests" OFF)

if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()

    function(add_rpg_test TEST_NAME TEST_SOURCE)
        add_executable(${TEST_NAME} ${TEST_SOURCE})
        target_link_libraries(${TEST_NAME} rpg_core GTest::GTest GTest::Main)
        target_include_directories(${TEST_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
        gtest_discover_tests(${TEST_NAME})
    endfunction()

    # TODO: 添加核心模块测试
endif()
