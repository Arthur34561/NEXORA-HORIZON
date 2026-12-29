# NEXORA: HORIZON — Advanced Diving & Surface Transitions (Marco 2.1)

## Depth telemetry
The water interaction component exposes:
- `GetCurrentWaterDepth()` / `GetDistanceToWaterSurface()`: current vertical distance below the water surface, in Unreal centimeters.
- `IsNearWaterSurface()`: true when depth is within `SurfaceTransitionDepth`.
- `OnWaterSurfaceChanged(bool bNearSurface, float CurrentDepth)`: fires when crossing the configured surface band.

## Optional depth hold
Blueprint can call `SetTargetWaterDepth(float TargetDepth)` to enable a lightweight depth-hold controller. It applies bounded vertical movement input proportional to depth error and stops correcting inside `DepthHoldTolerance`. Call `ClearTargetWaterDepth()` to return full vertical control to the player.

Target depth is clamped to the current water body's configured depth. Strength, tolerance and surface band are adjustable in the component.

## Smooth underwater visual transition
Underwater post-process blend now interpolates toward its target instead of switching instantly. `PostProcessTransitionSpeed` controls the transition rate. Existing water entry/exit state events and audio cues remain.

## Blueprint use
- Use `OnWaterSurfaceChanged` to trigger surface swim/underwater animation state changes.
- Use `GetDistanceToWaterSurface` to drive a depth display or HUD.
- Enable depth hold from Blueprint when desired; disable it when manual vertical movement is preferred.

## Limitations
This is a prototype controller using movement input, not a physical buoyancy or fluid simulation. Surface detection remains based on the current rectangular water-body bounds and actor position. No new swim animations, HUD widgets, or audio assets are included.

## Validation
Source and documentation were committed to GitHub and read back. Unreal Engine 5.4 compilation and in-game tuning remain pending.
