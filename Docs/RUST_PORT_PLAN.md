# NEXORA: HORIZON — Rust Edition plan

## Guiding decision

Create a parallel Rust implementation. Do not delete or overwrite the existing Unreal Engine project. Preserve the game concept and redesign implementation around Bevy and mobile constraints.

## Phase 0 — Foundation (current)

- Establish a separate branch and Rust/Bevy project scaffold.
- Record build prerequisites and current limitations.
- Keep the first milestone deliberately small.

## Phase 1 — First playable greybox

- Create a compact test terrain and a controllable third-person character.
- Add camera follow, basic movement, collision, and a simple mobile input layer.
- Add a frame-time and memory diagnostic overlay.
- Acceptance: desktop prototype starts, player moves, camera follows, and no major frame-time spikes occur in the test scene.

## Phase 2 — World systems

- Chunked world streaming and deterministic terrain generation.
- Biome placement, simple water, day/night cycle, and weather state.
- Establish hard entity, draw-call, and memory budgets for Android.

## Phase 3 — NPC simulation

- Data-driven named residents, schedules, jobs, homes, needs, and family relationships.
- Simulate distant residents at a lower update frequency; only nearby residents receive full movement/animation.
- Persist world and resident state safely.

## Phase 4 — Interaction and vehicles

- Context interactions, simple vehicles, traffic prototypes, and mission hooks.
- Add systems incrementally behind performance tests.

## Phase 5 — Android vertical slice

- Build and test a small Android package using a compatible Android SDK/NDK and Rust target.
- Profile on the target phone before expanding content.
- Do not promise a full open world until the vertical slice meets memory and frame-time budgets.

## Constraints and risks

- Rust does not make a game automatically lightweight; rendering, assets, AI, physics, and world size still consume resources.
- Bevy is a framework, not a turnkey Unreal-style editor. Most game tools and workflows must be assembled.
- Android compilation requires an appropriate toolchain; the Android phone alone is not guaranteed to compile this project.
- No compile or device test has been performed for this initial scaffold.
