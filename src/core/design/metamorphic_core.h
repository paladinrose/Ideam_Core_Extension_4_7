#pragma once

/**
 * metamorphic_core.h
 * Progressive Metamorphic Body-Horror Mutation Engine (`ideam::core`)
 * in `src/core/design/`.
 *
 * Pure C++26 core powering non-destructive, phase-driven (`mutation_phase` in [0..1])
 * biological mutations over `FormScaffoldCore` and `Container3D` hierarchies:
 *   - Bilateral symmetry fracture (`META_OP_BREAK_SYMMETRY`)
 *   - Unilateral limb/organ hypertrophy (`META_OP_HYPERTROPHY`)
 *   - Radial rosette proliferation (`META_OP_RADIAL_PROLIFERATION`)
 *   - Spine/tendril chain extrusion (`META_OP_CHAIN_EXTRUSION`)
 *   - Recursive branching eruption (`META_OP_BRANCH_ERUPTION`)
 *   - Seeded organic `SplineCageVolume3D` distortion (`META_OP_SPLINE_CAGE_DISTORTION`)
 *   - Smooth-union CSG biomass graft metadata (`META_OP_CSG_BIOMASS_GRAFT`)
 */

#include "form_scaffold.h"

#include <glm/glm.hpp>

#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace ideam::core {

enum class MetamorphicOp : uint8_t {
    META_OP_BREAK_SYMMETRY         = 0,
    META_OP_HYPERTROPHY            = 1,
    META_OP_RADIAL_PROLIFERATION   = 2,
    META_OP_CHAIN_EXTRUSION        = 3,
    META_OP_BRANCH_ERUPTION        = 4,
    META_OP_SPLINE_CAGE_DISTORTION = 5,
    META_OP_CSG_BIOMASS_GRAFT      = 6
};

struct MetamorphicRule {
    std::string rule_name;
    std::string target_name; ///< Scaffold node / container name, or `"*"` for global
    MetamorphicOp op               = MetamorphicOp::META_OP_HYPERTROPHY;
    float phase_start              = 0.0f;
    float phase_end                = 1.0f;
    float intensity                = 1.0f;
    glm::vec3 offset_delta         = glm::vec3(0.0f);
    glm::vec3 rotation_delta_deg   = glm::vec3(0.0f);
    glm::vec3 scale_multiplier     = glm::vec3(1.0f);
    float radial_arc_delta_deg     = 0.0f;
    float radial_radius_delta      = 0.0f;
    float csg_smooth_k             = 0.12f;
    uint32_t branch_generations    = 2u;
    uint32_t seed                  = 1337u;
    bool force_break_symmetry      = true;

    [[nodiscard]] float evaluate_weight(float p_phase) const noexcept {
        if (p_phase <= phase_start) return 0.0f;
        const float span = std::max(1e-4f, phase_end - phase_start);
        const float t    = std::clamp((p_phase - phase_start) / span, 0.0f, 1.0f);
        // Smoothstep Hermite curve for organic progressive metamorphosis
        return t * t * (3.0f - 2.0f * t) * intensity;
    }
};

struct EvaluatedMetamorphicNodeDelta {
    std::string target_name;
    glm::vec3 offset_delta         = glm::vec3(0.0f);
    glm::vec3 rotation_delta_deg   = glm::vec3(0.0f);
    glm::vec3 scale_factor         = glm::vec3(1.0f);
    bool break_symmetry            = false;
    bool promote_radial            = false;
    bool promote_chain             = false;
    bool promote_branching         = false;
    float radial_arc_delta_deg     = 0.0f;
    float radial_radius_delta      = 0.0f;
    float cage_noise_amp           = 0.0f;
    float csg_graft_weight         = 0.0f;
    float csg_smooth_k             = 0.12f;
    uint32_t branch_generations    = 0u;
    uint32_t seed                  = 1337u;
};

class MetamorphicCore {
private:
    std::string profile_name_ = "Metamorphic Profile";
    float mutation_phase_     = 0.0f;
    uint32_t global_seed_     = 1337u;
    std::vector<MetamorphicRule> rules_;

public:
    MetamorphicCore() = default;
    ~MetamorphicCore() = default;

    void set_profile_name(std::string_view p_name) { profile_name_ = std::string(p_name); }
    [[nodiscard]] std::string_view get_profile_name() const noexcept { return profile_name_; }

    void set_mutation_phase(float p_phase) noexcept { mutation_phase_ = std::clamp(p_phase, 0.0f, 1.0f); }
    [[nodiscard]] float get_mutation_phase() const noexcept { return mutation_phase_; }

    void set_global_seed(uint32_t p_seed) noexcept { global_seed_ = p_seed; }
    [[nodiscard]] uint32_t get_global_seed() const noexcept { return global_seed_; }

    void clear_rules() { rules_.clear(); }
    void add_rule(const MetamorphicRule &p_rule) { rules_.push_back(p_rule); }
    bool remove_rule(size_t p_index);
    [[nodiscard]] const std::vector<MetamorphicRule> &rules() const noexcept { return rules_; }
    [[nodiscard]] std::vector<MetamorphicRule> &rules_mut() noexcept { return rules_; }

    [[nodiscard]] bool breaks_bilateral_symmetry() const noexcept;

    [[nodiscard]] std::vector<EvaluatedMetamorphicNodeDelta> evaluate_deltas() const;

    /**
     * Non-destructively applies all active metamorphic rules at `mutation_phase_`
     * starting from `p_baseline_scaffold` into `r_target_scaffold`.
     */
    void apply_to_scaffold(
        FormScaffoldCore &r_target_scaffold,
        const FormScaffoldCore &p_baseline_scaffold
    ) const;

    // ========================================================================
    // Built-In Metamorphic Body-Horror Presets
    // ========================================================================

    /// Progressive unilateral hypertrophy & symmetry fracture (shoulder/arm/ribcage mutation).
    [[nodiscard]] static MetamorphicCore create_asymmetric_hypertrophy_preset();

    /// Cranial/thoracic radial bloom + tendril branching eruption.
    [[nodiscard]] static MetamorphicCore create_radial_bloom_preset();

    /// Deterministic sporadic mutation generator across biological symmetry & branching axes.
    [[nodiscard]] static MetamorphicCore create_sporadic_mutation_preset(uint32_t p_seed = 1337u);
};

} // namespace ideam::core
