# XJTLU Tour Design Document

## 1. Project Overview

### 1.1 Background

Every autumn, Xi'an Jiaotong-Liverpool University (XJTLU) welcomes a large number of new students who are unfamiliar with the campus environment. It takes considerable time for them to adapt to the locations and functions of facilities such as the canteen, dormitories, teaching buildings, and sports fields. Traditional campus orientation methods (paper maps, volunteer-guided tours) suffer from limited coverage, one-way information delivery, and a lack of engagement.

XJTLU Tour aims to help new students gradually familiarize themselves with the campus through a fun and engaging exploration process, transforming "passive information reception" into "active discovery and exploration."

### 1.2 Target Users

- **Primary Users**: Incoming students of Xi'an Jiaotong-Liverpool University
- **Secondary Users**: Visitors interested in the XJTLU campus, current students

### 1.3 Core Objectives

1. Help new students quickly build spatial awareness of the campus
2. Guide students to understand the functions of important campus locations through missions
3. Lower the psychological barrier to information acquisition through game mechanics
4. Provide a repeatable, self-paced exploration experience

### 1.4 Design Philosophy

- **Progressive Exploration**: Divide the campus into Living Area → Academic Area → Sports Area through a level system, moving from near to far, from daily life to academics
- **Realistic Foundation**: Use actual campus satellite imagery as the map to ensure virtual exploration aligns with real-world perception
- **Data-Driven**: Building information, mission content, and NPC routes are all configured through CSV files for easy content updates

---

## 2. Game Design

### 2.1 Game Genre

2D top-down campus exploration game combining pathfinding navigation with mission collection mechanics.

### 2.2 Game Flow

```
Main Menu ──→ Countdown(3-2-1-Start!) ──→ Game Main Loop ──→ Completion/Exit
                    ↑                           │
                    │    ┌── Pause Menu ←── ESC ─┤
                    │    │   ├─ Resume Game ──────→│
                    │    │   ├─ Restart ──────────→│
                    │    │   ├─ Game Help ──→ Help Page
                    │    │   └─ Exit Game ──→ Exit
                    │    └────────────────────────┘
                    └──────────────────────────────┘
```

### 2.3 Game Main Loop

The game runs at approximately 100fps (10ms interval timer), executing each frame:

1. **Input Processing**: Detect mouse clicks (set movement target), keyboard ESC (pause)
2. **Player Movement**: Automatically advance along the A\*-computed path
3. **NPC Movement**: 3 NPCs move along their respective patrol routes
4. **Collision Detection**: Pixel-level collision detection between player and NPCs
5. **Building Detection**: Trigger info popup when player enters a building zone
6. **Mission Detection**: Check current level mission completion status
7. **Camera Follow**: Auto-adjust viewport to center on the player
8. **Rendering**: Draw map → NPCs → player → info window → mission panel → HUD

### 2.4 Game State Machine

| State | Code | Description |
|-------|------|-------------|
| `gsStarting` | 0 | Countdown preparation phase |
| `gsRunning` | 1 | Game running |
| `gsMainMenu` | 2 | Main menu |
| `gsPauseMenu` | 3 | Pause menu |
| `gsHelp` | 4 | Help page |
| `gsEnding` | 5 | Game completion |
| `gsAbout` | 6 | About page |
| `gsExit` | 7 | Exit game |

---

## 3. Campus Zone Design

The campus map is divided into three major functional zones, corresponding to the game's three levels:

### 3.1 Living Area (LIFE Zone) — Level 1

The area new students encounter first, covering daily life facilities.

