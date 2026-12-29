# NEXORA: HORIZON — Water Interaction (Marco 1.5)

## Included
- Character detection inside configured water-body footprints and depth ranges.
- Surface tolerance for entering water near the water plane.
- Underwater state based on vertical distance below the surface.
- CharacterMovement switches to Unreal's Swimming mode on entry and returns to Walking on exit.
- Blueprint event `OnWaterStateChanged(InWater, Underwater)`.
- Blueprint queries: `IsInWater`, `IsUnderwater`, and `GetCurrentWaterDepth`.

## Setup
1. Add `HorizonWaterInteractionComponent` to the player's Character Blueprint.
2. Place one or more `HorizonWaterBody` actors in the level.
3. Configure each body's SurfaceSize, Depth, and actor transform.
4. Ensure the character can reach the water surface; the component detects the character actor location.
5. Bind `OnWaterStateChanged` to update UI, audio, camera effects, or gameplay logic.

## Prototype limitations
This milestone supplies detection and movement-mode switching only. It does not implement swim animations, dedicated swim input, oxygen, drowning, underwater post-process, buoyancy, water physics, or splash effects. The component searches placed water actors at a configurable interval; keep the number of water bodies modest in large levels. Test and tune CharacterMovement's Swimming settings in the Character Blueprint.

## Performance
Default detection interval is 0.25 seconds. Increase it for larger levels or many water bodies. This code has not yet been compiled or play-tested in Unreal Engine.
