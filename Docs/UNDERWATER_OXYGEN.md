# NEXORA: HORIZON — Underwater Effects and Oxygen (Marco 1.7)

## Included
- Runtime post-process component attached to the player character.
- Blue/cyan color saturation and vignette while the detector reports underwater.
- Configurable post-process blend weight.
- Oxygen resource drains only while underwater and recovers outside underwater state.
- Configurable maximum oxygen duration and recovery multiplier.
- Blueprint events `OnOxygenChanged(Percent)` and `OnOxygenDepleted()`.
- Blueprint query `GetOxygenPercent()` and action `RefillOxygen()`.

## Blueprint setup
1. Keep `HorizonWaterInteractionComponent` on the player Character.
2. Bind `OnOxygenChanged` to an oxygen bar (0–100%).
3. Bind `OnOxygenDepleted` to a warning or game-state event. This prototype deliberately does not apply damage or force a death state.
4. Tune `MaxOxygenSeconds`, `OxygenRecoveryMultiplier`, and `UnderwaterEffectBlend`.
5. Adjust the post-process settings in code or extend them in a dedicated camera Blueprint for project-specific art direction.

## Notes and limitations
- The post-process is a local character-attached effect, not a world-wide underwater renderer.
- No underwater fog volume, caustics, bubbles, audio filtering, oxygen HUD, drowning damage, or swimming animation is included.
- Oxygen begins at 100% and is a gameplay prototype; designers can refill it through Blueprint.
- The water detector still uses the character actor location and rectangular water-body bounds. Verify the character's origin/pivot relative to the surface.
- Mobile performance should be profiled; keep the post-process blend simple.

## Validation
Source files were committed to the repository. Compilation and in-engine validation in Unreal Engine 5.4 have not yet been performed.