| Building ID | Name | Color Key | Description |
|-------------|------|-----------|-------------|
| LIFE_CANTEEN | Canteen | 0xFFAA00 | Main campus canteen |
| LIFE_SHOPS | Convenience Store | 0xFFAAB0 | Daily shopping |
| LIFE_PLAZA1 | Plaza 1 | 0xFFCC40 | Leisure plaza |
| LIFE_PLAZA | Central Plaza | 0xFFCC00 | Campus central hub |
| LIFE_PLAZA2 | Plaza 2 | 0xFFCC30 | Dining plaza (milk tea, etc.) |
| LIFE_WX01 | Wenxing 1F | 0xFFCC10 | Delivery / Hotel |
| LIFE_WX02 | Wenxing 2F | 0xFFCC20 | Dining |
| LIFE_WX05 | Wenxing 5F | 0xFFBB50 | Student gatherings |
| LIFE_WY0102 | Wenyuan 1-2F | 0xFFAA10 | Female dormitory |
| LIFE_WY03 | Wenyuan 3F | 0xFFAA30 | Male dormitory |
| LIFE_WY04-08 | Wenyuan 4-8F | 0xFFAA40-80 | Dormitory buildings |
| LIFE_MBA | MBA Building | 0xFFBB00 | MBA teaching building |

**Level 1 Missions (10 tasks)**:

| # | Mission | Target Building | Score |
|---|---------|----------------|-------|
| 1 | Go to the canteen for meals | LIFE_CANTEEN | 20 |
| 2 | Go to the convenience store for snacks | LIFE_SHOPS | 20 |
| 3 | Take a walk at the central plaza | LIFE_PLAZA1 | 20 |
| 4 | Pick up a package at the post station | LIFE_POST | 50 |
| 5 | Get fried chicken at KFC | LIFE_PLAZA | 50 |
| 6 | Check in at the hotel in Wenxing | LIFE_WX01 | 30 |
| 7 | Buy milk tea at ChaPanda | LIFE_PLAZA2 | 40 |
| 8 | Meet classmates at Wenxing 5F | LIFE_WX05 | 60 |
| 9 | Have a meal at Wenxing | LIFE_WX02 | 20 |
| 10 | Go to sleep at the dormitory | LIFE_WY03 | 50 |

### 3.2 Academic Area (NORTH Zone) — Level 2

The North Campus academic building complex, the primary area for classes.

| Building ID | Name | Color Key | Description |
|-------------|------|-----------|-------------|
| NORTH_FB | FB Building | 0x88AA10 | Exam building |
| NORTH_CB | CB Building | 0x88AA20 | CCT course building |
| NORTH_HALL | Library Hall | 0x88BB00 | Library main entrance |
| NORTH_SA | SA Building | 0x88CC10 | EAP courses |
| NORTH_SB | SB Building | 0x88CC20 | MTH007 courses |
| NORTH_SC | SC Building | 0x88CC30 | MTH019 courses |
| NORTH_SD | SD Building | 0x88CC40 | JP001 courses |
| NORTH_EE | EE Building | 0x88CC80 | LIF courses |
| NORTH_EB | EB Building | 0x88CCA0 | PHY courses |
| NORTH_TOWER | Library Tower | 0x88CC70 | Library upper floors |
| NORTH_PLAZA | North Campus Plaza | 0x88CC60 | Academic area center |
| NORTH_XJTI01-10 | Research Institute 1-10 | 0x88BB10-A0 | XJTLU Research Institute |
| NORTH_PB | PB Building | 0x88CC50 | Teaching building |
| NORTH_MB | MB Building | 0x88CC90 | Teaching building |

**Level 2 Missions (9 tasks)**:

| # | Mission | Target Building | Score |
|---|---------|----------------|-------|
| 1 | Take an exam at FB | NORTH_FB | 30 |
| 2 | Visit the North Campus Plaza | NORTH_PLAZA | 40 |
| 3 | Attend EAP at SA | NORTH_SA | 50 |
| 4 | Attend MTH007 at SB | NORTH_SB | 20 |
| 5 | Attend MTH019 at SC | NORTH_SC | 10 |
| 6 | Attend JP001 at SD | NORTH_SD | 30 |
| 7 | Attend CCT at CB | NORTH_CB | 40 |
| 8 | Attend LIF at EE | NORTH_EE | 50 |
| 9 | Attend PHY at EB | NORTH_EB | 60 |

