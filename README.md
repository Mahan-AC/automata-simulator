# Automata Simulator

A command-line C++ application for defining and testing **Deterministic Finite Automata (DFAs)** and **Deterministic Pushdown Automata (DPDAs)**. Users enter a machine's states, alphabets, transitions, and acceptance settings, then test input strings to see whether they are accepted or rejected.

## Features

- **DFA simulation:** define states and transitions, inspect unreachable and dead states, and test input strings.
- **DPDA simulation:** define an input alphabet and stack alphabet, add input-consuming or epsilon transitions, select an acceptance mode, and observe stack-related execution while testing strings.
- **Machine summaries:** review the entered machine before running tests or starting over.
- **Language-emptiness check:** the program reports whether it finds an accepted string. The DPDA search for acceptance by empty stack is bounded by 5,000 iterations; this is a bounded search, not a proof of emptiness when the limit is reached.

## Requirements

- A C++ compiler with C++11 support (for example, GCC or MinGW).
- CMake 3.10 or later (optional, if using the CMake build).
- No third-party libraries are required.

## Build

### Using CMake

Run these commands from the repository root:

```sh
cmake -S . -B build
cmake --build build
```

The executable is placed in the `build` directory. With a single-configuration Windows generator, it is typically `build\automata-simulator.exe`.

### Using GCC or MinGW directly

From the repository root:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Machine.cpp src/Dfa.cpp src/Dpda.cpp -o automata-simulator
```

On Windows, change the output name to `automata-simulator.exe`. Run the resulting executable from the terminal:

```sh
./automata-simulator
```

In PowerShell:

```powershell
.\automata-simulator.exe
```

## Using the simulator

1. Choose **DFA**, **DPDA**, or **Exit** from the startup menu.
2. Follow the prompts to enter the machine definition.
3. Review the displayed definition and choose whether to continue or start over.
4. Enter the number of test strings, then provide each string. A blank line represents the empty string; for a DPDA, `eps` is also accepted as an empty test string.

### DFA input

Provide the states, single-character input alphabet, start state, final states, transition count, and transitions. Each transition consists of a source state, an input symbol, and a destination state. Missing transitions are handled internally using a dead state and result in rejection when reached.

### DPDA input

Provide the states, input alphabet, stack alphabet, initial stack symbol, final states, and transitions. Each transition specifies the current state, next state, input symbol (or `eps` for an epsilon transition), required stack-top symbol, and stack replacement. Use `eps` as the replacement to pop the required stack symbol without pushing a replacement. Choose acceptance by final state or by empty stack.

Input and stack alphabet symbols are single characters. The simulator enforces the DPDA restriction that an epsilon transition and an input-consuming transition cannot both be defined for the same state and stack top.

## Project structure

```text
automata-simulator/
├── include/
│   ├── Dfa.hpp
│   ├── Dpda.hpp
│   ├── Machine.hpp
│   └── Structs.hpp
├── src/
│   ├── Dfa.cpp
│   ├── Dpda.cpp
│   ├── Machine.cpp
│   └── main.cpp
├── .gitignore
├── CMakeLists.txt
├── LICENSE
└── README.md
```

### Source files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Program entry point and machine-selection menu |
| `src/Machine.cpp` | Shared machine input, validation, and display functionality |
| `src/Dfa.cpp` | DFA transition handling, analysis, and string simulation |
| `src/Dpda.cpp` | DPDA stack transitions and string simulation |
| `include/Machine.hpp` | Shared machine class declaration |
| `include/Dfa.hpp` | DFA class declaration |
| `include/Dpda.hpp` | DPDA class declaration |
| `include/Structs.hpp` | Shared transition and display data structures |

## Notes

- The DPDA empty-stack language search has a fixed iteration bound. Reaching that bound should be interpreted as an inconclusive bounded search, not as a mathematical proof that the language is empty.
