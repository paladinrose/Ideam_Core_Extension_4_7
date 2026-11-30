#pragma once

/**
 * loomis_ideal_male_builder.h
 * Flagship 8-Head Andrew Loomis Ideal Male BodyPlan Builder (`ideam::core::LoomisIdealMaleBuilder`)
 * in `src/core/characters/`.
 *
 * Composes the full Phases 1-7 palette into a single, production-ready flagship preset
 * without modifying any existing legacy presets (`NORMAL_7_5H`, `CHILD_5H`, etc.):
 *   - 8-head (`1.80 m`) live `ProportionRulerGraph` canon (`IDEALISTIC_8H`)
 *   - Sculptural `PRIMITIVE_SPLINE_CAGE` volumes for Thorax, UpperArm_L/R, and Thigh_L/R
 *   - Bilateral `SYM_AXIS_X` symmetry pairing across all `_L`/`_R` limbs & clavicles
 *   - `CONTAINER_ROLE_CHAIN` spine/abdomen and `CONTAINER_ROLE_RADIAL` hand finger-fan sockets
 *   - Physiological `SocketPod` angular joint limits for Skeleton3D & ragdoll colliders
 *   - 14 bounded anatomical parameters, coupling rules, landmarks, bridges, and 5-digit features
 *   - Companion Resident Evil G-Stage progressive metamorphic body-horror preset
 */

#include "character_layered_stack.h"
#include "../design/metamorphic_core.h"

namespace ideam::core {

class LoomisIdealMaleBuilder {
public:
    /// Builds the flagship 8-head Ideal Male `FormScaffoldCore` (default `head_height = 0.225 m` -> `1.80 m` stature).
    [[nodiscard]] static FormScaffoldCore create_ideal_male_8h_scaffold(float p_head_height_m = 0.225f);

    /// Builds the complete `Loomis_Ideal_Male_8H` `BodyPlanCore` with bounds, couplings, landmarks, bridges, and features.
    [[nodiscard]] static BodyPlanCore create_ideal_male_8h_body_plan(float p_head_height_m = 0.225f);

    /// Builds a 3-stage Resident Evil G-Stage `MetamorphicCore` mutation profile tailored to `Loomis_Ideal_Male_8H`.
    [[nodiscard]] static MetamorphicCore create_resident_evil_g_stage_mutation_preset();
};

} // namespace ideam::core