### 3.3 Sports Area (SOUTH Zone) — Level 3

South Campus sports and recreation facilities.

| Building ID | Name | Color Key | Description |
|-------------|------|-----------|-------------|
| SOUTH_AS | AS Building | 0x11AA10 | Academic activity center |
| SOUTH_IR | IR Building | 0x11AA20 | International relations building |
| SOUTH_BS | BS Building | 0x11AA30 | Business school |
| SOUTH_IA | IA Building | 0x11AA40 | International academy |
| SOUTH_HS | HS Building | 0x11AA60 | Health sciences building |
| SOUTH_ES | ES Building | 0x11BB10 | Engineering sciences building |
| SOUTH_DB | DB Building | 0x11BB20 | Design building |
| SOUTH_BSKBALL | Basketball Court | 0x11CC10 | Outdoor basketball court |
| SOUTH_FTBALL | Football Field | 0x11CC20 | Outdoor football field |
| SOUTH_TENNIS | Tennis Court | 0x11CC30 | Outdoor tennis court |
| SOUTH_GYM | Gymnasium | 0x11CC40 | Comprehensive gymnasium |

**Level 3 Missions (2 tasks, to be expanded)**:

| # | Mission | Target Building | Score |
|---|---------|----------------|-------|
| 1 | Attend an activity at AS | SOUTH_AS | 20 |
| 2 | Play football at FTBALL | SOUTH_FTBALL | 80 |

---

## 4. System Design

### 4.1 Map System (CMazeMap)

#### 4.1.1 Dual-Layer Map Architecture

The map system uses a "satellite image + color-keyed maze" dual-layer architecture:

- **Visual Layer** (`xjtlumap.jpg`): Campus satellite/aerial photo, serving as the visual rendering layer — the map the player sees
- **Logic Layer** (`xjtlumaze.png`): A color-keyed encoding image at the same scale as the satellite image, where each pixel represents a 4×4 map cell

#### 4.1.2 Color Key Encoding Rules

| Pixel Color | Meaning | Purpose |
|-------------|---------|---------|
| `0x00FFFFFF` (white) | Road | Walkable area |
| `0x00000000` (black) | Wall/Obstacle | Not walkable |
| Other colors | Building zone | Walkable + triggers building event |

Each building zone is encoded with a unique RGB color value, associated with a building identifier through the `Building` mapping table. Color values are segmented by zone:

- **LIFE Zone**: `0xFFxxxx` (high byte = FF)
- **NORTH Zone**: `0x88xxxx` (high byte = 88)
- **SOUTH Zone**: `0x11xxxx` (high byte = 11)

#### 4.1.3 Maze Generation

The `sampling()` utility function can automatically downsample a high-resolution satellite image into a low-resolution color-keyed maze image:

1. Divide the satellite image into blocks by `cellsize` (default 4px)
2. Count the frequency of all pixel colors within each block
3. Use the most frequent color as the color key for that block
4. Output as the maze image

#### 4.1.4 Coordinate System

- **Maze Coordinates**: Logical coordinates in pixels (x, y), corresponding to pixel positions in the maze image
- **Screen Coordinates**: Actual rendering positions, affected by viewport offset
- **Conversion Formulas**:
  - Maze → Screen: `screenX = mazeX * cellSize + offsetX`
  - Screen → Maze: `mazeX = (screenX - offsetX) / cellSize`

#### 4.1.5 Camera System

The `autoCenter()` method calculates viewport offset centered on the player's position, ensuring the player is always at the screen center. Boundary constraints prevent the viewport from exceeding the map boundaries.

### 4.2 Pathfinding System (CAStarFinder)

#### 4.2.1 Algorithm Selection

Uses the A\* pathfinding algorithm with 8-directional movement:

- **4 cardinal directions** (up, down, left, right): step cost = 1
- **4 diagonal directions**: step cost = √2 ≈ 1.414

#### 4.2.2 Heuristic Function

