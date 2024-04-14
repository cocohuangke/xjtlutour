# XJTLU Tour - Campus Explorer

A campus exploration game designed for new students of Xi'an Jiaotong-Liverpool University (XJTLU). Players control a campus mascot to explore a virtual campus map, gradually familiarizing themselves with the living area, academic area, and sports area through level-based missions.

## Overview

XJTLU Tour is a 2D exploration game based on a real campus satellite image. Players navigate by clicking on the campus map, and the character automatically paths to the destination using the A\* pathfinding algorithm. Entering a building triggers an info popup, while a level-based mission system guides new students to discover important locations such as the canteen, dormitories, teaching buildings, and sports facilities.

**Target Users**: Incoming students of Xi'an Jiaotong-Liverpool University

**Core Objective**: Help new students quickly familiarize themselves with the campus environment through gamification, reducing the unfamiliarity of their initial days

## Features

- **Campus Map Exploration**: Scrollable map based on real campus satellite imagery; click anywhere to auto-navigate
- **A\* Pathfinding**: 8-directional intelligent pathfinding that automatically avoids buildings and obstacles
- **Building Info System**: Entering a building triggers an info popup displaying the building name, description, and real photo
- **Level-based Mission System**: 3 levels covering three major campus zones, with 21 missions guiding exploration
- **NPC Patrol System**: 3 campus mascot NPCs patrol their respective zones; colliding with them deducts points
- **Sound System**: Background music, mission completion sound effects, and collision sound effects
- **Menu System**: Main menu, pause menu, help instructions, and countdown intro

## Controls

| Action | Input |
|--------|-------|
| Move | Left-click on the target location on the map |
| Pause | `ESC` key |
| Menu Selection | Click buttons with mouse |

## Tech Stack

| Component | Technology |
|-----------|------------|
| Programming Language | C++ (C++17) |
| Graphics Library | [EasyX](https://easyx.cn) (Windows GDI wrapper) |
| Audio | Windows Multimedia API (`mciSendString`) |
| IDE | Visual Studio 2022 |
| Compiler Toolset | MSVC v143 |
| Target Platform | Windows x64 |

## Project Structure

```
xjtlu-tour/
├── src/                          # Source code & VS project
│   ├── main.cpp                  # Program entry point
│   ├── game.h / game.cpp         # Game main loop and state machine
│   ├── maze.h / maze.cpp         # Campus map and maze system
│   ├── astarfinder.h / .cpp      # A* pathfinding algorithm
│   ├── sprite.h / sprite.cpp     # Sprite system (Player + NPC)
│   ├── room.h / room.cpp         # Building info system
│   ├── mission.h / mission.cpp   # Level mission system
│   ├── menu.h / menu.cpp         # Menu interface
│   ├── sound.h / sound.cpp       # Audio control
│   ├── tools.h / tools.cpp       # Utility functions (CSV parsing, transparency rendering)
│   ├── define.h                  # Global definitions
│   ├── fileio.h                  # File I/O
│   ├── testfinder.cpp            # Standalone A* algorithm test
│   ├── xjtlu-tour.sln            # VS solution
│   ├── xjtlu-tour.vcxproj        # VS project file
│   ├── xjtlutour.vcxproj         # VS project file (alternative)
│   ├── res/                      # Resource files
│   │   ├── xjtlumap.jpg          # Campus satellite map
│   │   ├── xjtlumaze.png         # Color-keyed maze image (encodes building zones)
│   │   ├── xpbird.png            # Player sprite (XJTLU bird)
│   │   ├── xphen.png             # NPC sprite (Hen)
│   │   ├── xpowl.png             # NPC sprite (Owl)
│   │   ├── xpcat.png             # NPC sprite (Cat)
│   │   ├── missions.csv          # Mission data
│   │   ├── rooms.csv             # Building info data
│   │   ├── xphenpath.csv         # NPC Hen patrol route
│   │   ├── xpowlpath.csv         # NPC Owl patrol route
│   │   ├── xpcatpath.csv         # NPC Cat patrol route
│   │   ├── Help.txt              # In-game help text
│   │   ├── welcome.jpg           # Welcome screen image
│   │   ├── win.png               # Victory screen image
│   │   ├── *.mp3                 # Audio resources (bgm, goal, hit, readygo, prelude, etc.)
│   │   └── ...                   # Other image resources
├── doc/                          # Design documents
│   ├── design.md                 # Design document (English)
│   └── design.zh.md              # Design document (Chinese)
├── workplace/                    # Design assets & source materials
│   ├── campus_map.pdf            # Official campus map
│   ├── *.psd                     # Photoshop design files
│   └── *.png / *.jpg             # Concept art and screenshots
├── README.md                     # Project README (English)
└── README.zh.md                  # Project README (Chinese)
```

## Build Guide

### Prerequisites

1. **Visual Studio 2022** (or 2019 with v143 toolset)
2. **EasyX Graphics Library**: Download and install from [easyx.cn](https://easyx.cn)

### Build Steps

1. Clone or download this project
2. Install the EasyX library (copy `graphics.h` and `easyx.h` to the VS include directory, and `lib` files to the lib directory)
3. Open `src/xjtlu-tour.sln`
4. Select **x64 | Debug** or **x64 | Release** configuration
5. Build the solution (`Ctrl+Shift+B`)
6. Run (`F5` or `Ctrl+F5`)

### Runtime Notes

- Ensure the `res/` directory is in the same working directory as the executable when launching
- Recommended screen resolution: 1280×860 or higher

## Architecture Overview

```
main.cpp
  └── CGame                          Game main controller
        ├── CMazeMap                  Campus map (satellite image + color-keyed maze)
        ├── CAStarFinder              A* pathfinding engine
        ├── CPlayer                   Player character (XJTLU bird)
        ├── CNPChar × 3               NPCs (Hen / Owl / Cat)
        ├── CRoomManager              Building info popup manager
        ├── CMissionManager           Level mission manager
        ├── CMenu                     Menu interface
        └── CSound                    Audio playback
```

## Data-Driven Design

Game content is configured through CSV files, allowing expansion without code changes:

- **`missions.csv`**: Level mission definitions (level number, task number, task name, building ID, score)
- **`rooms.csv`**: Building information (building ID, name, description, image path, score, level)
- **`xphenpath.csv` / `xpowlpath.csv` / `xpcatpath.csv`**: NPC patrol routes (sequence of building IDs)

## Contact

For any questions, please contact: ke.huang23@xjtlu.edu.cn

