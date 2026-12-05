VIRASAT OF WORLD — SplashKit + Raylib (macOS)
Requires installed SplashKit (skm), Raylib, pkg-config and clang++.
Run from this folder: bash run.sh
The SplashKit passport opens first. Close it to launch the Raylib game. Close the game to see the updated passport. Both programs use worldquest_save_60.txt in the same directory. R reloads the passport; arrows select a country.
Separate executables deliberately avoid linking two graphics libraries with overlapping API symbols. program.cpp retains the previous advanced Raylib game; dashboard.cpp implements the SplashKit passport. passport_data.h contains country and destination names. Submit both source files and header, not just program.cpp.
Raylib controls: mouse / arrow puzzle moves, U undo, country search, queue, scroll cultural information. Existing save retained. Session history and fastest time are not persisted.
Native compilation and gameplay not verified; confirm teacher accepts two cooperating executables. Cultural examples are illustrative and not independently fact-checked.