Uses Manhattan distance as the heuristic function h(x):

```
h(x) = |current.x - end.x| + |current.y - end.y|
```

#### 4.2.3 Data Structures

- **Open Set**: `multiset<PathNode*, NodeCompare>`, sorted by f(x)=g(x)+h(x), best node at `begin()`
- **Close Set**: `multiset<PathNode*, NodeCompare>`, stores processed nodes
- **Visit Record**: `byte* mVisited` bitmap, trading space for time to avoid repeated visits

#### 4.2.4 Walkability Criteria

A node is walkable if any of the following conditions is met:
1. It is a road pixel (white)
2. It has the same color as the start point (start building zone)
3. It has the same color as the end point (target building zone)

This design allows pathfinding to traverse building zones to reach the target building.

#### 4.2.5 Two Implementations

- **`findPath()`**: Optimized version, uses `mVisited` bitmap for fast visited-check
- **`findPathB()`**: Original version, linear search in Open/Close sets, supports path updates (updates g-value and parent node when a shorter path is found)

### 4.3 Sprite System (CSprite / CPlayer / CNPChar)

#### 4.3.1 Base Class CSprite

| Property | Type | Description |
|----------|------|-------------|
| mx, my | int | Maze coordinate position |
| mBirthPos | POINT | Birth point |
| mImage | IMAGE | Sprite image |
| mAlpha | byte | Opacity (0-255), used for flicker effect |
| mPath | vector\<POINT\> | Current movement path |
| mStep | int | Current path step index |
| mSpeed | int | Movement speed (steps per frame) |

**Core Methods**:
- `autoGo()`: Automatically move along the path, returns true when destination is reached
- `draw()`: Draw the sprite, supports opacity gradient (flicker recovery effect)
- `isHit()`: Pixel-level collision detection — first calculates rectangle intersection, then compares non-transparent area overlap pixel by pixel

#### 4.3.2 Player (CPlayer)

- Initial score: 100
- `startGoto(POINT)`: Receives screen coordinates, converts to maze coordinates, then calls A\* pathfinding
- `updateScore(int)`: Increase/decrease score (add points for completing missions, deduct for NPC collisions)
- Movement speed: 4 steps/frame

#### 4.3.3 NPCs (CNPChar)

3 NPCs each patrol a campus zone:

| NPC | Sprite | Patrol Zone | Patrol Route |
|-----|--------|-------------|--------------|
| XPHen | Hen | Living Area | Canteen → Plaza → Wenxing 1F → Wenxing 5F → Canteen (loop) |
| XPOwl | Owl | Academic Area | FB → CB → SD → SA → Plaza → EE → Tower → Library → FB (loop) |
| XPCat | Cat | Sports Area | AS → IR → IA → BS → HS → ES → DB → Basketball → Football → Tennis → Gym → AS (loop) |

NPC patrol routes are loaded from CSV files. When an NPC reaches the end of its current path, it automatically switches to the next route, cycling continuously.

**Reserved Extension Interfaces** (not yet implemented):
- `tracePlayer()`: Track the player's position and change patrol route
- `detectPlayer()`: Detect the player within a certain range
- `attackPlayer()`: Actively attack the player

### 4.4 Building Info System (CRoomManager)

#### 4.4.1 Data Structure

```cpp
struct Room {
    wstring mName;      // Building name
    wstring mNote;      // Building description
    wstring mImgfile;   // Real photo image path
    int mScore;         // Exploration score
    int mLevel;         // Associated level
};
```

Building data is stored in `map<DWORD, Room>`, indexed by building color key.

#### 4.4.2 Trigger Mechanism

When the player moves to a new position, `CGame::runGame()` calls `checkRoom(key)` to check if the current pixel color key corresponds to a known building. If matched:

1. Load the building's real photo
2. Set the display timer (150 frames)
3. Return the building's exploration score

#### 4.4.3 Display Effect

Building info is displayed as a semi-transparent black background popup containing:
- Building real photo (upper portion)
- Building name (text)
- Building description (text, supports multi-line)

