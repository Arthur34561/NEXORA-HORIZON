use bevy::prelude::*;
use bevy::core_pipeline::tonemapping::Tonemapping;
use bevy::pbr::{VolumetricFogSettings, VolumetricLight};
use bevy::core_pipeline::bloom::BloomSettings;
use bevy::window::PrimaryWindow;
use bevy::render::camera::RenderTarget;
use bevy::render::view::visibility::RenderLayers;
use bevy::render::render_asset::RenderAssetUsages;
use bevy::render::render_resource::{Extent3d, TextureDimension, TextureFormat, TextureUsages};

#[derive(Component)]
struct Player;

#[derive(Component)]
struct FollowCamera;

#[derive(Component)]
struct ReflectionCamera;

#[derive(Component)]
struct MoveControl(Vec2);

#[derive(Component)]
struct JumpControl;

#[derive(Component)]
struct NpcRoutine {
    home: Vec3,
    workplace: Vec3,
    phase: f32,
}

#[derive(Component)]
struct Vehicle;

#[derive(Component)]
struct Door {
    open: bool,
}

#[derive(Resource, Default)]
struct VehicleState {
    driving: bool,
}

#[derive(Component, Default)]
struct PlayerPhysics {
    vertical_velocity: f32,
}

#[derive(Resource)]
struct CameraOrbit {
    yaw: f32,
    pitch: f32,
}

#[derive(Resource)]
struct MovementSettings {
    speed: f32,
}

pub fn run() {
    App::new()
        .insert_resource(MovementSettings { speed: 8.0 })
        .insert_resource(CameraOrbit { yaw: 0.0, pitch: 0.0 })
        .init_resource::<VehicleState>()
        .add_plugins(DefaultPlugins.set(WindowPlugin {
            primary_window: Some(Window {
                title: "NEXORA: HORIZON — Rust Edition | Movement Prototype".to_string(),
                resolution: (1280.0, 720.0).into(),
                ..default()
            }),
            ..default()
        }))
        .add_systems(Startup, setup_world)
        .add_systems(Update, (player_movement, camera_touch_look, camera_follow, update_reflection_camera, npc_routines, vehicle_system, door_interaction))
        .run();
}

