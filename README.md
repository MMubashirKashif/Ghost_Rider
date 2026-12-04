<div align="center">

# 🏍️ GHOST RIDER
### A C++ Motorcycle Racing & Survival Game

**Dodge traffic. Collect fuel. Boost with nitro. Beat your best distance.**

<p>
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white" alt="Windows" />
  <img src="https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white" alt="Visual Studio" />
  <img src="https://img.shields.io/badge/Project-Semester%20Final-2E8B57?style=for-the-badge" alt="Semester final project" />
</p>

*Created as a first-semester university group project at FAST Lahore.*

</div>

---

## 🎮 About the Game

**Ghost Rider** is a Windows-based, C++ arcade motorcycle game. Take control of a bike on a three-lane road, dodge incoming traffic, manage your fuel, and collect nitro to gain a temporary speed boost. Your goal is simple: **survive for as long as possible and set a new distance record.**

The game features multiple difficulty settings, bike customization, unlockable engine tunes, a distance leaderboard, sound effects, and a hidden evaluator/cheat menu. It uses the **Windows API** and **Windows GDI** for window handling, keyboard input, timing, drawing, and sound effects.

## ✨ Features at a Glance

| 🕹️ Gameplay | 🏁 Progression | ⚙️ Extras |
|:--|:--|:--|
| Three-lane motorcycle racing | Easy, Medium, and Hard modes | Six bike colors |
| Traffic obstacles | Distance-based engine-tune unlocks | km/h or mph display |
| Fuel pickups and fuel management | Top-five scores per difficulty | Sound effects |
| Nitro pickups and temporary boost | Personal distance records | Hidden evaluator/cheat menu |
| Collision and game-over handling | Four engine tunes | Pause and settings menus |

## ⌨️ Controls

| Action | Key(s) |
|:--|:--:|
| Move left | `A` or `←` |
| Move right | `D` or `→` |
| Accelerate | `W` or `↑` |
| Brake / slow down | `S` or `↓` |
| Activate nitro | `N` |
| Pause the game | `Esc` |

The motorcycle moves one lane at a time and is restricted to the road's three lanes.

## ⛽ Pickups & Nitro

| Pickup | Appearance | Effect |
|:--|:--|:--|
| **Fuel** | 🟩 Green square | Restores 15 fuel points, up to a maximum of 100. |
| **Nitro** | 🟡 Yellow circle | Adds 10 nitro points, up to a maximum of 100. |

**Nitro rules:** The nitro meter must contain at least 20 points. Activating nitro consumes 20 points and increases the current speed by up to 40 for five seconds.

## 🚦 Difficulty Modes

Choose a difficulty from the **Settings** menu. The traffic spawn interval changes with the selected mode.

| Key | Mode | Traffic spawn interval |
|:--:|:--|--:|
| `1` | 🟢 Easy | 50 game-update ticks |
| `2` | 🟠 Medium | 40 game-update ticks |
| `3` | 🔴 Hard | 30 game-update ticks |

A lower spawn interval means traffic can appear more frequently. The selected difficulty is also used to categorize leaderboard records.

## 🛠️ Bike Customization & Engine Tunes

Visit **Bike Customization** from the lobby to choose an engine tune and bike color.

### Engine-tune unlocks

| Tune | Maximum speed setting | Required best distance |
|:--:|--:|--:|
| **Tune 1** | 120 | Available by default |
| **Tune 2** | 140 | 3,000 m |
| **Tune 3** | 160 | 6,000 m |
| **Tune 4** | 180 | 10,000 m |

The game checks the highest distance stored in the leaderboard when determining which tunes are unlocked. The hidden cheat menu also has an option to unlock all engine tunes for the current program session.

**Available bike colors:** ⚪ White · 🔵 Blue · 🟢 Green · 💗 Pink · 🔴 Red · 🟠 Orange

## 🧭 Menus

The lobby contains the following options:

1. **Play Game** — start a new ride.
2. **Bike Customization** — choose an engine tune and bike color.
3. **High Scores** — view saved distance records.
4. **Settings** — change difficulty, speed units, or clear the leaderboard.
5. **Credits** — view the credits screen.
6. **Exit** — close the game.

During a ride, press `Esc` to open the pause menu. Press `Enter` to resume, or `Esc` again to end the run. On the game-over screen, press `H` to view the leaderboard or `Enter` to return.

## 🔐 Hidden Evaluator / Cheat Menu

At the lobby screen, type **`EVAL`** (uppercase or lowercase) to open the hidden menu.

| Key | Action |
|:--:|:--|
| `1` | Unlock all engine tunes |
| `E` | Open the evaluator prompt |
| `Esc` | Return to the lobby |

The all-tunes option is an in-memory override. It does not create new distance records.

## 🏆 High-Score System

Ghost Rider stores leaderboard data locally in **`highscores.txt`**, in the program's working directory. The game keeps up to **five highest distances for each difficulty**.

Each saved line contains two integers:

```text
<difficulty-index> <distance>
```

| Difficulty index | Mode |
|:--:|:--|
| `0` | Easy |
| `1` | Medium |
| `2` | Hard |

Keep `highscores.txt` in the application's working directory so the game can load and update saved records. A copy of the file is included in this repository. The **Clear High Scores** option in Settings truncates the file and resets the engine-tune selection/unlock override.

