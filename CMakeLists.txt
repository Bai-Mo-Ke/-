cmake_minimum_required(VERSION 3.16)
project(RPGCampusAdventure VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === 依赖 ===
find_package(SDL3 REQUIRED)

# === 源文件 ===
set(CORE_SOURCES
    src/core/project.cpp
    src/core/sprite.cpp
    src/core/level_system.cpp
    src/core/scene.cpp
    src/core/game_manager.cpp
)

set(ENTITY_SOURCES
    src/entities/item.cpp
    src/entities/character.cpp
    src/entities/enemy.cpp
)

set(SYSTEM_SOURCES
    src/systems/backpack.cpp
    src/systems/shop.cpp
    src/systems/quest.cpp
    src/systems/battle.cpp
)

set(UTIL_SOURCES
    src/utils/log.cpp
)

set(UI_SOURCES
    src/ui/button.cpp
)

set(ALL_SOURCES
    ${CORE_SOURCES}
    ${ENTITY_SOURCES}
    ${SYSTEM_SOURCES}
    ${UTIL_SOURCES}
    ${UI_SOURCES}
)

# === 主库 ===
add_library(rpg_core ${ALL_SOURCES})
target_include_directories(rpg_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(rpg_core PUBLIC SDL3::SDL3)

# === 可执行文件（后续添加 main.cpp） ===
# add_executable(rpg_game src/main.cpp)
# target_link_libraries(rpg_game rpg_core)

# === 测试（gtest） ===
option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()

    function(add_rpg_test TEST_NAME TEST_SOURCE)
        add_executable(${TEST_NAME} ${TEST_SOURCE})
        target_link_libraries(${TEST_NAME} rpg_core GTest::GTest GTest::Main)
        target_include_directories(${TEST_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
        gtest_discover_tests(${TEST_NAME})
    endfunction()

    add_rpg_test(test_log       tests/test_log.cpp)
    # TODO: 后续添加更多测试
    # add_rpg_test(test_item      tests/test_item.cpp)
    # add_rpg_test(test_backpack  tests/test_backpack.cpp)
    # add_rpg_test(test_character tests/test_character.cpp)
    # add_rpg_test(test_shop      tests/test_shop.cpp)
    # add_rpg_test(test_quest     tests/test_quest.cpp)
    # add_rpg_test(test_battle    tests/test_battle.cpp)
endif()
