# NEXORA: HORIZON — Rust Edition

This is a separate experimental implementation using Rust and Bevy. The original Unreal Engine project remains preserved on its existing branches.

## Current status

- Project scaffold created.
- Bevy application entry point added.
- First 3D greybox scene added: ground, crossing roads, placeholder buildings, trees, sunlight, camera, and a temporary player marker.\n- NPC simulation, vehicles, Android package, and compiled binary do not exist yet.
- This source has not been compiled or run in Bevy, Android, or on the user's phone.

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
