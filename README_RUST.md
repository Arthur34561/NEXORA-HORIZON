# NEXORA: HORIZON — Rust Edition

Separate experimental implementation using Rust and Bevy 0.14.2. The original Unreal Engine project remains preserved on its existing branches.

## Gameplay prototype

- 3D greybox scene, roads, placeholder buildings, trees, lighting, camera, and player capsule.
- Keyboard movement, on-screen touch D-pad, jump, gravity, and approximate building collision.
- Third-person camera follow with touch-drag look.
- Three prototype NPCs with simple repeating home/work movement routines.
- One basic drivable greybox vehicle (F to enter/exit; WASD or arrows to drive).
- One interactive prototype door (E to open/close).

## Graphics systems — six required technologies

1. **Instancing / draw batching foundation:** repeated tree objects share mesh and material handles so Bevy can batch compatible draws. This is not a custom GPU-instancing renderer.
2. **PBR textures:** buildings now receive procedural 64x64 brick albedo, normal, and packed metallic/roughness maps generated at startup. These are prototype textures, not final high-resolution art assets.
3. **Planar reflections:** a second camera renders a mirrored view into a 512x512 texture, which is applied to the water surface. It uses render layers to keep the reflection pass from sampling the water itself. The reflection pass still needs runtime validation and mobile performance profiling.
4. **Emissive glow:** an emissive landmark is added.
5. **Volumetric lighting:** HDR camera, volumetric fog, and a volumetric directional light are configured with a reduced step count as a mobile-oriented starting point.
6. **Color correction:** ACES filmic tonemapping is enabled on the HDR camera.

Bloom is also enabled to make the emissive landmark visible as a glow effect.

## Automated verification

A GitHub Actions workflow now runs `cargo check --all-targets` on pushes and pull requests to this branch. Its result must be checked before treating the code as compiling.

## Verification status

- Source, documentation, and CI workflow are committed to this branch.
- No local compilation or runtime test has been performed in this chat.
- No Android APK or installable build exists yet.
- Volumetric fog, bloom, and the extra reflection camera can be expensive on mobile GPUs; profile before choosing default mobile settings.
- NPC routines, vehicle controls, and doors remain prototype logic, not full simulation systems.

## Run locally

```sh
cargo check --all-targets
cargo run
```

Requires a Rust toolchain and a supported development environment. Android packaging is a separate later task.

## Android ARM64 validation

The CI workflow now includes a separate cross-target check for `aarch64-linux-android` and enables Bevy 0.14's `android-native-activity` feature only on Android. Desktop X11 support is scoped to Linux so it is not enabled for Android builds.

This stage verifies Rust/Bevy source compatibility for Android ARM64; it does **not** produce an APK, link a native Android library, or prove runtime compatibility on a physical phone. APK packaging still requires the Android application wrapper and native build pipeline, followed by installation and device testing.