fn setup_world(
    mut commands: Commands,
    mut meshes: ResMut<Assets<Mesh>>,
    mut materials: ResMut<Assets<StandardMaterial>>,
    mut images: ResMut<Assets<Image>>,
) {
    commands.spawn((
        Camera3dBundle {
            camera: Camera { hdr: true, ..default() },
            transform: Transform::from_xyz(0.0, 9.0, 14.0)
                .looking_at(Vec3::new(0.0, 1.0, 0.0), Vec3::Y),
            ..default()
        },
        Tonemapping::AcesFitted,
        BloomSettings::NATURAL,
        VolumetricFogSettings { step_count: 24, ambient_intensity: 0.0, ..default() },
        FollowCamera,
        RenderLayers::layer(0).with(1),
    ));

    let reflection_size = Extent3d { width: 512, height: 512, depth_or_array_layers: 1 };
    let mut reflection_target = Image::new_fill(
        reflection_size,
        TextureDimension::D2,
        &[0, 0, 0, 255],
        TextureFormat::Rgba8UnormSrgb,
        RenderAssetUsages::default(),
    );
    reflection_target.texture_descriptor.usage =
        TextureUsages::TEXTURE_BINDING | TextureUsages::COPY_DST | TextureUsages::RENDER_ATTACHMENT;
    let reflection_image = images.add(reflection_target);
    commands.spawn((
        Camera3dBundle {
            camera: Camera {
                target: RenderTarget::Image(reflection_image.clone()),
                order: -1,
                ..default()
            },
            transform: Transform::from_xyz(0.0, -9.0, 14.0)
                .looking_at(Vec3::new(0.0, -1.0, 0.0), Vec3::NEG_Y),
            ..default()
        },
        ReflectionCamera,
        RenderLayers::layer(0),
    ));

    commands.spawn((DirectionalLightBundle {
        directional_light: DirectionalLight {
            illuminance: 12_000.0,
            shadows_enabled: true,
            ..default()
        },
        transform: Transform::from_xyz(-30.0, 45.0, 20.0)
            .looking_at(Vec3::ZERO, Vec3::Y),
        ..default()
    }, VolumetricLight, RenderLayers::layer(0).with(1)));

    let grass = materials.add(StandardMaterial {
        base_color: Color::rgb(0.16, 0.34, 0.19),
        perceptual_roughness: 0.92,
        metallic: 0.0,
        ..default()
    });
    commands.spawn((PbrBundle {
        mesh: meshes.add(Plane3d::default().mesh().size(180.0, 180.0)),
        material: grass,
        transform: Transform::from_xyz(0.0, -0.15, 0.0),
        ..default()
    }, RenderLayers::layer(1)));

    let road = materials.add(StandardMaterial {
        base_color: Color::rgb(0.12, 0.13, 0.15),
        perceptual_roughness: 0.78,
        metallic: 0.08,
        ..default()
    });
    commands.spawn(PbrBundle {
        mesh: meshes.add(Cuboid::new(180.0, 0.12, 10.0)),
        material: road.clone(),
        transform: Transform::from_xyz(0.0, -0.04, 0.0),
        ..default()
    });
    commands.spawn(PbrBundle {
        mesh: meshes.add(Cuboid::new(10.0, 0.13, 180.0)),
        material: road,
        transform: Transform::from_xyz(0.0, -0.03, 0.0),
        ..default()
    });

    let (building_albedo, building_normal, building_metal_rough) =
        create_brick_pbr_maps(&mut images);
    let building_material = materials.add(StandardMaterial {
        base_color: Color::WHITE,
        base_color_texture: Some(building_albedo),
        normal_map_texture: Some(building_normal),
        metallic_roughness_texture: Some(building_metal_rough),
        perceptual_roughness: 0.72,
        metallic: 0.05,
        ..default()
    });
    let building_specs = [
        (Vec3::new(-24.0, 5.0, -23.0), Vec3::new(15.0, 10.0, 14.0)),
        (Vec3::new(25.0, 7.0, -24.0), Vec3::new(18.0, 14.0, 16.0)),
        (Vec3::new(-25.0, 4.0, 24.0), Vec3::new(13.0, 8.0, 18.0)),
        (Vec3::new(26.0, 6.0, 24.0), Vec3::new(17.0, 12.0, 14.0)),
    ];
    for (position, size) in building_specs {
        commands.spawn(PbrBundle {
            mesh: meshes.add(Cuboid::new(size.x, size.y, size.z)),
            material: building_material.clone(),
            transform: Transform::from_translation(position),
            ..default()
        });
    }

    let trunk_material = materials.add(StandardMaterial {
        base_color: Color::rgb(0.27, 0.16, 0.09),
        perceptual_roughness: 0.96,
        ..default()
    });
    let canopy_material = materials.add(StandardMaterial {
        base_color: Color::rgb(0.08, 0.28, 0.13),
        perceptual_roughness: 0.88,
        ..default()
    });
    // Reuse mesh and material handles so Bevy can batch repeated tree draws.
    let trunk_mesh = meshes.add(Cylinder::new(0.55, 4.0));
    let canopy_mesh = meshes.add(Sphere::new(2.8).mesh().ico(2).unwrap());
    for x in [-65.0, -48.0, 48.0, 65.0] {
        for z in [-62.0, -42.0, 42.0, 62.0] {
            commands.spawn(PbrBundle {
                mesh: trunk_mesh.clone(),
                material: trunk_material.clone(),
                transform: Transform::from_xyz(x, 2.0, z),
                ..default()
            });
            commands.spawn(PbrBundle {
                mesh: canopy_mesh.clone(),
                material: canopy_material.clone(),
                transform: Transform::from_xyz(x, 5.2, z),
                ..default()
            });
        }
    }

    spawn_world_systems(&mut commands, &mut meshes, &mut materials, reflection_image.clone());
    spawn_mobile_controls(&mut commands);

    let player_material = materials.add(StandardMaterial {
        base_color: Color::rgb(0.12, 0.55, 0.95),
        metallic: 0.18,
        perceptual_roughness: 0.32,
        ..default()
    });
    commands.spawn((
        PbrBundle {
            mesh: meshes.add(Capsule3d::new(0.55, 1.2)),
            material: player_material,
            transform: Transform::from_xyz(0.0, 1.0, 4.0),
            ..default()
        },
        Player,
        PlayerPhysics::default(),
    ));
}


