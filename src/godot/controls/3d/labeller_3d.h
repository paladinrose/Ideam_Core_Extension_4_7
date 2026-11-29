#pragma once

/**
 * labeller_3d.h
 * Native C++ Priority-Ranked World-Space Callout & Billboard Manager (`src/godot/controls/3d/`).
 *
 * Replaces legacy `labeller3d.gd` with a tight C++ update pass backed by `Control3DPool` +
 * `UIAtlasSubViewport`. Powers in-scene SceneTree badges, Phase 4 lint callouts, and 3D
 * `IdeamTutorials` spotlights without cluttering the VR headset.
 */

#include "control_3d_pool.h"

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/callable.hpp>

#include <vector>

namespace ideam::godot_ext {

class Labeller3D : public godot::Node3D {
    GDCLASS(Labeller3D, godot::Node3D)

private:
    struct LabelEntry {
        godot::ObjectID target_id;
        godot::ObjectID label_control_id;
        godot::Callable on_show_callback;
        int32_t priority = 0;
        float delay_remaining = 0.0f;
        bool position_from_target = true;
        bool shown = false;
    };

    godot::ObjectID control_pool_id_;
    int32_t max_labels_ = 12;
    float label_distance_ = 0.35f;
    bool use_label_distance_as_percentage_ = false;
    bool default_position_from_target_ = true;
    float prelabel_time_ = 0.05f;
    int32_t default_priority_ = 0;

    std::vector<LabelEntry> entries_;

    [[nodiscard]] Control3DPool *_resolve_pool() const;
    void _show_entry(LabelEntry &r_entry);
    void _hide_entry(LabelEntry &r_entry);

protected:
    static void _bind_methods();

public:
    Labeller3D() = default;
    ~Labeller3D() override = default;

    void _process(double p_delta) override;

    void set_control_pool(Control3DPool *p_pool);
    [[nodiscard]] Control3DPool *get_control_pool() const { return _resolve_pool(); }

    void set_max_labels(int32_t p_max);
    [[nodiscard]] int32_t get_max_labels() const noexcept { return max_labels_; }

    void set_label_distance(float p_dist);
    [[nodiscard]] float get_label_distance() const noexcept { return label_distance_; }

    void set_use_label_distance_as_percentage(bool p_use_pct);
    [[nodiscard]] bool get_use_label_distance_as_percentage() const noexcept { return use_label_distance_as_percentage_; }

    void set_default_position_from_target(bool p_from_target);
    [[nodiscard]] bool get_default_position_from_target() const noexcept { return default_position_from_target_; }

    void set_prelabel_time(float p_time);
    [[nodiscard]] float get_prelabel_time() const noexcept { return prelabel_time_; }

    void set_default_priority(int32_t p_priority);
    [[nodiscard]] int32_t get_default_priority() const noexcept { return default_priority_; }

    // --- Target Tracking API ---
    void target_enter(
        godot::Node3D *p_target,
        const godot::Callable &p_on_show = godot::Callable(),
        int32_t p_priority = 0,
        float p_delay = -1.0f
    );
    void target_exit(godot::Node3D *p_target);
    void clear_all_targets();
};

} // namespace ideam::godot_ext
