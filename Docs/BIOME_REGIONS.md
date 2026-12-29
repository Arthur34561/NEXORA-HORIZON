# NEXORA: HORIZON — Biome Regions (Marco 1.2)

## Scope
`AHorizonBiomeManager` defines designer-authored circular biome regions in world space. It is intentionally lightweight and does not tick.

## Supported biome labels
- Temperate Forest
- Tropical
- Plains
- Mountain
- Desert

## Region setup
1. Add one `AHorizonBiomeManager` actor to the level.
2. Set the default biome and default vegetation density.
3. Add entries to `Regions` and configure biome, center, radius, vegetation density, wind multiplier, and ground tint.
4. Overlapping regions resolve to the containing region whose center is nearest to the queried position.

## Vegetation integration
`AHorizonVegetationSpawner` can reference the manager. Its placement probability is multiplied by the biome's vegetation-density value, allowing plains, forests, and sparse regions to use different densities.

## Blueprint queries
Use `GetBiomeAtLocation`, `GetVegetationDensityAtLocation`, `GetWindMultiplierAtLocation`, and `GetGroundTintAtLocation` to drive environment materials and other systems.

## Limits
This milestone provides biome region data and vegetation-density integration. It does not automatically paint landscape layers, select biome-specific tree meshes, create climate simulation, or blend landscape materials. Ground tint and wind multiplier are query values for downstream materials/controllers.

## Performance
No per-frame tick or per-instance actor spawning is used. Regions are checked only when a query is made.
