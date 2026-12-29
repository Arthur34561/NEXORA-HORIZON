# NEXORA: HORIZON — Swimming Controls & Animation Hooks (Marco 2.0)

## Character integration
The default Horizon Character now owns a Horizon Water Interaction component. Its existing MoveForward and MoveRight axes route to swimming input while in a water body; outside water they retain ordinary movement behavior.

Bind the optional `SwimVertical` axis in Project Settings > Input to a suitable keyboard/gamepad axis (for example, a pair of keys or controller trigger mapping). Positive values move upward and negative values move downward.

## Camera-relative movement
Forward swimming follows the full controller view direction, so looking up or down changes the swim direction in both first-person and third-person perspectives. Lateral movement remains aligned to the view yaw. Input is clamped to the -1..1 range.

## Animation Blueprint integration
The water component exposes the Blueprint-assignable `OnSwimAnimationUpdate` event with:
- `HorizontalSpeed`: planar character speed in cm/s.
- `VerticalSpeed`: vertical velocity in cm/s.
- `bIsUnderwater`: whether the character is below the underwater threshold.

The event is rate-limited by `AnimationUpdateInterval` (default 0.1 seconds). Use these values in an Animation Blueprint to drive blend spaces, swim cycles, and underwater idle states. No animation assets or Animation Blueprint are included.

## Existing behavior
Water detection, swimming movement mode, oxygen, underwater post-process, bubbles, and optional water audio remain part of the component.

## Validation and limitations
Changes were committed and fetched from GitHub. Unreal Engine 5.4 compilation and gameplay validation are still pending. The project still requires input mappings and animation assets to produce finished player-facing controls and animation.
