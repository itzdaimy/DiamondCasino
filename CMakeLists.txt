cmake_minimum_required(VERSION 3.24)
project(DiamondCasino VERSION 0.4.0 LANGUAGES CXX)

if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "DiamondCasino requires Windows x64. Configure Visual Studio with -A x64.")
endif()

set(CASINO_GAME_BUILD "1.0.2.1")

include(FetchContent)
set(VISE_SDK_ARCHIVE
    "https://github.com/letilav0/VISE/releases/download/v0.9.10/VISE-Developer-SDK-0.9.10-windows-x64.zip"
    CACHE STRING "Release URL or absolute path to the VISE Developer SDK zip")
FetchContent_Declare(vise_sdk
    URL "${VISE_SDK_ARCHIVE}"
    URL_HASH SHA256=b21330baf41f780c9061f173247020a487c589b673f0c6f771e09c299e858671
)
FetchContent_MakeAvailable(vise_sdk)
find_package(VISE 0.1.0 EXACT CONFIG REQUIRED PATHS "${vise_sdk_SOURCE_DIR}" NO_DEFAULT_PATH)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

FetchContent_Declare(gta6mods
    GIT_REPOSITORY https://github.com/gta6mods-site/sdk.git
    GIT_TAG d026c503144fc685e0ebdf5bf5a5bd40dc4600af
)
FetchContent_MakeAvailable(gta6mods)

add_library(casino STATIC
    src/app.cpp
    src/draw/artwork.cpp
    src/draw/canvas.cpp
    src/game/bank.cpp
    src/game/stats.cpp
    src/game/ui.cpp
    src/games/blackjack.cpp
    src/games/cards.cpp
    src/games/crash.cpp
    src/games/mines.cpp
    src/games/slots.cpp
    src/phone/buttons.cpp
    src/phone/controller.cpp
    src/phone/dualsense.cpp
    src/phone/handset.cpp
    src/screens/bet_panel.cpp
    src/screens/blackjack_table.cpp
    src/screens/casino.cpp
    src/screens/crash_table.cpp
    src/screens/mines_table.cpp
    src/screens/parts.cpp
    src/screens/slots_table.cpp
    src/screens/stats_page.cpp
    src/screens/update_page.cpp
    src/update/settings.cpp
    src/update/updates.cpp
)
target_include_directories(casino PUBLIC src)
target_compile_definitions(casino PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(casino PUBLIC vise::sdk_cpp gta6mods::sdk gdiplus xinput)
if(MSVC)
    target_compile_options(casino PUBLIC /W4 /permissive- /utf-8)
endif()

add_library(DiamondCasino MODULE src/plugin.cpp)
target_link_libraries(DiamondCasino PRIVATE casino)
target_compile_definitions(DiamondCasino PRIVATE CASINO_VERSION="${PROJECT_VERSION}"
    CASINO_GAME_BUILD="${CASINO_GAME_BUILD}")
set_target_properties(DiamondCasino PROPERTIES
    PREFIX ""
    SUFFIX ".asi"
    LIBRARY_OUTPUT_DIRECTORY "$<1:${PROJECT_SOURCE_DIR}/bin>"
)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME loads COMMAND "${vise_sdk_SOURCE_DIR}/bin/vise-sdk-host.exe" "$<TARGET_FILE:DiamondCasino>")

    add_executable(handset_test tests/handset.cpp)
    target_link_libraries(handset_test PRIVATE casino)
    add_test(NAME handset COMMAND handset_test)

    add_executable(buttons_test tests/buttons.cpp)
    target_link_libraries(buttons_test PRIVATE casino)
    add_test(NAME buttons COMMAND buttons_test)

    add_executable(games_test tests/games.cpp)
    target_link_libraries(games_test PRIVATE casino)
    add_test(NAME games COMMAND games_test)

    add_executable(updates_test tests/updates.cpp)
    target_link_libraries(updates_test PRIVATE casino)
    add_test(NAME updates COMMAND updates_test)

    add_executable(preview tests/preview.cpp)
    target_link_libraries(preview PRIVATE casino)
endif()
