# Bird Dash

A Flappy Bird clone built with **C++** and **SFML**.

## How to Play

- Press **Enter** to start
- Press **Space** to flap / fly upward
- Press **P** to pause
- Press **1** (Easy), **2** (Medium), **3** (Hard) to select difficulty
- Click **"Restart Game"** on game over

## Difficulty

| Mode   | Pipe Gap |
|--------|----------|
| Easy   | 220px    |
| Medium | 170px    |
| Hard   | 130px    |

## Build

Requires SFML. Compile with:

```
g++ main.cpp game.cpp bird.cpp pipe.cpp -o game -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

## Credits

- **Reg No:** 2341002126
