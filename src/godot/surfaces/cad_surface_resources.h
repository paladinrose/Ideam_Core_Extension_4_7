#pragma once

/**
 * cad_surface_resources.h
 * Godot `SurfacePatchResource` subclasses (`src/godot/surfaces/`) exposing CAD
 * spline-driven surface meshing directly inside `IdeamSurfaces`, `SurfaceMeshNode3D`,
 * and `SurfacesComposer`:
 *   - `LoftSurface3DResource`: Multi-section skinning & ruled surfaces across `TypedArray<Spline3DResource>`.
 *   - `RevolveSurface3DResource`: Surface of revolution / lathe (+ optional helical pitch) from a profile `Spline3DResource`.
 *   - `BirailSweepSurface3DResource`: Classic CAD 2-rail sweep (`Sweep2`) between `rail_a` and `rail_b`.
 *
 * Every resource automatically reconnects to its driving `Spline3DResource` `"changed"`
 * signals so editing any curve in 3D immediately updates the generated surface & colliders.
 */

#include "surface_patch_resource.h"
#include "../../core/surfaces/cad_surfaces_3d.h"
#include "../splines/spline_3d/spline_3d_resource.h"

#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::godot_ext {

// ============================================================================
// 1. Loft / Ruled Surface Resource
// ============================================================================

class LoftSurface3DResource : public SurfacePatchResource {
    GDCLASS(LoftSurface3DResource, SurfacePatchResource)

private:
    godot::TypedArray<Spline3DResource> sections_;
    bool ruled_linear_ = false;
    bool closed_v_     = false;

    mutable core::LoftSurface3D<real_t> core_loft_;
    mutable bool core_dirty_ = true;

    void _connect_spline(const godot::Ref<Spline3DResource> &p_sp);
    void _disconnect_spline(const godot::Ref<Spline3DResource> &p_sp);
    void _on_spline_changed();
    void _sync_core() const;

protected:
    static void _bind_methods();

public:
    LoftSurface3DResource();
    ~LoftSurface3DResource() override;

    [[nodiscard]] bool is_patch_valid() const override;
    [[nodiscard]] godot::String get_patch_type_label() const override {
        return ruled_linear_ ? "Ruled Surface" : "Loft Surface";
    }
    [[nodiscard]] core::SurfaceFrame3DPOD<real_t> sample_core_frame(real_t p_u, real_t p_v, uint32_t p_patch_id = 0u) const override;
    [[nodiscard]] core::SurfaceQuadMesh3D<real_t> tessellate_core_quad_mesh(int p_lod_level = 0, uint32_t p_patch_id = 0u) const override;

    void set_sections(const godot::TypedArray<Spline3DResource> &p_sections);
    [[nodiscard]] godot::TypedArray<Spline3DResource> get_sections() const { return sections_; }

    void set_ruled_linear(bool p_ruled);
    [[nodiscard]] bool get_ruled_linear() const noexcept { return ruled_linear_; }

    void set_closed_v(bool p_closed);
    [[nodiscard]] bool get_closed_v() const noexcept { return closed_v_; }

    void setup_default_loft();
};

// ============================================================================
// 2. Revolve / Lathe Surface Resource
// ============================================================================

class RevolveSurface3DResource : public SurfacePatchResource {
    GDCLASS(RevolveSurface3DResource, SurfacePatchResource)

private:
    godot::Ref<Spline3DResource> profile_spline_;
    godot::Vector3 axis_origin_    = godot::Vector3(0.0f, 0.0f, 0.0f);
    godot::Vector3 axis_direction_ = godot::Vector3(0.0f, 1.0f, 0.0f);
    real_t start_angle_deg_        = static_cast<real_t>(0.0);
    real_t sweep_angle_deg_        = static_cast<real_t>(360.0);
    real_t helical_pitch_          = static_cast<real_t>(0.0);

    mutable core::RevolveSurface3D<real_t> core_revolve_;
    mutable bool core_dirty_ = true;

