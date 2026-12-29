# NEXORA: HORIZON — Vehicle Prototype (Marco 2.2)

## Included
- A reusable `AHorizonVehiclePawn` with an editor-assigned static mesh.
- Physics-based throttle, reverse, steering torque and braking.
- Possession handoff from `AHorizonCharacter` to the vehicle.
- Exit restores the character and places it beside the vehicle.
- A dedicated spring-arm chase camera.
- Input hooks intended for keyboard, controller and mobile UI.

## Required Unreal Editor setup
1. Create a Blueprint based on `AHorizonVehiclePawn`.
2. Assign a vehicle Static Mesh with suitable collision; the mesh must support physics simulation.
3. Tune mass, damping, center of mass and collision in the mesh/physics asset.
4. Configure Project Settings > Input:
   - Axis `MoveForward`: W=1, S=-1, gamepad left Y as desired.
   - Axis `MoveRight`: D=1, A=-1, gamepad left X as desired.
   - Action `Interact`: E (or a mobile interaction button).
   - Action `ExitVehicle`: F.
   - Action `Brake`: Space.
5. Place the vehicle Blueprint in the level. Aim at its mesh and press Interact to enter.
6. Create mobile UI buttons that inject the same input actions/axis values.

## Important limitations
- This is a lightweight physics prototype, not a production wheel/suspension simulation.
- No wheel steering animation, tire friction model, gearbox, engine audio, damage, traffic AI or vehicle HUD is included.
- The project uses legacy input bindings; Enhanced Input assets are not generated automatically.
- The vehicle mesh and collision are not included in source.
- The driver character is hidden and collision-disabled while possessing the vehicle.
- Vehicle physics and camera behavior require in-editor tuning and playtesting, especially on Android.

## Performance notes
- Use a low-complexity collision mesh and conservative physics settings on mobile.
- Keep vehicle tick and physics settings simple; profile on the target Android device.
