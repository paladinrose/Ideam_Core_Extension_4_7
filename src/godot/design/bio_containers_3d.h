#pragma once

/**
 * bio_containers_3d.h
 * Biological & Procedural Layout Containers (`ChainContainer3D`, `BranchingContainer3D`)
 * in `src/godot/design/`.
 *
 *   - `ChainContainer3D`: Distributes child `Node3D`s along a live `Spline3DResource`
 *     using twist-free Rotation-Minimizing Bishop Frames (`compute_bishop_transforms`),
 *     with smooth start-to-end scale taper for spines, necks, tails, ribs, and tentacles.
 *   - `BranchingContainer3D`: Recursive bifurcation / phyllotaxis container arranging
 *     children into branching trees (antlers, wings, roots, or erupting bio-horror tendrils)
 *     with configurable `branch_factor`, `spread_angle_deg`, `length_step`, `length_decay`,
 *     and `twist_angle_deg`.
 *
 * Both inherit `Container3D` and implement `export_layout_params()` /
 * `apply_mirrored_layout_params()` so they participate seamlessly in
 * `SymmetricalContainer3D` lockstep!
 */

#include "container_3d.h"
#include "../splines/spline_3d/spline_3d_resource.h"

#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::godot_ext {

// ============================================================================
// 1. ChainContainer3D (Live Spline3D + Bishop-Frame Vertebrae / Tentacles)
// ============================================================================

class ChainContainer3D : public Container3D {
    GDCLASS(ChainContainer3D, Container3D)

private:
    godot::Ref<Spline3DResource> spine_spline_;
    real_t taper_scale_start_ = static_cast<real_t>(1.0);
    real_t taper_scale_end_   = static_cast<real_t>(0.55);
    bool align_to_tangent_    = true;
    godot::Vector3 up_vector_ = godot::Vector3(0.0f, 1.0f, 0.0f);

    void _on_spline_changed();

protected:
    static void _bind_methods();

public:
    ChainContainer3D();
    ~ChainContainer3D() override;

    void set_spine_spline(const godot::Ref<Spline3DResource> &p_spline);
    [[nodiscard]] godot::Ref<Spline3DResource> get_spine_spline() const { return spine_spline_; }

    void set_taper_scale_start(real_t p_scale);
    [[nodiscard]] real_t get_taper_scale_start() const noexcept { return taper_scale_start_; }

    void set_taper_scale_end(real_t p_scale);
    [[nodiscard]] real_t get_taper_scale_end() const noexcept { return taper_scale_end_; }

    void set_align_to_tangent(bool p_align);
    [[nodiscard]] bool get_align_to_tangent() const noexcept { return align_to_tangent_; }

    void set_up_vector(const godot::Vector3 &p_up);
    [[nodiscard]] godot::Vector3 get_up_vector() const noexcept { return up_vector_; }

    void refit_children_3d() override;
    [[nodiscard]] godot::Dictionary export_layout_params() const override;
    void apply_mirrored_layout_params(const godot::Dictionary &p_params, int p_mirror_axis) override;
};

// ============================================================================
// 2. BranchingContainer3D (Recursive Bifurcation / Antlers / Tendril Clusters)
// ============================================================================

class BranchingContainer3D : public Container3D {
    GDCLASS(BranchingContainer3D, Container3D)

private:
    int branch_factor_          = 2;
    real_t spread_angle_deg_    = static_cast<real_t>(32.0);
    real_t length_step_         = static_cast<real_t>(0.35);
    real_t length_decay_        = static_cast<real_t>(0.78);
    real_t twist_angle_deg_     = static_cast<real_t>(137.5); ///< Golden-angle phyllotaxis default
    bool mirror_twist_sign_     = false;

protected:
    static void _bind_methods();

public:
    BranchingContainer3D() = default;
    ~BranchingContainer3D() override = default;

    void set_branch_factor(int p_factor);
    [[nodiscard]] int get_branch_factor() const noexcept { return branch_factor_; }

    void set_spread_angle_deg(real_t p_deg);
    [[nodiscard]] real_t get_spread_angle_deg() const noexcept { return spread_angle_deg_; }

    void set_length_step(real_t p_step);
    [[nodiscard]] real_t get_length_step() const noexcept { return length_step_; }

    void set_length_decay(real_t p_decay);
    [[nodiscard]] real_t get_length_decay() const noexcept { return length_decay_; }

    void set_twist_angle_deg(real_t p_deg);
    [[nodiscard]] real_t get_twist_angle_deg() const noexcept { return twist_angle_deg_; }

    void set_mirror_twist_sign(bool p_mirror);
    [[nodiscard]] bool get_mirror_twist_sign() const noexcept { return mirror_twist_sign_; }

    void refit_children_3d() override;
    [[nodiscard]] godot::Dictionary export_layout_params() const override;
    void apply_mirrored_layout_params(const godot::Dictionary &p_params, int p_mirror_axis) override;
};

} // namespace ideam::godot_ext
