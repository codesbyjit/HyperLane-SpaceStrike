# HyperLane-SpaceStrike

HyperLane-SpaceStrike is a hyper-optimized, pure C++ space–alien–shooter game.
The player controls a futuristic aircraft, dodges alien formations, destroys
enemies, and collects weapon upgrades dropped at the exact location where
enemies die.

This project focuses on high-performance, deterministic gameplay using a custom
ECS and fixed-update loop.

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| **W** | Boost forward (ship moves up; after release it slowly falls back) |
| **S** | Brake / move backward |
| **A / D** | Horizontal movement |
| **SPACE** | Fire weapon |
| **ESC** | Pause menu |

---

## 🚀 Core Mechanics

### 🔸 Forward Drift System  
- Pressing **W** moves the aircraft forward.  
- When W is released, the ship **slow-falls back automatically**.  
- Pressing **S** cancels that fall or accelerates backward.

### 🔸 Enemy System  
- Enemies move in waves.
- Each enemy has a fixed HP value.
- On death, they drop a **weapon crate** exactly at their death position.

### 🔸 Weapon Drop & Claiming  
- Weapon floats downward.
- Player must collide with it to claim.  
- Once touched, **weapon replaces current gun immediately**.

### Weapons include:  
- Single Shot `|`  
- Double Shot `||`  
- Triple Spread `|||`  
- Pierce Beam `↑`

### 🔸 Scoreboard  
Displayed permanently:  
- Score  
- Enemy Kill Count  
- Current Weapon

---

## 📦 Folder Structure

```

HyperLane-SpaceStrike/
│
├── src/
│   ├── core/          # Engine loop, timing, events
│   ├── ecs/           # Entity, components, systems
│   ├── physics/       # Collision, movement, drift logic
│   ├── rendering/     # SFML/SDL/OpenGL backend
│   ├── gameplay/      # Enemy waves, weapons, player logic
│   └── main.cpp
│
├── include/
├── assets/
└── README.md

````

---

## 🧠 Engine Highlights

- Custom ECS with Struct-of-Arrays for cache efficiency  
- No heap allocation during gameplay  
- Fixed 120 FPS update loop  
- Fast collision via SIMD  
- Modular renderer (choose SFML, SDL2, or OpenGL)

---

## 🛠️ Build

```bash
mkdir build
cd build
cmake ..
make -j8
./SpaceStrike
````

Requires:

* C++20
* CMake 3.22+
* Any renderer (SFML recommended)

---

## 🧩 Roadmap

* [ ] Boss battles
* [ ] New weapons
* [ ] Heat-based overcharge system
* [ ] Pixel explosion FX
* [ ] Online scoreboard

---

## 📜 License

MIT License