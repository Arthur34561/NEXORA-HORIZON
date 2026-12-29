# NEXORA: HORIZON — Water Body Prototype (Marco 1.4)

## Scope
`AHorizonWaterBody` provides a simple, designer-placed rectangular water surface suitable for lake patches, river segments, and ocean test areas. It uses the engine Plane mesh and does not require a plugin.

## Setup
1. Place `AHorizonWaterBody` in the level.
2. Set `BodyType` to Lake, River Segment, or Ocean Patch (the type is descriptive).
3. Configure `SurfaceSize` and move/rotate the actor to position the water.
4. Assign a translucent water material to `WaterMaterial`.
5. Run **Refresh Water Surface** in the Details panel.

## Blueprint helpers
- `ContainsWorldPoint` checks whether a world position falls inside the rectangular footprint.
- `GetWaterSurfaceHeight` returns the actor's water level.

## Current limitations
This is a water-surface prototype, not a full fluid simulation. It does not generate curved river paths, waves, buoyancy, swimming, underwater post-process, shorelines, foam, or terrain carving. River segments can be placed and rotated manually. The `Depth` property is metadata for future gameplay integration; it does not currently create underwater volume.

## Mobile guidance
Use a simple unlit/translucent material, avoid expensive refraction, and keep overlapping water surfaces limited on Android. Collision is disabled by default.
