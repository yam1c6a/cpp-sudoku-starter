# C++ Sudoku Practice  

📕 日本語版はこちら: [README.md](README.md)

**An educational project to learn everything from C++ basics to advanced topics**

Using both a CLI version (console) and a GUI version (raylib),  
this is a learning-oriented project where you can study  
**C++, algorithms, CMake, raylib, and GitHub** all together.

## What you can learn from this material
### Sudoku logic
- 2D arrays (9×9 Board structure)
- Row, column, and 3×3 block checks
- Solver using recursion (backtracking)
- Puzzle generation algorithm with a unique solution

### Differences between GUI and CUI
- CLI (standard input/output)
- Rendering and input handling with GUI (raylib)

### Development environment
- CMake fundamentals
- Source control with GitHub
- Cross-platform project structure

## Folder structure
```
sudoku-cpp-practice/
├─ README.md
├─ LICENSE
├─ cli/
│  ├─ CMakeLists.txt
│  └─ src/main.cpp
└─ gui-raylib/
   ├─ CMakeLists.txt
   └─ src/main.cpp
```

## Setup (common)
### Windows
- Visual Studio 2022 Build Tools
- CMake
- Git

### macOS
```
brew install cmake git
xcode-select --install
```

### Linux
```
sudo apt update
sudo apt install cmake g++ git build-essential
```

## CLI version (entry point for learning)
```
cd cli
mkdir build
cd build
cmake ..
cmake --build .
```
Run:
- Windows → `.\Debug\sudoku.exe`
- macOS/Linux → `./sudoku`

### CLI version behavior
- Generate a new puzzle
- Press Enter to display the solution
- Extremely detailed comments inside the code

---

# 4. How to build the GUI version (raylib)

* raylib is automatically downloaded and built by CMake.

## Common for Windows / macOS / Linux

```bash
cd gui-raylib
mkdir build
cd build
cmake ..
cmake --build .
```

Run:
- Windows → `.\Debug\sudoku.exe`
- macOS/Linux → `./sudoku`

### GUI controls
- Click to select a cell
- 1–9: Enter numbers (numpad supported)
- 0 / Del: Clear
- H: Show mistakes in red (hint)
- N: New puzzle
- S: Show the full solution

## Sudoku algorithm overview
- `FindEmpty()` : Find an empty cell
- `IsValid()` : Check if a number can be placed
- `Solve()` : Recursive backtracking
- `SolveCount()` : Check the number of solutions
- `GeneratePuzzle()` : Generate a puzzle with a unique solution

## Recommended learning route
1. Read CLI version main.cpp  
2. Understand Solve()  
3. Understand GeneratePuzzle()  
4. Read GUI version main.cpp  
5. Review input handling and rendering  
6. Try adding new features

## License
MIT License

## Purpose of this material
- Learn C++ in a fun way
- Learn the flow of making a game
- Understand GUI and CLI
- Get familiar with algorithms
- Learn how to use GitHub

Improvements and suggestions are welcome via Issues / Pull Requests!