fn create_brick_pbr_maps(
    images: &mut Assets<Image>,
) -> (Handle<Image>, Handle<Image>, Handle<Image>) {
    const SIZE: usize = 64;
    let mut albedo = Vec::with_capacity(SIZE * SIZE * 4);
    let mut heights = vec![0.0_f32; SIZE * SIZE];
    let mut metal_rough = Vec::with_capacity(SIZE * SIZE * 4);

    for y in 0..SIZE {
        for x in 0..SIZE {
            let row = y / 16;
            let stagger = if row % 2 == 0 { 0 } else { 16 };
            let local_x = (x + stagger) % 32;
            let mortar = y % 16 < 2 || local_x < 2;
            let noise = ((x * 17 + y * 31 + x * y * 7) % 19) as i16 - 9;
            let (base, height, roughness) = if mortar {
                ([105_i16, 111_i16, 116_i16], 72.0_f32, 238_u8)
            } else {
                ([142_i16, 78_i16, 58_i16], 210.0_f32, 205_u8)
            };
            let i = y * SIZE + x;
            heights[i] = height;
            albedo.extend([
                (base[0] + noise).clamp(0, 255) as u8,
                (base[1] + noise).clamp(0, 255) as u8,
                (base[2] + noise).clamp(0, 255) as u8,
                255,
            ]);
            // glTF-style packed channels: G=roughness, B=metallic.
            metal_rough.extend([255, roughness, 12, 255]);
        }
    }

    let mut normal = Vec::with_capacity(SIZE * SIZE * 4);
    for y in 0..SIZE {
        for x in 0..SIZE {
            let left = heights[y * SIZE + x.saturating_sub(1)];
            let right = heights[y * SIZE + (x + 1).min(SIZE - 1)];
            let up = heights[y.saturating_sub(1) * SIZE + x];
            let down = heights[(y + 1).min(SIZE - 1) * SIZE + x];
            let n = Vec3::new((left - right) / 255.0, (up - down) / 255.0, 1.0).normalize();
            normal.extend([
                ((n.x * 0.5 + 0.5) * 255.0) as u8,
                ((n.y * 0.5 + 0.5) * 255.0) as u8,
                ((n.z * 0.5 + 0.5) * 255.0) as u8,
                255,
            ]);
        }
    }

    let size = Extent3d { width: SIZE as u32, height: SIZE as u32, depth_or_array_layers: 1 };
    let albedo = images.add(Image::new(size, TextureDimension::D2, albedo, TextureFormat::Rgba8UnormSrgb, RenderAssetUsages::default()));
    let normal = images.add(Image::new(size, TextureDimension::D2, normal, TextureFormat::Rgba8Unorm, RenderAssetUsages::default()));
    let metal_rough = images.add(Image::new(size, TextureDimension::D2, metal_rough, TextureFormat::Rgba8Unorm, RenderAssetUsages::default()));
    (albedo, normal, metal_rough)
}

fn update_reflection_camera(
    main_camera: Query<&Transform, (With<FollowCamera>, Without<ReflectionCamera>)>,
    mut reflection_camera: Query<&mut Transform, (With<ReflectionCamera>, Without<FollowCamera>)>,
) {
    const WATER_Y: f32 = -0.105;
    let (Ok(source), Ok(mut reflected)) =
        (main_camera.get_single(), reflection_camera.get_single_mut())
    else {
        return;
    };

    let p = source.translation;
    let mirrored_position = Vec3::new(p.x, WATER_Y * 2.0 - p.y, p.z);
    let forward = source.rotation * Vec3::NEG_Z;
    let up = source.rotation * Vec3::Y;
    let mirrored_forward = Vec3::new(forward.x, -forward.y, forward.z);
    let mirrored_up = Vec3::new(up.x, -up.y, up.z);
    *reflected = Transform::from_translation(mirrored_position)
        .looking_to(mirrored_forward, mirrored_up);
}

