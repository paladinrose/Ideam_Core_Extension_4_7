#pragma once

/**
 * spline_collider_builder.h
 * Multi-Strategy Physics Collider Generator (`SplineColliderBuilder`, `godot::RefCounted`)
 * in `src/godot/surfaces/`.
 *
 * Generates physics-ready Godot `Shape3D`s from spline cages, `CSGSplineNode3D` hierarchies,
 * `SurfaceMeshNode3D`, and Loomis `FormScaffoldResource`s across 4 modes:
 *   0. `COLLIDER_CONCAVE_TRIMESH`: Exact `ConcavePolygonShape3D` for static environments.
 *   1. `COLLIDER_CONVEX_HULL`: Fast `ConvexPolygonShape3D` for single dynamic rigid bodies.
 *   2. `COLLIDER_COMPOUND_HIERARCHY`: Emits one convex `Shape3D` + local `Transform3D` per
 *      positive leaf in a `CSGSplineNode3D` tree (ideal for concave dynamic assemblies).
 *   3. `COLLIDER_RAGDOLL_PHYSICAL_BONES`: Emits bone-aligned `CapsuleShape3D` / convex shapes
 *      + `SocketPod` joint limits directly from a Loomis `FormScaffoldResource`.
 */

#include "../design/form_scaffold_resource.h"
#include "../splines/spline_3d/csg_spline_node_3d.h"

#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/classes/capsule_shape3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/concave_polygon_shape3d.hpp>
#include <godot_cpp/classes/convex_polygon_shape3d.hpp>
#include <godot_cpp/classes/physics_body3d.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/classes/shape3d.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/typed_array.hpp>

namespace ideam::godot_ext {

enum SplineColliderBakeMode : int32_t {
    COLLIDER_CONCAVE_TRIMESH        = 0,
    COLLIDER_CONVEX_HULL            = 1,
    COLLIDER_COMPOUND_HIERARCHY     = 2,
    COLLIDER_RAGDOLL_PHYSICAL_BONES = 3
};

class SplineColliderBuilder : public godot::RefCounted {
    GDCLASS(SplineColliderBuilder, godot::RefCounted)

protected:
    static void _bind_methods();

private:
    static void _collect_csg_leaf_colliders(
        const CSGSplineNode3D *p_node,
        const godot::Transform3D &p_local_to_root,
        godot::TypedArray<godot::Dictionary> &r_out
    );

public:
    SplineColliderBuilder() = default;
    ~SplineColliderBuilder() override = default;

    [[nodiscard]] static godot::Ref<godot::ConcavePolygonShape3D> build_trimesh_from_mesh(
        const godot::Ref<godot::ArrayMesh> &p_mesh
    );

    [[nodiscard]] static godot::Ref<godot::ConvexPolygonShape3D> build_convex_from_mesh(
        const godot::Ref<godot::ArrayMesh> &p_mesh,
        bool p_clean = true,
        bool p_simplify = true
    );

    /**
     * Walks a `CSGSplineNode3D` hierarchy and returns `TypedArray<Dictionary>` entries:
     *   `{ "name": String, "shape": Ref<Shape3D>, "transform": Transform3D }`
     * containing one convex hull per positive leaf volume.
     */
    [[nodiscard]] static godot::TypedArray<godot::Dictionary> build_compound_from_csg_hierarchy(
        const CSGSplineNode3D *p_root
    );

    /**
     * Builds bone-aligned ragdoll collider descriptors (`{ "bone_name", "shape", "transform",
     * "mass_kg", "joint_limit_lower_deg", "joint_limit_upper_deg", "joint_axis_index" }`)
     * from a Loomis `FormScaffoldResource` (supporting both analytic and `PRIMITIVE_SPLINE_CAGE` nodes).
     */
    [[nodiscard]] static godot::TypedArray<godot::Dictionary> build_ragdoll_from_scaffold(
        const godot::Ref<FormScaffoldResource> &p_scaffold
    );

    /**
     * Instantiates `CollisionShape3D` children (tagged with `ideam_collider_managed`)
     * directly onto `p_body` from any descriptor list produced above.
     */
    static int sync_descriptors_to_physics_body(
        godot::PhysicsBody3D *p_body,
        const godot::TypedArray<godot::Dictionary> &p_descriptors
    );
};

} // namespace ideam::godot_ext

VARIANT_ENUM_CAST(ideam::godot_ext::SplineColliderBakeMode);
