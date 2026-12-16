# Allegro Pacman

A maze game built in C with Allegro 5 for a final hackathon. Collect pellets while four ghosts navigate a grid. Change the chase with timed power-ups, customize the controls and save a local high score.

[Build on Windows](#how-to-build-and-run) · [Controls](#default-controls) · [Debug keys](#extra-testing-keys)

## How a ghost picks its next move

1. [`map.c`](Allegro_pacman/Src/map.c) loads the [30 × 36 maze](Allegro_pacman/Assets/coba.txt). Its `shortest_path_direc` function searches the grid with a queue and returns the next direction toward a target.
2. [`ghost_move_script.c`](Allegro_pacman/Src/ghost_move_script.c) uses that search for different targets, including the player and the ghost cage. It also contains the random movement routine.
3. [`scene_game.c`](Allegro_pacman/Src/scene_game.c) coordinates gameplay. Press **G** during a run to inspect collision boxes, then compare movement before and after collecting a power pellet.

## Features

- Classic Pac-Man style maze gameplay
- Four ghosts with movement logic
- Score and high score system
- Custom map loaded from `Assets/coba.txt`
- Player skin selection
- Background music and sound effects
- Settings menu for volume, mute, skin, and key binding
- Power-ups:
  - `P`: power pellet, ghosts become vulnerable
  - `F`: freezes ghosts temporarily
  - `S`: increases player speed temporarily
- Debug and cheat keys for testing

## How To Play

1. Start the game.
2. On the main menu, type your name.
3. Press `Enter`, or click after entering a name, to start.
4. Move around the maze and collect pellets.
5. Avoid ghosts unless a power pellet is active.
6. Clear all pellets to win.
7. Your score is saved to the high score list after winning or losing.

## Default Controls

| Action | Key |
| --- | --- |
| Move up | `W` |
| Move down | `S` |
| Move left | `A` |
| Move right | `D` |
| Confirm menu input | `Enter` |
| Delete menu name character | `Backspace` |
| Exit from main menu | `Esc` |

The movement keys can be changed in the settings menu.

## Menu Guide

### Main Menu

- Type your player name before starting.
- Click the gear icon in the top-right corner to open settings.
- Click the high score icon to show or hide the high score list.
- Press `Enter` after typing a name to begin.

### Settings Menu

In settings, you can:

- Change BGM volume.
- Change sound effect volume.
- Mute or unmute BGM and sound effects.
- Switch player skin:
  - Default Pac-Man
  - Duck skin
  - Pokeball skin
- Remap movement controls.

To remap a movement key:

1. Click one of the movement direction buttons.
2. Press the key you want to use.
3. Press `Enter` to save settings and return to the main menu.

## Extra Testing Keys

These keys are useful during development or demos:

| Action | Key |
| --- | --- |
| Toggle collision cheat | `C` |
| Toggle hitbox debug view | `G` |
| Send ghosts back to cage | `K` |
| Stop or resume ghosts | `Ctrl + S` |
| Toggle wall pass-through | `Ctrl + L` |

## Project Structure

```text
Allegro_pacman/
+-- Allegro_pacman.sln          Visual Studio solution
+-- Allegro_pacman/             Main project folder
|   +-- Src/                    Source code
|   +-- Assets/                 Images, fonts, music, and maps
|   +-- packages.config         NuGet package list
|   +-- hs.txt                  High score data
+-- packages/                   Allegro NuGet packages, if included locally
+-- .vscode/                    Optional VS Code build/debug config
```

## Requirements

This project is intended for Windows.

Install:

- Visual Studio 2022 Community or Visual Studio 2022 Build Tools
- Workload: **Desktop development with C++**
- NuGet package restore support from Visual Studio

The project depends on:

- `Allegro 5.2.9`
- `AllegroDeps 1.14.0`

## How To Build And Run

### Visual Studio

1. Open `Allegro_pacman.sln`.
2. Set the configuration to `Debug`.
3. Set the platform to `x64`.
4. If Visual Studio asks to restore NuGet packages, allow it.
5. If packages are missing, right-click the solution and choose **Restore NuGet Packages**.
6. Press `Ctrl+F5` to run without debugging, or `F5` to run with debugging.

Recommended configuration:

```text
Debug | x64
```

### Command Line

From the outer project folder:

```powershell
& "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" .\Allegro_pacman.sln /t:Build /p:Configuration=Debug /p:Platform=x64 /m
```

If you use Visual Studio Build Tools, your MSBuild path may be:

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" .\Allegro_pacman.sln /t:Build /p:Configuration=Debug /p:Platform=x64 /m
```

After building, run:

```text
x64\Debug\Allegro_pacman.exe
```

## Notes For GitHub Users

The source code and assets are required for the game to work. Keep these folders in the repository:

- `Allegro_pacman/Src`
- `Allegro_pacman/Assets`
- `Allegro_pacman/packages.config`

The `packages` folder may be ignored by Git. If it is not included after cloning, restore NuGet packages in Visual Studio before building.

Build output folders such as `Debug`, `Release`, and `x64` do not need to be uploaded.

## Troubleshooting

### Missing Allegro DLL

Rebuild the project. Allegro DLL files are copied to the output folder during build.

### Assets do not load

Make sure the `Assets` folder exists and the project was built normally. The build setup copies `Assets` next to the executable.

### NuGet package error

Open the solution in Visual Studio and run **Restore NuGet Packages**.

### MSBuild not found

Install Visual Studio 2022 or Visual Studio 2022 Build Tools with the **Desktop development with C++** workload.
