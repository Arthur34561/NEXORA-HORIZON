# NEXORA: HORIZON — Rust Edition

Separate experimental implementation using Rust and Bevy 0.15. The original Unreal Engine project remains preserved on its existing branches.

## Gameplay prototype

- 3D greybox scene, roads, placeholder buildings, trees, lighting, camera, and player capsule.
- Keyboard movement, on-screen touch D-pad, jump, gravity, and approximate building collision.
- Third-person camera follow with touch-drag look.
- Three prototype NPCs with simple repeating home/work movement routines.
- One basic drivable greybox vehicle (F to enter/exit; WASD or arrows to drive).
- One interactive prototype door (E to open/close).

## Graphics systems — six required technologies

1. **Instancing / draw batching foundation:** repeated tree objects now share mesh and material handles so Bevy can batch compatible draws. This is not a custom GPU-instancing renderer.
2. **PBR material foundation:** scene materials now set metallic and perceptual roughness values. Real albedo/normal/roughness/metallic texture maps still need to be authored and added as assets.
3. **Planar reflections:** a polished metallic water-like surface is present as a visual placeholder. It does **not** yet render a true dynamic planar reflection; render-to-texture reflection remains pending.
4. **Emissive glow:** an emissive landmark is added.
5. **Volumetric lighting:** HDR camera, volumetric fog, and a volumetric directional light are configured with a reduced step count as a mobile-oriented starting point.
6. **Color correction:** ACES filmic tonemapping is enabled on the HDR camera.

Bloom is also enabled to make the emissive landmark visible as a glow effect.

## Verification status

- GitHub source and this document were written and fetched back successfully.
- The code has **not** been compiled or run. API compatibility, visual output, performance, and Android behavior remain unverified.
- No Android APK or installable build exists yet.
- Volumetric fog and bloom can be expensive on mobile GPUs; settings need profiling on the target device.
- NPC routines, vehicle controls, and doors are prototype logic, not full simulation systems.

## Next graphics work

- Add real PBR texture assets (albedo, normal, roughness, metallic).
- Implement a dynamic planar reflection render pass.
- Compile and verify Bevy 0.15 before calling any graphics feature complete.
- Profile quality/performance and provide lower-cost mobile presets.

## Run locally

```sh
cargo run
```

Requires a Rust toolchain and a supported development environment. The command has not been run in this repository environment.
