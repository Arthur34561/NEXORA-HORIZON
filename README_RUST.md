# NEXORA: HORIZON — Rust Edition

Separate experimental implementation using Rust and Bevy. The original Unreal Engine project remains preserved on its existing branches.

## Prototype code currently present

- 3D greybox scene with ground, roads, placeholder buildings, trees, lighting, camera, and player capsule.
- Keyboard movement, on-screen touch D-pad, jump, gravity, and approximate building collision.
- Third-person camera follow with touch-drag look on the right side of the screen.
- Three prototype NPCs with simple repeating home/work movement routines.
- One basic drivable greybox vehicle. Approach it and press F to enter or exit; use WASD or arrow keys to drive.
- One interactive prototype door. Approach it and press E to open or close it.

## Important limitations

- The source has not been compiled or run. The new NPC, vehicle, and door systems are implementation prototypes, not verified gameplay.
- NPCs currently have simple movement schedules only; no dialogue, family relationships, jobs, school simulation, or persistent individual data yet.
- Vehicle physics, steering assist, traffic, road navigation, and touch driving controls are not implemented.
- Door interaction currently uses the E key; full building interiors and room transitions are not implemented.
- No Android APK or installable build exists yet.

## Development target

Build a small, measurable 3D vertical slice first, then expand toward the larger open-world design. Android performance is a primary constraint; desktop is a development/test target.

## Requirements

- Rust toolchain compatible with Bevy 0.15.
- A supported desktop development environment for the first compile.
- Android SDK/NDK and a compatible Rust Android target for Android packaging later.

## Run locally

```sh
cargo run
```

The first build downloads Bevy dependencies and can take time. This command has not been run in this repository environment.
