# Sudoku Game - Qt 5

A classic Sudoku puzzle game built with Qt 5.

## Building

### Prerequisites
- Qt 5 (Core and Widgets modules)
- CMake 3.16 or higher
- C++17 compatible compiler

### Build Instructions

```bash
mkdir build
cd build
cmake ..
make
```

Or on Windows with Visual Studio:
```bash
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build .
```

### Running

```bash
./SudokuGame
```

Or on Windows:
```bash
SudokuGame.exe
```

## Features

- **Three difficulty levels**: Easy, Medium, Hard
- **Real-time validation**: Conflicts are highlighted in red
- **Keyboard navigation**: Arrow keys to move, number keys to input
- **Visual feedback**: Selected cells highlighted, given cells in bold blue
- **Game controls**: Check solution, solve puzzle, clear user inputs
- **Menu system**: Full menu bar with game options

## How to Play

1. Click on a cell or use arrow keys to navigate
2. Enter numbers 1-9 using the keyboard
3. Red cells indicate conflicts (same number in row, column, or 3x3 box)
4. Blue cells indicate your current selection
5. Given cells (in bold blue) cannot be modified
6. Use "Check Solution" to verify your progress
7. Use "New Game" to start a fresh puzzle

## Controls

- **Mouse**: Click to select cells
- **Arrow Keys**: Navigate between cells
- **Number Keys (1-9)**: Enter values
- **Delete/Backspace**: Clear cell value

