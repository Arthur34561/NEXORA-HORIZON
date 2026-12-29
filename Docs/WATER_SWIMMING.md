# NEXORA: HORIZON — Swimming Controls (Marco 1.6)

## Included
- Configurable character swim speed, applied to CharacterMovement's MaxSwimSpeed.
- Blueprint-callable `ApplySwimInput(Forward, Right, Vertical)`.
- Forward/right input follows controller yaw; vertical input moves along world up/down.
- Input values are clamped to -1..1 and ignored while the character is not detected in water.
- Existing water state event remains available for camera/UI/audio Blueprint logic.

## Blueprint setup
1. Add `HorizonWaterInteractionComponent` to the player Character Blueprint.
2. Create or reuse Enhanced Input actions for forward, right, ascend, and descend.
3. While in the swimming state, combine the axis values and call `ApplySwimInput` on the component each input update (or from the character's movement input events).
4. Tune `SwimSpeed` in the component details or call `SetSwimSpeed`.
5. Bind `OnWaterStateChanged` to enable/disable swim UI and underwater camera effects.

## Controls
- Forward/back: Forward axis.
- Left/right: Right axis.
- Rise/sink: Vertical axis (positive rises, negative dives).

## Limitations
This milestone supplies movement-input routing, not a complete swim controller. It does not include swim animations, oxygen, drowning, buoyancy, water drag tuning, camera post-process, or mobile touch controls. The CharacterMovement Swimming mode and input mapping must be configured and tested in the player Blueprint. The detector currently uses the character actor location and searches placed water actors at a configurable interval.

## Validation
Files are source changes only. Compilation and play testing in Unreal Engine 5.4 remain pending.
