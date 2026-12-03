# Graphical-Tags
Tags made with SFML

The 15 puzzle: random start, a menu, smooth tile moves and a solution demo
in two modes — continuous (a move every 0.5 s) and step by step (any key).
Esc returns to the menu.

## Build

Needs CMake 3.21+, a C++17 compiler and SFML 2.5 or 2.6 (SFML 3 does not fit).

### Windows
1. Download SFML 2.6 for your Visual Studio from https://www.sfml-dev.org/download/sfml/2.6.2/
   and unpack it, for example to `C:\libs\SFML-2.6.2`.
2. Build:
   ```bash
   cmake -S . -B build -DSFML_DIR=C:/libs/SFML-2.6.2/lib/cmake/SFML
   cmake --build build --config Release
   ```
   Or open the folder in Visual Studio (File → Open → Folder) and add `SFML_DIR`
   to the CMake settings.
3. Run `build\Release\tags.exe`. The pictures, the font and the SFML dlls are copied next to it.

The old `ConsoleApplication1.vcxproj` still works, but the SFML path in it is set for one computer.

### macOS
```bash
brew install sfml@2
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"
cmake --build build
cd build && ./tags
```

### Linux (Debian / Ubuntu)
```bash
sudo apt install cmake g++ libsfml-dev
cmake -S . -B build
cmake --build build
cd build && ./tags
```

The game looks for `Board.png`, `Tiles.png` and `DejaVuSans.ttf` in the current folder,
so start it from the folder with the program.
