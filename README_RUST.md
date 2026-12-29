# NEXORA: HORIZON — Rust Edition

Separate experimental implementation using Rust and Bevy. The original Unreal Engine project remains preserved on its existing branches.

## Prototype code currently present

- Bevy app scaffold and 3D greybox scene: ground, crossing roads, four placeholder buildings, trees, lighting, camera, and temporary player capsule.
- Keyboard movement (WASD and arrow keys).
- On-screen touch D-pad and jump button.
- Third-person follow camera with touch-drag orbit: drag on the right half of the screen to look around.
- Basic jump and gravity.
- Approximate horizontal collision checks against the four prototype buildings.

## Not implemented or verified

- No compile or runtime test has been performed.
- Touch camera-look and touch controls are source-code implementations only; they have not been tested on a phone.
- No production physics/collision engine, player animation, NPC simulation, vehicles, save system, or Android APK yet.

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
