cmake_minimum_required(VERSION 3.28)


set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

project(Timeline
    VERSION 0.0.0
    LANGUAGES CXX
)

set(LIB TimelineLib)
set(CORE TimelineCore)
set(RUNTIME TimelineRuntime)
set(EDITOR editor)

add_library(${CORE} STATIC ./core/src/core.cpp)
add_library(Timeline::Core ALIAS ${CORE})

add_library(${RUNTIME} STATIC ./runtime/src/runtime.cpp)
add_library(TIMELINE::RUNTIME ALIAS ${RUNTIME})
target_include_directories(${RUNTIME} PRIVATE ./)
target_link_libraries(${RUNTIME} INTERFACE ${CORE})


add_library(${LIB} INTERFACE)
add_library(TIMELINE::TIMELINE ALIAS ${LIB})
target_include_directories(${LIB} INTERFACE ./)
target_link_libraries(${LIB} INTERFACE ${CORE} ${RUNTIME})


add_executable(${EDITOR} editor/main.cpp)
target_include_directories(${EDITOR} PRIVATE ./vendor/raylib/include)
target_compile_definitions(${EDITOR} PRIVATE RAYGUI_IMPLEMENTATION)
target_link_directories(${EDITOR} PRIVATE ./vendor/raylib/lib)
target_link_libraries(${EDITOR} PRIVATE winmm raylib ${LIB})

include(FetchContent)
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG v2.5.3)
FetchContent_MakeAvailable(doctest)

enable_testing()
add_executable(tests tests/test.cpp)
target_include_directories(${RUNTIME} PRIVATE ./)
target_link_libraries(tests PRIVATE  doctest::doctest ${LIB})
target_compile_definitions(tests PRIVATE )
add_test(NAME tests COMMAND tests)