    void _on_spline_changed();
    void _sync_core() const;

protected:
    static void _bind_methods();

public:
    RevolveSurface3DResource();
    ~RevolveSurface3DResource() override;

    [[nodiscard]] bool is_patch_valid() const override;
    [[nodiscard]] godot::String get_patch_type_label() const override { return "Revolve / Lathe"; }
    [[nodiscard]] core::SurfaceFrame3DPOD<real_t> sample_core_frame(real_t p_u, real_t p_v, uint32_t p_patch_id = 0u) const override;
    [[nodiscard]] core::SurfaceQuadMesh3D<real_t> tessellate_core_quad_mesh(int p_lod_level = 0, uint32_t p_patch_id = 0u) const override;

    void set_profile_spline(const godot::Ref<Spline3DResource> &p_spline);
    [[nodiscard]] godot::Ref<Spline3DResource> get_profile_spline() const { return profile_spline_; }

    void set_axis_origin(const godot::Vector3 &p_origin);
    [[nodiscard]] godot::Vector3 get_axis_origin() const noexcept { return axis_origin_; }

    void set_axis_direction(const godot::Vector3 &p_dir);
    [[nodiscard]] godot::Vector3 get_axis_direction() const noexcept { return axis_direction_; }

    void set_start_angle_deg(real_t p_deg);
    [[nodiscard]] real_t get_start_angle_deg() const noexcept { return start_angle_deg_; }

    void set_sweep_angle_deg(real_t p_deg);
    [[nodiscard]] real_t get_sweep_angle_deg() const noexcept { return sweep_angle_deg_; }

    void set_helical_pitch(real_t p_pitch);
    [[nodiscard]] real_t get_helical_pitch() const noexcept { return helical_pitch_; }

    void setup_default_vase_profile();
};

// ============================================================================
// 3. Birail Sweep (Sweep2) Surface Resource
// ============================================================================

class BirailSweepSurface3DResource : public SurfacePatchResource {
    GDCLASS(BirailSweepSurface3DResource, SurfacePatchResource)

private:
    godot::Ref<Spline3DResource> rail_a_;
    godot::Ref<Spline3DResource> rail_b_;
    godot::Ref<Spline3DResource> profile_spline_;
    bool maintain_height_scale_ = true;

    mutable core::BirailSweepSurface3D<real_t> core_birail_;
    mutable bool core_dirty_ = true;

    void _connect_spline(const godot::Ref<Spline3DResource> &p_sp);
    void _disconnect_spline(const godot::Ref<Spline3DResource> &p_sp);
    void _on_spline_changed();
    void _sync_core() const;

protected:
    static void _bind_methods();

public:
    BirailSweepSurface3DResource();
    ~BirailSweepSurface3DResource() override;

    [[nodiscard]] bool is_patch_valid() const override;
    [[nodiscard]] godot::String get_patch_type_label() const override { return "Birail Sweep"; }
    [[nodiscard]] core::SurfaceFrame3DPOD<real_t> sample_core_frame(real_t p_u, real_t p_v, uint32_t p_patch_id = 0u) const override;
    [[nodiscard]] core::SurfaceQuadMesh3D<real_t> tessellate_core_quad_mesh(int p_lod_level = 0, uint32_t p_patch_id = 0u) const override;

    void set_rail_a(const godot::Ref<Spline3DResource> &p_rail);
    [[nodiscard]] godot::Ref<Spline3DResource> get_rail_a() const { return rail_a_; }

    void set_rail_b(const godot::Ref<Spline3DResource> &p_rail);
    [[nodiscard]] godot::Ref<Spline3DResource> get_rail_b() const { return rail_b_; }

    void set_profile_spline(const godot::Ref<Spline3DResource> &p_profile);
    [[nodiscard]] godot::Ref<Spline3DResource> get_profile_spline() const { return profile_spline_; }

    void set_maintain_height_scale(bool p_scale);
    [[nodiscard]] bool get_maintain_height_scale() const noexcept { return maintain_height_scale_; }

    void setup_default_arch_ribbon();
};

} // namespace ideam::godot_ext
