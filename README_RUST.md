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

## Android application and APK pipeline

- The game runtime is shared through `src/lib.rs`; `src/main.rs` remains the desktop launcher.
- The Android library exports Bevy 0.14.2's `#[bevy_main]` entrypoint and is configured as `staticlib` + `cdylib`.
- Cargo Android metadata defines the package ID `com.nexora.horizon`, landscape orientation, fullscreen theme, and ARM64 target.
- `.github/workflows/android-apk.yml` installs `cargo-apk`, locates the runner's Android SDK/NDK, builds a release APK, checks that the APK exists, and uploads it as a workflow artifact.
- The APK workflow uses Bevy 0.14.2's legacy NativeActivity-compatible packaging path. This is a prototype packaging route, not a Play Store release pipeline.

The workflow must complete successfully and publish its artifact before an installable APK can be claimed. A successful source cross-check alone does not prove the APK runs on a phone. The Galaxy A16 still needs a manual install and runtime test.
## Android APK packaging retry
The Android APK workflow now handles the SDK license-pipe exit status explicitly. A fresh push triggers the packaging workflow; success is only confirmed when a non-empty APK artifact is uploaded.
