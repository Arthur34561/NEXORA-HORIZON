# NEXORA: HORIZON — Terrain Prototype (Marco 1.3)

## What it does
`AHorizonTerrainGenerator` creates a deterministic, bounded, stepped heightfield from instanced cube cells. Broad Perlin-noise variation creates hills and ridges; a configurable center blend can preserve a flatter area for a city or starting zone.

## Setup
1. Place `AHorizonTerrainGenerator` in the level.
2. Optionally assign a terrain cell mesh and material. If no mesh is assigned, it attempts to use the engine cube at `/Engine/BasicShapes/Cube.Cube`.
3. Set `CellsPerSide` (8–96), `CellSize`, `HeightAmplitude`, `NoiseScale`, `FlatCenterRadius`, and `FlatCenterBlend`.
4. Use **Generate Terrain** in the Details panel.

## Terrain query
`GetTerrainHeightAt(WorldX, WorldY)` returns the generated height at a world-space XY coordinate. It is useful for placing props or querying elevation from Blueprints.

## Performance
The generator creates at most 9,216 HISM instances (96×96). For mobile, start with 24–40 cells per side, a cell size of 500–800, and disable collision if the terrain is only a distant visual. Collision uses QueryOnly when enabled.

## Known limitations
This is a stepped/block-cell prototype, not a smooth Unreal Landscape. It does not carve river channels, create landscape paint layers, stream terrain chunks, or automatically assign biome materials. The current generator is bounded to one region. Use a smaller grid on Android and profile on target hardware.

## Biome integration
Biome regions from `AHorizonBiomeManager` remain available to query separately. This terrain actor does not yet blend biome tint or vegetation automatically.
