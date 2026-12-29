use bevy::prelude::*;

fn main() {
    App::new()
        .add_plugins(DefaultPlugins.set(WindowPlugin {
            primary_window: Some(Window {
                title: "NEXORA: HORIZON — Rust Edition | 3D Prototype".to_string(),
                resolution: (1280.0, 720.0).into(),
                ..default()
            }),
            ..default()
        }))
        .add_systems(Startup, setup_world)
        .run();
}

fn setup_world(
    mut commands: Commands,
    mut meshes: ResMut<Assets<Mesh>>,
    mut materials: ResMut<Assets<StandardMaterial>>,
) {
    // Camera and sunlight
    commands.spawn(Camera3dBundle {
        transform: Transform::from_xyz(24.0, 22.0, 30.0)
            .looking_at(Vec3::new(0.0, 0.0, 0.0), Vec3::Y),
        ..default()
    });

    commands.spawn(DirectionalLightBundle {
        directional_light: DirectionalLight {
            illuminance: 12_000.0,
            shadows_enabled: false,
            ..default()
        },
        transform: Transform::from_xyz(-30.0, 45.0, 20.0)
            .looking_at(Vec3::ZERO, Vec3::Y),
        ..default()
    });

    // Large green test area
    let grass = materials.add(Color::rgb(0.16, 0.34, 0.19).into());
    commands.spawn(PbrBundle {
        mesh: meshes.add(Plane3d::default().mesh().size(180.0, 180.0)),
        material: grass,
        transform: Transform::from_xyz(0.0, -0.15, 0.0),
        ..default()
    });

    // Simple road crossing the prototype area
    let road = materials.add(Color::rgb(0.12, 0.13, 0.15).into());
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

    // Small greybox buildings to establish the first city block
    let building_material = materials.add(Color::rgb(0.48, 0.53, 0.59).into());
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

    // Tree prototypes around the edge of the test area
    let trunk_material = materials.add(Color::rgb(0.27, 0.16, 0.09).into());
    let canopy_material = materials.add(Color::rgb(0.08, 0.28, 0.13).into());
    for x in [-65.0, -48.0, 48.0, 65.0] {
        for z in [-62.0, -42.0, 42.0, 62.0] {
            commands.spawn(PbrBundle {
                mesh: meshes.add(Cylinder::new(0.55, 4.0)),
                material: trunk_material.clone(),
                transform: Transform::from_xyz(x, 2.0, z),
                ..default()
            });
            commands.spawn(PbrBundle {
                mesh: meshes.add(Sphere::new(2.8).mesh().ico(2).unwrap()),
                material: canopy_material.clone(),
                transform: Transform::from_xyz(x, 5.2, z),
                ..default()
            });
        }
    }

    // Temporary player marker: visual placeholder, not yet controllable
    let player_material = materials.add(Color::rgb(0.12, 0.55, 0.95).into());
    commands.spawn(PbrBundle {
        mesh: meshes.add(Capsule3d::new(0.55, 1.2)),
        material: player_material,
        transform: Transform::from_xyz(0.0, 1.0, 4.0),
        ..default()
    });
}