fn player_movement(
    time: Res<Time>,
    keyboard: Res<ButtonInput<KeyCode>>,
    settings: Res<MovementSettings>,
    vehicle_state: Res<VehicleState>,
    move_buttons: Query<(&Interaction, &MoveControl)>,
    jump_buttons: Query<&Interaction, (With<JumpControl>, Changed<Interaction>)>,
    mut player_query: Query<(&mut Transform, &mut PlayerPhysics), With<Player>>,
) {
    if vehicle_state.driving {
        return;
    }
    let Ok((mut transform, mut physics)) = player_query.get_single_mut() else {
        return;
    };

    let mut direction = Vec3::ZERO;
    if keyboard.pressed(KeyCode::KeyW) || keyboard.pressed(KeyCode::ArrowUp) {
        direction.z -= 1.0;
    }
    if keyboard.pressed(KeyCode::KeyS) || keyboard.pressed(KeyCode::ArrowDown) {
        direction.z += 1.0;
    }
    if keyboard.pressed(KeyCode::KeyA) || keyboard.pressed(KeyCode::ArrowLeft) {
        direction.x -= 1.0;
    }
    if keyboard.pressed(KeyCode::KeyD) || keyboard.pressed(KeyCode::ArrowRight) {
        direction.x += 1.0;
    }

    for (interaction, control) in &move_buttons {
        if *interaction == Interaction::Pressed {
            direction.x += control.0.x;
            direction.z += control.0.y;
        }
    }

    if direction.length_squared() > 0.0 {
        let direction = direction.normalize();
        let movement = direction * settings.speed * time.delta_seconds();
        let next_x = (transform.translation.x + movement.x).clamp(-82.0, 82.0);
        if !hits_building(next_x, transform.translation.z) {
            transform.translation.x = next_x;
        }
        let next_z = (transform.translation.z + movement.z).clamp(-82.0, 82.0);
        if !hits_building(transform.translation.x, next_z) {
            transform.translation.z = next_z;
        }
        transform.rotation = Quat::from_rotation_y(direction.x.atan2(-direction.z));
    }

    // Gravity and jump: the player's capsule rests with its center at y = 1.0.
    let touch_jump = jump_buttons.iter().any(|interaction| *interaction == Interaction::Pressed);
    if (keyboard.just_pressed(KeyCode::Space) || touch_jump) && transform.translation.y <= 1.001 {
        physics.vertical_velocity = 9.5;
    }
    physics.vertical_velocity -= 24.0 * time.delta_seconds();
    transform.translation.y += physics.vertical_velocity * time.delta_seconds();
    if transform.translation.y < 1.0 {
        transform.translation.y = 1.0;
        physics.vertical_velocity = 0.0;
    }
}



fn spawn_world_systems(
    commands: &mut Commands,
    meshes: &mut ResMut<Assets<Mesh>>,
    materials: &mut ResMut<Assets<StandardMaterial>>,
    reflection_image: Handle<Image>,
) {
    // Three named prototype residents with simple home/work routines.
    let npc_specs = [
        ("Lia", Vec3::new(-38.0, 1.0, -34.0), Vec3::new(-18.0, 1.0, -8.0), Color::rgb(0.82, 0.38, 0.62)),
        ("Noah", Vec3::new(39.0, 1.0, -36.0), Vec3::new(18.0, 1.0, -9.0), Color::rgb(0.32, 0.68, 0.86)),
        ("Maya", Vec3::new(-39.0, 1.0, 36.0), Vec3::new(-18.0, 1.0, 9.0), Color::rgb(0.88, 0.68, 0.28)),
    ];
    for (index, (_name, home, workplace, color)) in npc_specs.into_iter().enumerate() {
        let material = materials.add(color);
        commands.spawn((
            PbrBundle {
                mesh: meshes.add(Capsule3d::new(0.45, 1.0)),
                material,
                transform: Transform::from_translation(home),
                ..default()
            },
            NpcRoutine { home, workplace, phase: index as f32 * 2.1 },
        ));
    }

    // Simple drivable greybox car near the player start.
    let car_material = materials.add(Color::rgb(0.78, 0.16, 0.12));
    commands.spawn((
        PbrBundle {
            mesh: meshes.add(Cuboid::new(2.2, 1.0, 4.0)),
            material: car_material,
            transform: Transform::from_xyz(5.0, 0.65, 8.0),
            ..default()
        },
        Vehicle,
    ));

    let reflective_water = materials.add(StandardMaterial {
        base_color: Color::WHITE,
        base_color_texture: Some(reflection_image),
        metallic: 0.12,
        perceptual_roughness: 0.12,
        reflectance: 0.8,
        ..default()
    });
    commands.spawn((
        PbrBundle {
            mesh: meshes.add(Plane3d::default().mesh().size(22.0, 16.0)),
            material: reflective_water,
            transform: Transform::from_xyz(0.0, -0.105, -18.0),
            ..default()
        },
        RenderLayers::layer(1),
    ));

    // Emissive landmark strip for bloom/post-processing validation.
    let glow_material = materials.add(StandardMaterial {
        base_color: Color::rgb(0.05, 0.55, 0.95),
        emissive: Color::rgb(2.5, 7.0, 12.0).into(),
        metallic: 0.25,
        perceptual_roughness: 0.22,
        ..default()
    });
    commands.spawn(PbrBundle {
        mesh: meshes.add(Cuboid::new(5.0, 0.18, 0.18)),
        material: glow_material,
        transform: Transform::from_xyz(0.0, 3.4, -18.0),
        ..default()
    });

    // An interactive door used to prototype enterable building interactions.
    let door_material = materials.add(Color::rgb(0.34, 0.19, 0.09));
    commands.spawn((
        PbrBundle {
            mesh: meshes.add(Cuboid::new(1.8, 2.8, 0.18)),
            material: door_material,
            transform: Transform::from_xyz(8.0, 1.25, -2.0),
            ..default()
        },
        Door { open: false },
    ));
}

