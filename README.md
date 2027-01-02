# Ghost Rush (`fighters`)

A 2D top-down wave survival game built in C with [raylib](https://www.raylib.com/).

## Controls

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move and aim |
| `Space` | Shoot |
| `Enter` | Start game |

## Project Structure

```text
fighters/
├── src/
│   ├── main.c        # Entry point (init -> game loop -> cleanup)
│   ├── config.h      # Constants (window, map, player, ghost, bullet settings)
│   ├── assets.h/.c   # Loads and unloads all textures
│   └── game.h/.c     # GameState, UpdateGame(), and DrawGame()
├── assets/
│   ├── sprites/      # player.png, ghost1.png - ghost8.png
│   └── maps/         # game.image.png (optional: startscreen.png)
├── fighters.slnx
├── fighters.vcxproj
└── README.md
```

## Building

Open `fighters.slnx` in Visual Studio and build (`Debug | x64` or `Release | x64`).
Make sure raylib is configured in your Visual Studio environment, and run from the project root so the game can find `assets/`.
