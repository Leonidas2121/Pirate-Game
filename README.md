# 🏴‍☠️ Treasure Hunt — Pirate Game

> A 2D pirate platformer game built with C++ and the SGG (Simple Game Graphics) framework.

---

## 🎮 About the Game

Navigate a pirate through treacherous levels filled with enemies, spikes, and hidden treasures.  
Collect keys, find the treasure map and reach the chest to win!

### Features
- 🗡️ Enemies with patrol AI (Golem enemies)
- 💀 Spike traps and moving bricks
- 🗝️ Key & lock mechanics
- 🗺️ Treasure map collectible
- ❤️ Health system (3 hearts)
- 🌀 Teleport gates
- 🏹 Arrow traps
- 🎵 Full sound & music

---

## 🖥️ Requirements

| Tool | Version |
|------|---------|
| Visual Studio | 2019 or 2022 (with **Desktop development with C++**) |
| Git | Any recent version |
| Git LFS | Required for assets |
| Windows | 10 or 11 (x64) |

---

## 🚀 How to Run

### Step 1 — Install Git LFS (once per machine)

Open **PowerShell** or **Command Prompt**:

```bash
git lfs install
```

---

### Step 2 — Clone the repository

> ⚠️ **Do NOT download the ZIP** from GitHub — it does not include the game assets!

```bash
git clone https://github.com/Leonidas2121/Pirate-Game.git
cd Pirate-Game
git lfs pull
```

---

### Step 3 — Open in Visual Studio

Double-click **`Stage4.sln`** to open the solution.

---

### Step 4 — Set Working Directory (one-time setup)

This step is required so the game finds its assets when launched from Visual Studio:

1. In the **Solution Explorer**, right-click `Stage4` → **Properties**
2. Go to **Configuration Properties → Debugging**
3. Set **Working Directory** to:
   ```
   $(SolutionDir)bin
   ```
4. Change the dropdown to **All Configurations**
5. Click **OK**

---

### Step 5 — Build & Run

```
Ctrl + Shift + B   →  Build the project
Ctrl + F5          →  Run without debugging
```

---

### ▶️ Alternative — Run directly (no build needed)

Navigate to the `bin\` folder and double-click:

- **`Stage4d.exe`** — Debug build
- **`Stage4.exe`** — Release build (faster)

> If Windows SmartScreen appears, click **"More info"** → **"Run anyway"**.

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `←` `→` | Move left / right |
| `Space` | Jump |
| `Enter` | Start game (from main menu) |

---

## 📁 Project Structure

```
Pirate-Game/
├── Stage4/          # C++ source code (.cpp / .h)
├── bin/
│   ├── assets/      # Images, sounds, fonts (stored via Git LFS)
│   ├── *.dll        # Runtime libraries (SDL2, GLEW, FreeType...)
│   ├── Stage4d.exe  # Debug build
│   └── Stage4.exe   # Release build
├── include/         # SGG framework headers
├── lib/             # SGG static libraries
└── Stage4.sln       # Visual Studio solution file
```

---

## 🛠️ Built With

- **C++** — Core game logic
- **[SGG Framework](https://github.com/cgaueb/sgg)** — Graphics & input (OpenGL-based)
- **SDL2 & SDL2_mixer** — Audio
- **GLEW** — OpenGL extension loading
- **FreeType** — Font rendering

---

## 👨‍💻 Author

**Leonidas** — [@Leonidas2121](https://github.com/Leonidas2121)