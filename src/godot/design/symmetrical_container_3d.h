#pragma once

/**
 * symmetrical_container_3d.h
 * Biological & Hierarchical Symmetry Layout Container (`SymmetricalContainer3D`, `Container3D`)
 * in `src/godot/design/`.
 *
 * Enforces right-handed spatial & nested-container lockstep across paired anatomical
 * subtrees (Bilateral X/Y/Z, Radial-N, Glide-Alternating, and Central Inversion):
 *   - Pairs children explicitly via `register_symmetry_pair()` or automatically by
 *     `_L`/`_R` and `Left`/`Right` naming conventions.
 *   - Mirrors positions, Euler rotations, and nested `Container3D` layout parameters
 *     (e.g., a left hand's `RadialContainer3D` radius & finger arc mirrored onto the
 *     right hand with reversed arc direction) without ever using negative scale (`det > 0`).
 *   - Gated by `symmetry_locked`: flipping `symmetry_locked = false` (driven by the
 *     Character Modeler's `Details` toggle or a `MetamorphicContainer3D` fracture rule)
 *     suspends lockstep non-destructively so asymmetric edits can be authored cleanly.
 */

#include "container_3d.h"

#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/transform3d.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::godot_ext {

enum SymmetryContainerMode : int32_t {
    SYM_MODE_BILATERAL_X       = 0, ///< Mirror across YZ plane (X = 0)
    SYM_MODE_BILATERAL_Y       = 1, ///< Mirror across XZ plane (Y = 0)
    SYM_MODE_BILATERAL_Z       = 2, ///< Mirror across XY plane (Z = 0)
    SYM_MODE_RADIAL_N          = 3, ///< N-fold rotational symmetry around Y axis
    SYM_MODE_GLIDE_ALTERNATING = 4, ///< Bilateral X mirror + alternating glide offset
    SYM_MODE_CENTRAL_INVERSION = 5  ///< Point reflection through local origin
};

class SymmetricalContainer3D : public Container3D {
    GDCLASS(SymmetricalContainer3D, Container3D)

private:
    SymmetryContainerMode symmetry_mode_ = SYM_MODE_BILATERAL_X;
    int radial_fold_count_               = 2;
    godot::Vector3 glide_offset_         = godot::Vector3(0.0f, 0.15f, 0.0f);
    bool symmetry_locked_                = true;
    bool clamp_midline_children_         = true;
    godot::Dictionary pair_registry_;    ///< `String(name_a) -> String(name_b)`

    bool is_syncing_lockstep_            = false;

    void _connect_descendant_containers(godot::Node *p_node);
    void _disconnect_descendant_containers(godot::Node *p_node);
    void _on_descendant_container_layout_changed(godot::Object *p_container);

    [[nodiscard]] godot::Node3D *_find_direct_branch_ancestor(godot::Node *p_node) const;
    [[nodiscard]] godot::String _resolve_partner_branch_name(const godot::String &p_branch_name) const;
    [[nodiscard]] static godot::String _swap_lr_name(const godot::String &p_name);

protected:
    static void _bind_methods();
    void _notification(int p_what);

public:
    SymmetricalContainer3D() = default;
    ~SymmetricalContainer3D() override = default;

    // --- Properties ---
    void set_symmetry_mode(SymmetryContainerMode p_mode);
    [[nodiscard]] SymmetryContainerMode get_symmetry_mode() const noexcept { return symmetry_mode_; }

    void set_radial_fold_count(int p_folds);
    [[nodiscard]] int get_radial_fold_count() const noexcept { return radial_fold_count_; }

    void set_glide_offset(const godot::Vector3 &p_offset);
    [[nodiscard]] godot::Vector3 get_glide_offset() const noexcept { return glide_offset_; }

    void set_symmetry_locked(bool p_locked);
    [[nodiscard]] bool is_symmetry_locked() const noexcept { return symmetry_locked_; }

    void set_clamp_midline_children(bool p_clamp);
    [[nodiscard]] bool get_clamp_midline_children() const noexcept { return clamp_midline_children_; }

    void set_pair_registry(const godot::Dictionary &p_reg);
    [[nodiscard]] godot::Dictionary get_pair_registry() const { return pair_registry_; }

    // --- Explicit Pairing & Mirror Utilities ---
    void register_symmetry_pair(const godot::String &p_name_a, const godot::String &p_name_b);
    void unregister_symmetry_pair(const godot::String &p_name);

    [[nodiscard]] godot::Node3D *find_mirror_partner_node(godot::Node3D *p_node) const;

    /**
     * Right-handed mirror of `p_xform` across the configured symmetry plane/mode.
     * Preserves positive scale (`det > 0`) so normals, physics colliders, and bones never invert.
     */
    [[nodiscard]] static godot::Transform3D mirror_transform_right_handed(
        const godot::Transform3D &p_xform,
        SymmetryContainerMode p_mode,
        const godot::Vector3 &p_glide_offset = godot::Vector3()
    );

    [[nodiscard]] static int get_mirror_axis_index(SymmetryContainerMode p_mode) noexcept;

    /**
     * Propagates spatial transform and nested `Container3D` layout parameters from
     * `p_edited_node` to its mirror partner in lockstep (no-op if `symmetry_locked_` is false).
     */
    bool propagate_subtree_edit(godot::Node3D *p_edited_node);

    void sync_all_pairs();
    void refit_children_3d() override;

    [[nodiscard]] godot::Dictionary export_layout_params() const override;
    void apply_mirrored_layout_params(const godot::Dictionary &p_params, int p_mirror_axis) override;
};

} // namespace ideam::godot_ext

VARIANT_ENUM_CAST(ideam::godot_ext::SymmetryContainerMode);
