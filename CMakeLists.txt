cmake_minimum_required(VERSION 3.10)

project(automata_simulator LANGUAGES CXX)

add_executable(automata-simulator
    src/main.cpp
    src/Machine.cpp
    src/Dfa.cpp
    src/Dpda.cpp
)

target_include_directories(automata-simulator PRIVATE include)
target_compile_features(automata-simulator PRIVATE cxx_std_11)
set_target_properties(automata-simulator PROPERTIES CXX_EXTENSIONS OFF)
