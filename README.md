# VIRASAT OF WORLD

## Project Overview

Virasat of World is an interactive 3D educational game developed using C++, Raylib and SplashKit. The game allows players to explore 60 heritage destinations across 20 countries while learning about their history, architecture, culture, traditions and food.

## Key Features

- Interactive 3D gameplay
- 20 countries and 60 heritage destinations
- Cultural and historical information
- Interactive puzzles
- Country search functionality
- Queue-based exploration
- Undo functionality
- Heritage passport dashboard
- Saved game progress

## Technologies Used

- C++
- Raylib
- SplashKit
- macOS
- Visual Studio Code

## Project Files

| File | Description |
|---|---|
| program.cpp | Main Raylib 3D game |
| dashboard.cpp | SplashKit heritage passport |
| passport_data.h | Country and destination data |
| run.sh | Compilation and execution script |
| worldquest_save_60.txt | Saved game progress |
| README.md | Project documentation |

## System Requirements

- SplashKit (skm)
- Raylib
- pkg-config
- clang++
- macOS

## How to Run

Open the project folder in the terminal and execute:

```bash
bash run.sh
```

The program runs in the following sequence:

1. SplashKit Heritage Passport opens.
2. Close the passport to launch the 3D game.
3. Explore countries and heritage destinations.
4. Close the game to view the updated heritage passport.

## Game Controls

- Mouse and arrow keys: Puzzle interaction
- U: Undo
- Country search: Find countries
- Scroll: Read cultural information
- Left/Right arrows: Select countries in the passport
- R: Reload passport progress
- Esc: Close the passport

## System Architecture

The project uses two separate executables to avoid conflicts between Raylib and SplashKit graphics libraries. Both programs communicate through a shared save file, allowing the heritage passport to display the player's progress.

## Project Purpose

The purpose of this project is to combine programming, interactive gaming and cultural education into an engaging learning experience that promotes awareness of global heritage.

## Limitations

- Session history and fastest completion time are not permanently stored.
- Native compilation and gameplay require verification.
- Cultural information is illustrative and has not been independently fact-checked.
- The two-executable architecture is subject to teacher approval.

## Academic Project

Developed for SIT102 as an educational programming project.
