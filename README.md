# CS26B Tetris Project

**Name:** Ali Raza

**Roll Number:** BSCS26040

**Deadline:** 16 December 2026

---

## About

Play the classic Tetris game and understand how it is played and all of its rules. Then
use the boilerplate code here to design your own implementation and the interface of the
game in C++. The helper files open a window, show your `Picture`, and read the keyboard
and mouse. Everything else is up to you.
Read `manual/manual.pdf` for the full project description.

## Files

| File | What it is |
|------|------------|
| `picture.h` | The `Picture` struct that the window shows. You may change and extend it. |
| `helper.h`, `helper.cpp` | Helper functions for the window, keyboard, mouse and time. **Do not change these.** |
| `tetris.cpp` | A minimal `main()` that opens the window and shows the main loop. Start your project here. |

## 1. Install raylib (once)

**Windows**
1. Download the raylib installer from https://www.raylib.com (click *Download*; if a donation box appears you can skip it).
2. Run it and keep the default folder `C:\raylib`. It also installs a `g++` compiler (w64devkit).

**macOS**
1. Install Homebrew from https://brew.sh if you do not have it.
2. Run: `brew install raylib`

**Linux**
- Fedora: `sudo dnf install raylib-devel`
- Arch: `sudo pacman -S raylib`
- Ubuntu / Debian / WSL (build from source):
  ```
  sudo apt install build-essential git libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
  git clone --depth 1 https://github.com/raysan5/raylib.git
  cd raylib/src
  make PLATFORM=PLATFORM_DESKTOP
  sudo make install
  ```

## 2. Compile and run

**Windows**: open `C:\raylib\w64devkit\w64devkit.exe`, `cd` into your project folder, then:
```
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe
```

**macOS**: open Terminal, `cd` into your project folder, then:
```
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app
```

**Linux**: open a terminal, `cd` into your project folder, then:
```
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
```

If you add your own `.cpp` files, add them to the command, e.g. `g++ tetris.cpp helper.cpp board.cpp ...`

## Helper functions at a glance

```cpp
bool display(Picture& img, int fps);   // show img; returns false when the window is closed
void close_display();                  // close the window yourself

Position get_mouse_pos();              // mouse .x and .y
bool is_mouse_left_down();             // held   (every frame)
bool is_mouse_left_pressed();          // clicked (once)
bool is_mouse_right_down();
bool is_mouse_right_pressed();

bool is_key_down(int key);             // held   (every frame), e.g. is_key_down('A')
bool is_key_pressed(int key);          // pressed (once),      e.g. is_key_pressed(257) for Enter

double get_time();                     // seconds since the window opened
```
The key code table is at the bottom of `helper.h` and at the end of the manual.

## Tips

- `img.pic[y][x][c]`: **row first, then column**. `(0,0)` is the **top-left** corner. `c` is 0 = red, 1 = green, 2 = blue (0–255).
- Keep your `Picture` variables **global** and pass them to functions **by reference** (`Picture& img`). A picture is about 3 MB.
- Always check that `x` and `y` are inside `0..W-1` and `0..H-1` before writing a pixel.
- Redraw the whole picture every frame: background first, then the board and the pieces on top.
- Use `get_time()` to decide when the piece falls one more row, not the number of frames.
- Use `is_key_pressed` when something should happen **once** per press (e.g. rotate), and `is_key_down` when it should keep happening while held (e.g. soft drop).
- Do not use `std::cin` inside the `display` loop. The window freezes while it waits.
- Esc does **not** close the window, so you can use it in your program.

## Common problems

| Problem | Fix |
|---------|-----|
| `raylib.h: No such file or directory` | raylib is not installed, or the `-I`/`-L` paths in the command are wrong. |
| `undefined reference to display(...)` | You forgot `helper.cpp` (or one of your files) in the `g++` command. |
| Program crashes at start | A `Picture` declared inside a function, or passed without `&`. Make it global. |
| Program crashes when a piece reaches the edge | You are writing outside the picture or the board array. Check bounds. |
| One key press moves or rotates the piece many times | Use `is_key_pressed` instead of `is_key_down`. |
| Pieces fall faster or slower on another computer | Use `get_time()` for the fall timing instead of counting frames. |

## Submission

Put your roll number in a comment at the very top of **every** file you write (e.g. `// Roll number: 26XXXXX`).
Leave the helper files unchanged; they do not need it. Keep all your source files (`.cpp`/`.h`, including the helper files)
in a Git repository and push it to GitHub. **Submit the link to your repository** before the deadline.
Make sure the repository is accessible to the course staff. Do not commit `.exe` or other compiled files.

**Commit frequently.** Your commit history is used to see how your project progressed, and
**regular, meaningful commits carry marks**. A project pushed in one or two commits at the end
will lose these marks.

---

## My Project (fill this in)

**How to use my program (controls):**

- **Left arrow / Right arrow**: move the falling piece one column left or right
- **Up arrow**: rotate the falling piece 90° clockwise (only if the turned piece fits)
- **Q**: quit
- Pieces fall by themselves, one row every 0.2 seconds
- The score and the "GAME OVER" message are printed in the terminal window

**Features that work:**

- 10 × 20 board drawn as 30 × 30 pixel squares with thin grid lines between them
- The board is stored as one long array of 200 numbers (`board[row * cols + col]`); 0 = empty, 1–7 = which piece landed there
- All 7 classic pieces (I, O, T, S, Z, J, L), each with its own colour
- Piece shapes are stored as bits (one number per row of a 4 × 4 box) and read back with `% 2` and `/ 2`
- Each piece has all 4 rotations stored, so pieces turn in place like the classic game
- Collision checking (`canGo`): pieces cannot go through the walls, the floor or landed blocks
- Pieces fall on a timer using `get_time()`, so the speed is the same on any computer
- When a piece lands it is written into the board (`placed`) and a new random piece appears
- Full rows are cleared and everything above drops down (several rows at once work too)
- Scoring like the original Nintendo Tetris: 1 row = 40, 2 rows = 100, 3 rows = 300, 4 rows = 1200
- Game over when a new piece has no room at the top; the final score is printed

**Extra features (bonus):**

- Custom earthy colour palette and a dark brown grid-line colour
- Rotation uses all 4 stored turns per piece, so pieces spin around their middle instead of jumping sideways

**Known problems / things that do not work:**

- After game over, Q does not close the game; close it with the window's X button
- The very first piece is always the same (the I piece); every piece after it is random
- Rotating right next to a wall does nothing if the turned piece would not fit ; move away from the wall first
- The score is only shown in the terminal, not inside the game window
- There is no restart; run the program again to play again
 