## 🧠 How the Game Loop Works

At a high level, a game session follows this cycle:

```text
           ┌──────────────────────┐
           │      Start a run     │
           └──────────┬───────────┘
                      ▼
           ┌──────────────────────┐
           │ Initialize game data │
           └──────────┬───────────┘
                      ▼
           ┌──────────────────────┐
           │ Read keyboard input  │◄──────────────────┐
           └──────────┬───────────┘                   │
                      ▼                               │
           ┌──────────────────────┐                   │
           │ Update player state, │                   │
           │ speed, fuel, distance│                   │
           └──────────┬───────────┘                   │
                      ▼                               │
           ┌──────────────────────┐                   │
           │ Move traffic/pickups │                   │
           └──────────┬───────────┘                   │
                      ▼                               │
           ┌──────────────────────┐                   │
           │ Check collisions and │                   │
           │ game-over conditions │                   │
           └──────────┬───────────┘                   │
                      ▼                               │
           ┌──────────────────────┐                   │
           │ Draw game and HUD    │                   │
           └──────────┬───────────┘                   │
                      ▼                               │
                Game still active? ───── Yes ─────────┘
                      │
                      No
                      ▼
           ┌──────────────────────┐
           │ Show game-over menu  │
           │ and save the score   │
           └──────────────────────┘
```

The main gameplay cycle is coordinated by `playgame()` and `updategame()` in `gamefunctions.cpp`. Traffic and pickup behavior is handled by `traffic.cpp` and `items.cpp`, while `gamegraphics.cpp` draws the current game state.

## 🗂️ Project Structure

| File | Responsibility |
|:--|:--|
| `main.cpp` | Starts the application, creates the lobby loop, and routes lobby selections. |
| `gamefunctions.cpp / .h` | Initializes and updates gameplay, processes controls, handles fuel and collisions, tracks distance, and manages game sounds. |
| `traffic.cpp / .h` | Spawns traffic cars and moves active cars down the road. |
| `items.cpp / .h` | Spawns and moves fuel/nitro pickups, checks collection, and updates player resources. |
| `gamegraphics.cpp / .h` | Draws the road, motorcycle, traffic, pickups, HUD, menus, and other screens using Windows GDI. |
| `gamemenus.cpp / .h` | Handles settings, pause, and game-over menu input. |
| `gamecustomizations.cpp / .h` | Manages engine-tune selection/unlocks, bike colors, and the customization menu. |
| `cheats.cpp / .h` | Detects the lobby cheat keyword and handles the hidden cheat/evaluator menus. |
| `scores.cpp / .h` | Reads, ranks, displays, saves, and clears high-distance records. |
| `globalvariables.cpp / .h` | Defines and declares shared gameplay state such as speed, fuel, nitro, distance, traffic, and item arrays. |
| `constantvariables.cpp / .h` | Defines shared screen dimensions, lane positions, colors, and array capacities. |
| `myconsole.cpp / .h` | Provides console-window helpers, including cursor positioning, keyboard input, and window configuration. |
| `mygraphics.cpp / .h` | Provides low-level Windows drawing helpers used by the graphics layer. |
| `highscores.txt` | Stores leaderboard records. |
| `Ghost Rider.sln` | Visual Studio solution file. |
| `Ghost Rider.vcxproj` | Visual Studio C++ project and build configuration. |

## 💻 Build & Run (Windows)

### Requirements

- Windows 10 or later.
- **Visual Studio 2022** with the **Desktop development with C++** workload.
- MSVC **v143** toolset and a Windows 10 SDK (the supplied project targets Windows SDK `10.0`).

### Run it locally

1. Clone or download this repository.
2. Open **`Ghost Rider.sln`** in Visual Studio.
3. Allow Visual Studio to load the C++ project and install any missing components it reports.
4. Select a configuration such as **Debug** and a platform such as **x64** from the toolbar.
5. Select **Build → Build Solution** or press `Ctrl + Shift + B`.
6. Run with **Debug → Start Without Debugging** (`Ctrl + F5`) or press `F5` to run with the debugger.
7. Make sure `highscores.txt` is available in the program's working directory if you want saved scores to load and update.

> **Platform note:** The supplied solution is configured for Visual Studio/MSVC. The source uses Windows-specific headers and APIs, so it is not a portable Linux/macOS project as provided.

## 👥 Project Team

**Ghost Rider was developed by a group of three first-semester students at FAST Lahore as their semester final project.**

<div align="center">

| Team member |
|:--:|
| **Muhammad Mubashir** |
| **Anas Irfan** |
| **Hamza Imran** |

*First Semester · FAST Lahore · Semester Final Project*

</div>

## 📌 Project Notes

- The game is built around a Windows console window, while its game screens are drawn using the Windows GDI API.
- Leaderboard data is stored locally in a text file; scores are not uploaded to an online service.
- The supplied project uses the MSVC `v143` toolset. A C++ language-standard setting is not explicitly specified in the project file.
- No license file is included in the supplied project. Add a `LICENSE` file if you intend to publish the project with explicit reuse terms.

---

<div align="center">

### 🏁 Thanks for checking out Ghost Rider!

**Ride fast. Stay sharp. Beat your record.**

*Made with ❤️ by the Ghost Rider project team at FAST Lahore.*

</div>