fn npc_routines(time: Res<Time>, mut npcs: Query<(&mut Transform, &NpcRoutine)>) {
    let clock = time.elapsed_seconds();
    for (mut transform, routine) in &mut npcs {
        // Residents alternate between home and workplace on a repeating schedule.
        let progress = ((clock / 18.0 + routine.phase).sin() + 1.0) * 0.5;
        let target = routine.home.lerp(routine.workplace, progress);
        transform.translation = transform.translation.lerp(target, 0.025);
        let direction = routine.workplace - routine.home;
        if direction.length_squared() > 0.01 {
            transform.rotation = Quat::from_rotation_y(direction.x.atan2(-direction.z));
        }
    }
}

fn vehicle_system(
    time: Res<Time>,
    keyboard: Res<ButtonInput<KeyCode>>,
    mut state: ResMut<VehicleState>,
    mut player: Query<&mut Transform, (With<Player>, Without<Vehicle>)>,
    mut vehicles: Query<&mut Transform, (With<Vehicle>, Without<Player>)>,
) {
    let (Ok(mut player_transform), Ok(mut vehicle_transform)) =
        (player.get_single_mut(), vehicles.get_single_mut())
    else {
        return;
    };

    if keyboard.just_pressed(KeyCode::KeyF) {
        if state.driving {
            state.driving = false;
            player_transform.translation = vehicle_transform.translation + Vec3::new(2.0, 0.0, 0.0);
        } else if player_transform.translation.distance(vehicle_transform.translation) < 4.5 {
            state.driving = true;
            player_transform.translation = vehicle_transform.translation + Vec3::Y;
        }
    }

    if state.driving {
        let mut throttle = 0.0;
        let mut steering = 0.0;
        if keyboard.pressed(KeyCode::KeyW) || keyboard.pressed(KeyCode::ArrowUp) { throttle += 1.0; }
        if keyboard.pressed(KeyCode::KeyS) || keyboard.pressed(KeyCode::ArrowDown) { throttle -= 1.0; }
        if keyboard.pressed(KeyCode::KeyA) || keyboard.pressed(KeyCode::ArrowLeft) { steering += 1.0; }
        if keyboard.pressed(KeyCode::KeyD) || keyboard.pressed(KeyCode::ArrowRight) { steering -= 1.0; }

        vehicle_transform.rotate_y(steering * time.delta_seconds() * 1.6);
        let forward = vehicle_transform.forward();
        vehicle_transform.translation += forward * throttle * 14.0 * time.delta_seconds();
        vehicle_transform.translation.x = vehicle_transform.translation.x.clamp(-82.0, 82.0);
        vehicle_transform.translation.z = vehicle_transform.translation.z.clamp(-82.0, 82.0);
        player_transform.translation = vehicle_transform.translation + Vec3::Y;
        player_transform.rotation = vehicle_transform.rotation;
    }
}

fn door_interaction(
    keyboard: Res<ButtonInput<KeyCode>>,
    player: Query<&Transform, With<Player>>,
    mut doors: Query<(&mut Transform, &mut Door)>,
) {
    if !keyboard.just_pressed(KeyCode::KeyE) {
        return;
    }
    let Ok(player_transform) = player.get_single() else { return; };

    for (mut door_transform, mut door) in &mut doors {
        let distance = player_transform.translation.distance(door_transform.translation);
        if distance < 3.8 {
            door.open = !door.open;
            door_transform.rotation = if door.open {
                Quat::from_rotation_y(1.25)
            } else {
                Quat::IDENTITY
            };
            break;
        }
    }
}

