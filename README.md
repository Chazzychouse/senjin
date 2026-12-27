# Senjin

A handmade 2D, HD-2D, and Isometric 2.5D game engine written from scratch in the [Blood](https://github.com/anomalyco/blood) programming language, alongside two playable demos:
- **Senjin: Crypt of the Ember King (`arpg.main`)** — Isometric Action RPG with full mouse + WASD controls, dynamic dungeon torchlight, loot, skills, and a boss encounter.
- **Senjin: Ashes of the Shrine (`demo.main`)** — Octopath Traveler-style HD-2D diorama with Bullet Heaven / Survivors gameplay.

## Architecture

Senjin enforces a strict **pure core / thin platform** boundary via Blood's workspace and capability system:

```text
senjin/
├── workspace.blood            # Workspace manifest linking engine, platform, demo, and arpg
├── engine/                    # `senjin` — 100% pure, zero-FFI core engine (`caps: []`)
│   ├── package.blood
│   └── src/
│       ├── math.blood         # Vec2, Vec3, IVec2, Rect, circle overlap, angle helpers
│       ├── rand.blood         # Deterministic xorshift64* PRNG
│       ├── color.blood        # RGBA8 <-> ARGB8888 packing, shading, lerp, alpha blend
│       ├── framebuffer.blood  # Software ARGB8888 pixels + depth + zero-alloc scratch + P6 PPM export
│       ├── font.blood         # Handmade 5x7 bitmap font (zero external font assets)
│       ├── render2d.blood     # Camera2D, sprites, HD-2D tinted/lit/flashed blitting, primitives
│       ├── render25d.blood    # DDA raycaster + billboards + basic isometric helpers
│       ├── iso.blood          # Full 2:1 isometric camera (world<->screen mouse picking, WASD mapping),
│       │                      # multi-elevation IsoMap, bilinear-lit floor diamonds, extruded 3D walls
│       │                      # with foreground hero cutaway, unified painter's sort, slash arcs & rings
│       ├── lighting.blood     # Dynamic 3D point lights, ambient fill, distance fog
│       ├── particles.blood    # 3D particle simulation (bursts, rings, embers) + floating combat text
│       ├── postfx.blood       # Tilt-shift Depth of Field, additive bloom halos, cinema vignette
│       ├── hd2d.blood         # Octopath-style tilted 3D diorama camera, lit perspective terrain & billboards
│       ├── input.blood        # Platform-independent keyboard + mouse (buttons, pos, delta, wheel, hit-test)
│       ├── time.blood         # Fixed-timestep simulation accumulator
│       └── engine_tests.blood # Headless unit tests for all engine subsystems
├── platform/                  # `senjin.platform` — isolated FFI boundary
│   ├── package.blood
│   ├── c/sdl3_shim.c          # Minimal C11 SDL3 window, streaming texture, keyboard/mouse/wheel/cursor shim
│   └── src/
│       ├── platform.blood     # `Display` service with `Display.Sdl3` and `Display.Headless` layers
│       └── platform_tests.blood
├── arpg/                      # `senjin-arpg` — Isometric ARPG ("Crypt of the Ember King")
│   ├── package.blood
│   └── src/
│       ├── sprites.blood      # Handmade ARPG sprite atlas + context-sensitive pixel-art cursors
│       ├── dungeon.blood      # 32x32 multi-chamber isometric crypt (Atrium, Hall of Ash, Cistern, Throne)
│       ├── game.blood         # Dual WASD + click-to-move, mouse-aimed skills, loot, boss AI, Diablo-style HUD
│       ├── main.blood         # Live SDL3 loop + `--headless` and `--dump-ppm` modes
│       └── arpg_tests.blood
└── demo/                      # `senjin-demo` — HD-2D Bullet Heaven Survivors game
    ├── package.blood
    └── src/
        ├── sprites.blood      # Handmade pixel-art atlas (hero, 4 enemies, trees, pillars, lanterns, spells, XP)
        ├── game.blood         # 28x28 shrine world, 4 auto-weapons, wave director, XP magnet, 3-card level-up
        ├── main.blood         # Live SDL3 loop + `--headless` and `--dump-ppm` modes
        └── demo_tests.blood
```

## Isometric ARPG Controls (`arpg.main`)

- **`W` / `A` / `S` / `D`** or **Arrow Keys**: Screen-aligned isometric movement
- **Left Click (`LMB`)**: Click ground to move (hold to steer), click enemies to approach & **Iron Cleave** (3-hit combo), click chests/loot to collect, or click HUD skill & stat buttons (`Shift + LMB` forces stand-still cleave)
- **Right Click (`RMB`)**: Fire piercing **Ember Lance** aimed at the mouse cursor
- **`Q`**: **Whirlwind Nova** (360° flame shockwave)
- **`E`**: **Frost Call** (cursor-targeted isometric AoE blast + chill)
- **`Space`** or **Middle Click**: **Shadow Dash** (invulnerability dash toward WASD/cursor)
- **`F`** or **`4`**: Drink **Crimson Flask** (heals HP)
- **`1` / `2` / `3`** (or click buttons): Spend level-up stat points (`+STR`, `+VIT`, `+INT`)
- **Mouse Wheel** (or **`Tab`**): Smooth isometric camera zoom
- **`R`**: Reset dungeon run
- **`Esc`**: Quit

## HD-2D Survivors Controls (`demo.main`)

- **`W` / `A` / `S` / `D`** or **Arrow Keys**: Move around the twilight shrine diorama (`Shift` to sprint)
- **`1` / `2` / `3`** or **`Left` / `Right` + `Space` / `Enter`**: Choose a Level-Up Blessing card
- **`Tab`**: Toggle **HD-2D Octopath Diorama** / **2D Top-Down Tactical Map**
- **`F`**: Toggle **Tilt-Shift DoF & Vignette**
- **`R`** / **`Esc`**: Reset / Quit

## Building & Running

Requires Blood (`0.0.25+`), Clang 16+, and SDL3 (`libSDL3`) for the native desktop window.

```sh
# Run all engine, platform, demo, and ARPG unit tests (headless)
blood test

# Type-check and lint the entire workspace
blood check && blood lint

# Run the Isometric ARPG demo
blood run arpg.main

# Run the HD-2D Survivors demo
blood run demo.main

# Build optimized native binaries
blood build arpg.main -o ./build/senjin-arpg
blood build demo.main -o ./build/senjin-demo

# Headless verification & PPM frame dumps (no display required)
./build/senjin-arpg --headless
./build/senjin-arpg --dump-ppm ./build/arpg_frame
```
