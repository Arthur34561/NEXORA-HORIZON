# NEXORA: HORIZON — Underwater Atmosphere (Marco 1.8)

## Included
- Character-local underwater post-process with blue/cyan tint, saturation and vignette.
- Configurable tint strength and post-process blend.
- Bounded bubble particle prototype using a small pool of instanced sphere meshes.
- Bubbles spawn only while underwater, rise with slight lateral drift, shrink and expire.
- Configurable spawn interval and maximum particle count (1–40).

## Setup
1. Keep `HorizonWaterInteractionComponent` on the player Character.
2. Ensure the engine BasicShapes content is available (the default sphere mesh is loaded by path).
3. Tune `UnderwaterEffectBlend` and `UnderwaterTintStrength`.
4. Tune `BubbleSpawnInterval` and `MaxBubbleParticles` for the target platform.
5. Assign a translucent/emissive bubble material to the component's bubble instance mesh in a future art pass if desired; current prototype uses the engine sphere default material.

## Mobile profile
Start with 6–12 bubbles and a low blend weight on Android. The component caps its bubble instance count and disables collision and shadows for those instances.

## Limitations
No true volumetric underwater fog, caustics, water surface refraction, audio muffling, bubble trails from swimming strokes, or underwater particles in the world are included. Bubbles are local to the character and use basic sphere instances. The system is a visual prototype, not a complete rendering solution.

## Validation
Source changes committed to GitHub. Unreal Engine 5.4 compilation and runtime profiling remain pending.