fn spawn_mobile_controls(commands: &mut Commands) {
    spawn_control_button(commands, "▲", Vec2::new(0.0, -1.0), 76.0, 142.0);
    spawn_control_button(commands, "▼", Vec2::new(0.0, 1.0), 76.0, 24.0);
    spawn_control_button(commands, "◀", Vec2::new(-1.0, 0.0), 18.0, 83.0);
    spawn_control_button(commands, "▶", Vec2::new(1.0, 0.0), 134.0, 83.0);

    commands.spawn((
        ButtonBundle {
            style: Style {
                position_type: PositionType::Absolute,
                right: Val::Px(28.0),
                bottom: Val::Px(42.0),
                width: Val::Px(76.0),
                height: Val::Px(76.0),
                justify_content: JustifyContent::Center,
                align_items: AlignItems::Center,
                ..default()
            },
            background_color: Color::rgb(0.08, 0.35, 0.72).into(),
            ..default()
        },
        JumpControl,
    )).with_children(|parent| {
        parent.spawn(TextBundle::from_section(
            "PULAR",
            TextStyle { font_size: 18.0, color: Color::WHITE, ..default() },
        ));
    });
}

fn spawn_control_button(
    commands: &mut Commands,
    label: &'static str,
    direction: Vec2,
    left: f32,
    bottom: f32,
) {
    commands.spawn((
        ButtonBundle {
            style: Style {
                position_type: PositionType::Absolute,
                left: Val::Px(left),
                bottom: Val::Px(bottom),
                width: Val::Px(54.0),
                height: Val::Px(54.0),
                justify_content: JustifyContent::Center,
                align_items: AlignItems::Center,
                ..default()
            },
            background_color: Color::rgba(0.05, 0.12, 0.22, 0.78).into(),
            ..default()
        },
        MoveControl(direction),
    )).with_children(|parent| {
        parent.spawn(TextBundle::from_section(
            label,
            TextStyle { font_size: 24.0, color: Color::WHITE, ..default() },
        ));
    });
}

fn hits_building(x: f32, z: f32) -> bool {
    // Approximate horizontal collision bounds for the four greybox buildings.
    let buildings = [
        (-24.0_f32, -23.0_f32, 7.5_f32, 7.0_f32),
        (25.0, -24.0, 9.0, 8.0),
        (-25.0, 24.0, 6.5, 9.0),
        (26.0, 24.0, 8.5, 7.0),
    ];
    buildings.iter().any(|(bx, bz, half_x, half_z)| {
        (x - bx).abs() < half_x + 0.7 && (z - bz).abs() < half_z + 0.7
    })
}

fn camera_touch_look(
    touches: Res<Touches>,
    windows: Query<&Window, With<PrimaryWindow>>,
    mut orbit: ResMut<CameraOrbit>,
) {
    let Ok(window) = windows.get_single() else {
        return;
    };

    // Drag on the right half of the screen to rotate the view.
    // The left half remains dedicated to the movement D-pad.
    for touch in touches.iter() {
        if touch.position().x > window.width() * 0.48 {
            let delta = touch.delta();
            orbit.yaw -= delta.x * 0.006;
            orbit.pitch = (orbit.pitch - delta.y * 0.004)
                .clamp(-0.65, 0.55);
        }
    }
}

fn camera_follow(
    time: Res<Time>,
    orbit: Res<CameraOrbit>,
    player_query: Query<&Transform, (With<Player>, Without<FollowCamera>)>,
    mut camera_query: Query<&mut Transform, (With<FollowCamera>, Without<Player>)>,
) {
    let (Ok(player), Ok(mut camera)) =
        (player_query.get_single(), camera_query.get_single_mut())
    else {
        return;
    };

    let target = player.translation + Vec3::Y * 1.2;
    let orbit_rotation = Quat::from_euler(EulerRot::YXZ, orbit.yaw, orbit.pitch, 0.0);
    let offset = orbit_rotation * Vec3::new(0.0, 7.0, 11.0);
    let desired_position = target + offset;
    let smoothing = 1.0 - (-5.0 * time.delta_seconds()).exp();
    camera.translation = camera.translation.lerp(desired_position, smoothing);
    camera.look_at(target, Vec3::Y);
}


// Android NativeActivity entrypoint used by Bevy 0.14.2 and cargo-apk.
#[bevy_main]
pub fn android_main() {
    run();
}