The popup auto-disappears after 150 frames, or can be immediately closed by mouse click.

### 4.5 Mission System (CMissionManager)

#### 4.5.1 Data Structure

```cpp
struct Task {
    int level;              // Level number
    int num;                // Task sequence number
    wstring name;           // Task name
    DWORD key;              // Target building color key
    int mScore;             // Completion score
    bool isAccomplished;    // Whether completed
};
```

Tasks are grouped by level and stored in `vector<vector<Task>>`.

#### 4.5.2 Level Progression

- When all tasks in the current level are completed, the game automatically advances to the next level
- The mission panel is always displayed on the right side of the screen, showing the current level's task list
- Completed tasks are marked with "✔", incomplete tasks with "✘"
- When all levels are completed, "Congratulations, all complete!" is displayed

#### 4.5.3 Mission Detection

Each frame, when the player moves to a new position, `checkMission(key)` checks if the current color key matches an incomplete task in the current level. If matched, the task is marked as completed and the score is accumulated.

### 4.6 Menu System (CMenu)

#### 4.6.1 Menu Types

| Menu | Buttons | Description |
|------|---------|-------------|
| Main Menu | Start Game, Exit Game | Game launch screen |
| Pause Menu | Resume Game, Restart, Game Help, Exit Game | Triggered by ESC |
| Help Page | — | Reads from Help.txt, press any key to return |
| Countdown | — | 3→2→1→Start! animation |

#### 4.6.2 Button Interaction

The `CButton` class implements rectangular buttons, detecting whether the left mouse click position falls within the button's rectangular area and returning the corresponding state code.

#### 4.6.3 Countdown Animation

The 3-2-1 countdown uses a gradient effect: numbers gradually brighten from dark to light, switching one number per second, then displaying "Start!" for 0.5 seconds before entering the game.

### 4.7 Audio System (CSound)

Implemented based on Windows MCI (Media Control Interface), controlling audio playback through `mciSendString` commands.

| Sound ID | File | Purpose |
|----------|------|---------|
| BGM | bgm.mp3 | Game background music (looping) |
| goal | goal.mp3 | Mission completion / building reached |
| hit | hit.mp3 | NPC collision |
| readygo | readygo.mp3 | Countdown start |
| prelude | prelude.mp3 | Menu background music |

Audio state management: checks current status before playing to avoid duplicate playback; pause/resume is used for music transitions during menu switching.

### 4.8 Utility Functions

#### 4.8.1 CSV Parser

`readCSV()` supports:
- Comma-separated fields
- Double-quoted fields (containing commas, newlines)
- Double-quote escaping (`""` → `"`)
- Multi-line fields (newlines within quotes)

#### 4.8.2 Transparency Rendering

- `putImageMask()`: Mask rendering using the upper-left pixel color as the transparent color
- `putImageMaskAlpha()`: Mask rendering with variable opacity support
- `putImageAlpha()`: PNG alpha channel transparency rendering
- `fillRectangleAlpha()`: Semi-transparent rectangle fill

---

## 5. Data Format Specifications

### 5.1 missions.csv

```csv
Level,TaskNumber,TaskName,BuildingID,Score
1,1,Go to the canteen for meals,LIFE_CANTEEN,20
```

| Field | Type | Description |
|-------|------|-------------|
| Level | int | Incrementing from 1 |
| TaskNumber | int | Sequence number within the level |
| TaskName | wstring | Text displayed on the mission panel |
| BuildingID | string | Key name in the `Building` mapping table |
| Score | int | Points awarded for completing the task |

### 5.2 rooms.csv

```csv
BuildingID,BuildingName,BuildingDescription,ImagePath,Score,Level
LIFE_WY0102,Wenyuan 1F,Female dormitory,res\wydorm.jpg,10,1
```

