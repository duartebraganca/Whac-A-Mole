# Whac-A-Mole Game for MINIX OS

![Imagem WhatsApp 2025-11-13 às 16 58 10_1c5b19a2](https://github.com/user-attachments/assets/f7534398-777f-4149-99f0-215c522a4497)


## 1. About Our Application

### 1.1 What Was Our Goal?

The goal of this project was to develop a complete **interactive application** that demonstrates the integration of various **I/O devices** studied and partially implemented during the semester.

Specifically, we aimed to:

1. Implement **low-level drivers**, adapting lab implementations to the project’s context where needed.  
2. Create a cohesive **game architecture** with state management, user interface elements, and project-specific logic.  
3. Apply **programming concepts** learned throughout the semester, such as interrupt handling.

---

### 1.2 Application Overview

The final result is an **interactive Whack-a-Mole–style game** featuring responsive and dynamic gameplay.

In the game, the player uses the **mouse as a hammer** to click on moles as they randomly appear and disappear from predefined positions on the screen.  
The game includes **three difficulty levels**, each influencing mole appearance speed and frequency.

**Key features include:**

- **Sprite-based XPM graphics**
- **Animations** for mole appearance/disappearance  
- **Real-time mouse tracking** with animated feedback and collision detection  
- A **complete game state flow**:  
  - Main Menu → Gameplay → Game Over (Win or Loss)  
- **Win/Loss conditions**:  
  - Loss: no moles are whacked for a given time  
  - Win: multiple successful hits within the time limit

---

## 2. Project Structure

The project is divided into logical directories, each responsible for a different role in the game.

At its core, the game flow is as follows:
- **Hardware events** trigger **interrupts**
- Interrupts are **handled and processed** into meaningful input
- The game state is **updated** accordingly

├── src

│ ├── gameLogic # Game engine & mechanics: manages actions according to game state

│ ├── labDrivers # Device driver implementations from lab sessions

│ ├── lib

│ ├── Makefile

│ ├── proj.c # Core of the project: game loop & state switching logic

│ ├── projDrivers # Modified drivers adapted to project context

│ ├── proj.h

│ ├── settings.c # Manages difficulty, mouse sensitivity, etc.

│ ├── settings.h

│ ├── sprites # XPM graphical resources

│ ├── uiElements # Logic for main UI components (cursor, moles)

│ ├── utils # Hardware management utilities (interrupts, etc.)

└──

## 3. Devices Used & Their Purpose

### 3.1 Mouse
- Serves as the **primary input device**  
- Tracks cursor position and detects **left-clicks** for interaction  
- Clicks are checked against interactive regions (e.g., buttons, mole areas)  
- If detected inside one, the corresponding **action** (e.g., hit mole, select menu) is triggered  

### 3.2 Keyboard
- Allows the player to **exit the game** by pressing `Esc`

### 3.3 Timer
- Controls **timing-based mechanics** and **animations**  
- Manages:
  - Mole appearance/disappearance  
  - Game duration  
  - Difficulty adjustment  
  - Animation synchronization and regular screen refreshes  

### 3.4 Graphics Card
- Uses **XPM sprites** for moles, the cursor, and UI elements  
- Encountered **flickering issues** due to how the cursor background was handled  
- The flicker stemmed from improper background restoration when redrawing  
- A full fix would involve **continuous redrawing of all XPMs** after each update  
- As a temporary workaround, we **disabled background restoration**, reducing flicker but causing mouse trails in menus — so we ultimately kept minor flickering  

---

## 4. Differentiating Features

### 4.1 Time-Based Challenge with Adaptive Difficulty
Players can select from **three difficulty levels** — *Easy*, *Medium*, and *Hard* — which dynamically adjust gameplay parameters.  
The game runs on a **60-second timer**, and difficulty impacts mole speed and frequency.  
Additional settings like **mouse sensitivity** can be customized via the settings menu.

### 4.2 Strategic Mole Layout with Randomized Behavior
Moles are placed in **fixed positions**, but their **appearance timing and duration** are randomized, ensuring each session feels unique and challenging.

Group members:

1. &lt;Vasco&gt; &lt;Alves&gt; (&lt;up202304912@up.pt&gt;)
2. &lt;Duarte&gt; &lt;Pombo&gt; (&lt;up202304549@up.pt&gt;)
3. &lt;Duarte&gt; &lt;Bragança&gt; (&lt;up202306024@up.pt&gt;)
4. &lt;Leonor&gt; &lt;Matias&gt; (&lt;up202303772@up.pt&gt;)


