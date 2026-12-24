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

add_library(json_lib INTERFACE)
target_compile_definitions(json_lib INTERFACE USE_JSON)
target_include_directories(json_lib INTERFACE ./vendor/nlohmann_json/single_include/nlohmann)


add_library(${CORE} STATIC ./core/src/core.cpp)
target_include_directories(${CORE} PRIVATE ./) 
add_library(Timeline::Core ALIAS ${CORE})

add_library(${RUNTIME} STATIC ./runtime/src/runtime.cpp)
add_library(TIMELINE::RUNTIME ALIAS ${RUNTIME})
target_include_directories(${RUNTIME} PRIVATE ./) 
target_link_libraries(${RUNTIME} PUBLIC ${CORE} json_lib)


add_library(${LIB} INTERFACE)
add_library(TIMELINE::TIMELINE ALIAS ${LIB})
target_include_directories(${LIB} INTERFACE ./)
target_link_libraries(${LIB} INTERFACE ${CORE} ${RUNTIME})


add_executable(${EDITOR} 
    editor/src/editor.cpp
    editor/src/components.cpp
)

target_include_directories(${EDITOR} 
    PRIVATE
    ./vendor/raylib/include
    ./vendor/nlohmann_json/single_include/nlohmann
)
# target_compile_definitions(${EDITOR} PRIVATE RAYGUI_IMPLEMENTATION)
target_link_directories(${EDITOR} PRIVATE ./vendor/raylib/lib)
target_link_libraries(${EDITOR} PRIVATE winmm raylib ${LIB})

# Gather files
file(GLOB IMGUI_SRC ./vendor/imgui-1.92.8/*.cpp)
file(GLOB RLIMGUI_SRC ./vendor/rlImGui-Raylib_6_0/*.cpp)

set(IMGUI_LIB imgui_lib)

# Create static lib
add_library( ${IMGUI_LIB} STATIC 
    ${IMGUI_SRC}
    ${RLIMGUI_SRC}
    ./vendor/imgui-1.92.8/misc/cpp/imgui_stdlib.cpp
)
# Add raylib since it's the backend
target_link_directories(${IMGUI_LIB} PRIVATE ./vendor/raylib/lib)
target_link_libraries(${IMGUI_LIB} PRIVATE raylib)
target_compile_definitions(${IMGUI_LIB} PUBLIC NO_FONT_AWESOME)



target_include_directories( ${IMGUI_LIB} 
    PUBLIC 
    ./vendor/imgui-1.92.8/ 
    ./vendor/rlImGui-Raylib_6_0/ 
    ./vendor/imgui-1.92.8/misc/cpp/ 
    ./vendor/raylib/include
)

# Link it to the editor target
target_link_libraries(${EDITOR} PRIVATE ${IMGUI_LIB})


include(FetchContent)
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG v2.5.3)
FetchContent_MakeAvailable(doctest)

enable_testing()
add_executable(tests tests/test.cpp)
target_include_directories(${RUNTIME} PRIVATE ./)
target_link_libraries(tests PRIVATE  doctest::doctest ${LIB} json_lib)
target_compile_definitions(tests PRIVATE )
add_test(NAME tests COMMAND tests)