| Field | Type | Description |
|-------|------|-------------|
| BuildingID | string | Key name in the `Building` mapping table |
| BuildingName | wstring | Popup title |
| BuildingDescription | wstring | Popup description (supports newlines within quotes) |
| ImagePath | string | Relative path to the building's real photo |
| Score | int | Points awarded for exploring the building |
| Level | int | Associated level |

### 5.3 NPC Patrol Route CSV

```csv
BuildingID1
BuildingID2
BuildingID3
...
```

One building identifier per line. NPCs patrol between adjacent buildings in sequence, returning to the first building after the last to form a loop.

---

## 6. Rendering Pipeline

Per-frame rendering order (later draws overlay earlier draws):

1. **Map Layer**: `mMap.drawMap()` — Draw campus satellite image (viewport-clipped)
2. **NPC Layer**: `mXPHen.draw()` → `mXPOwl.draw()` → `mXPCat.draw()` — Draw 3 NPC sprites
3. **Player Layer**: `mPlayer.draw()` — Draw player sprite
4. **Info Window Layer**: `mRoomManager.draw()` — Building info popup (semi-transparent background)
5. **Mission Panel Layer**: `mMissionManager.draw()` — Right-side mission list
6. **HUD Layer**: Timer, score display

Uses EasyX's `BeginBatchDraw()` / `FlushBatchDraw()` double-buffering mechanism to prevent flickering.

---

## 7. Collision System

### 7.1 Collision Detection Process

1. **Rectangle Intersection Test**: Calculate the intersection of two sprites' bounding rectangles
2. **Pixel-Level Detection**: Compare pixels within the intersection area
   - Use the sprite image's upper-left pixel as the transparent mask color
   - Collision is detected when both sprites have non-transparent pixels at the same position

### 7.2 Collision Effects

- Player sprite flickers (alpha gradually recovers from 0 to 255)
- 1 point deducted
- Collision sound effect played

---

## 8. Scoring System

| Event | Score Change |
|-------|-------------|
| Initial score | 100 |
| Reach a building (defined in rooms.csv) | +corresponding score |
| Complete a mission (defined in missions.csv) | +corresponding score |
| Collide with NPC | -1 |

Score is displayed in real-time in the upper-right corner of the screen.

---

## 9. Future Expansion

### 9.1 Reserved Interfaces

The following methods are declared but not yet implemented in the `CNPChar` class:

- `tracePlayer()`: NPC tracks the player's position and changes patrol route
- `detectPlayer()`: NPC detects the player within a certain range
- `attackPlayer()`: NPC actively attacks the player

### 9.2 Content Expansion

- **Level 3 mission completion**: Currently only 2 tasks; can be expanded to 8-10
- **rooms.csv expansion**: Currently only 3 building entries; can be supplemented for all 50+ buildings
- **NPC interaction**: Dialogue with NPCs to obtain campus tips
- **Achievement system**: Full building exploration, zero-collision completion, etc.

### 9.3 Feature Enhancements

- **Save system**: Save game progress (current level, completed missions, score)
- **Mini-map**: Display a global thumbnail with player position in a screen corner
- **Building detail page**: Click buildings to view more information (opening hours, floor layout, etc.)
- **Multiplayer mode**: Support multiple players exploring simultaneously
- **Mobile adaptation**: Use a cross-platform graphics library (e.g., SDL2) for mobile versions

---

## 10. Technical Constraints

| Constraint | Description |
|------------|-------------|
| Platform limitation | Windows only (depends on EasyX and MCI) |
| Encoding format | Source files use GBK encoding (Chinese comments), CSV uses UTF-16 LE |
| Map precision | Maze image at 4 pixels/cell, pathfinding precision limited by this |
| Memory management | A\* algorithm nodes allocated with `new`, requiring manual deallocation |
| Rendering performance | Per-pixel transparency rendering may be slow with large images |

---

## 11. Contact & Acknowledgments

- **Project Design Director**: Andy Wen
- **Technical Contact**: ke.huang23@xjtlu.edu.cn
- **Institution**: Xi'an Jiaotong-Liverpool University (XJTLU)
