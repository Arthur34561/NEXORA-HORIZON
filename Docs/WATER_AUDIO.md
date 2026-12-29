# NEXORA: HORIZON — Water Audio & Immersion (Marco 1.9)

## Included
- Optional one-shot sound on entering and leaving a water body.
- Optional looping underwater ambience, attached to the player and faded in/out.
- Optional periodic low-oxygen breath warning while underwater.
- Configurable fade duration, warning threshold and warning interval.
- All sound assets are optional; no external audio assets or plugins are bundled.

## Editor setup
Select the player Character's `HorizonWaterInteractionComponent` and assign:
- `WaterEntrySound`: short splash / submersion cue.
- `WaterExitSound`: short surface / exit cue.
- `UnderwaterAmbientSound`: looping underwater ambience Sound Wave or Sound Cue.
- `BreathWarningSound`: short breathing warning cue.

Set `AudioFadeSeconds`, `BreathWarningThreshold` and `BreathWarningInterval` as needed. The ambient asset should be configured to loop in its Sound Cue or source asset. Use restrained volume to avoid masking gameplay audio.

## Behavior
Entry/exit cues play only when the water state changes. Ambient audio fades in when the character becomes underwater and fades out when they surface. Breath warning repeats only while underwater and oxygen is below the configured threshold.

## Limitations
This does not globally apply an audio low-pass filter or alter all world sounds. Bubble-specific audio and swimming-stroke sounds are not included. No sound assets are supplied, so the editor assignments are required for audible results.

## Validation
Files were committed and fetched back from GitHub. Unreal Engine 5.4 compile and in-game audio testing remain pending.
