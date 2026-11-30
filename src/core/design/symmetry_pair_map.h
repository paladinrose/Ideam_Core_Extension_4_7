#pragma once

/**
 * symmetry_pair_map.h
 * Biological Symmetry Pair Resolution & Right-Handed Mirror Math (`ideam::core`)
 * in `src/core/design/`.
 *
 * Pure C++26 core utility powering bilateral / radial / chain / branching scaffold
 * metadata and left-right lockstep mirroring across `FormScaffoldCore`,
 * `CharacterHierarchySynchronizer`, and `CharacterScaffoldGizmo`.
 *
 * Invariant: All mirroring operations preserve right-handedness (`det(R) > 0`,
 * strictly positive scale) by negating the mirror-axis translation component and
 * the two Euler rotations orthogonal to the mirror axis, avoiding inverted
 * normals, colliders, or skeletal bone matrices.
 */

#include <glm/glm.hpp>

#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ideam::core {

enum class SymmetryAxis : uint8_t {
    SYM_AXIS_X = 0, ///< Mirror across YZ plane (negates X; standard bilateral left/right)
    SYM_AXIS_Y = 1, ///< Mirror across XZ plane (negates Y; dorsal/ventral)
    SYM_AXIS_Z = 2  ///< Mirror across XY plane (negates Z; anterior/posterior)
};

enum class ScaffoldContainerRole : uint8_t {
    CONTAINER_ROLE_NONE        = 0,
    CONTAINER_ROLE_SYMMETRICAL = 1, ///< Managed `SymmetricalContainer3D` bilateral/radial root
    CONTAINER_ROLE_RADIAL      = 2, ///< Managed `RadialContainer3D` (e.g. hand finger fan, eye cluster)
    CONTAINER_ROLE_CHAIN       = 3, ///< Managed `ChainContainer3D` (e.g. spine, neck, tail)
    CONTAINER_ROLE_BRANCHING   = 4  ///< Managed `BranchingContainer3D` (e.g. antlers, tendrils)
};

[[nodiscard]] inline glm::vec3 mirror_vec3(const glm::vec3 &p_v, SymmetryAxis p_axis) noexcept {
    glm::vec3 out = p_v;
    if (p_axis == SymmetryAxis::SYM_AXIS_X)      out.x = -out.x;
    else if (p_axis == SymmetryAxis::SYM_AXIS_Y) out.y = -out.y;
    else if (p_axis == SymmetryAxis::SYM_AXIS_Z) out.z = -out.z;
    return out;
}

[[nodiscard]] inline glm::vec3 clamp_to_symmetry_plane(const glm::vec3 &p_v, SymmetryAxis p_axis) noexcept {
    glm::vec3 out = p_v;
    if (p_axis == SymmetryAxis::SYM_AXIS_X)      out.x = 0.0f;
    else if (p_axis == SymmetryAxis::SYM_AXIS_Y) out.y = 0.0f;
    else if (p_axis == SymmetryAxis::SYM_AXIS_Z) out.z = 0.0f;
    return out;
}

[[nodiscard]] inline glm::vec3 mirror_euler_deg(const glm::vec3 &p_deg, SymmetryAxis p_axis) noexcept {
    glm::vec3 out = p_deg;
    if (p_axis == SymmetryAxis::SYM_AXIS_X) {
        out.y = -out.y;
        out.z = -out.z;
    } else if (p_axis == SymmetryAxis::SYM_AXIS_Y) {
        out.x = -out.x;
        out.z = -out.z;
    } else if (p_axis == SymmetryAxis::SYM_AXIS_Z) {
        out.x = -out.x;
        out.y = -out.y;
    }
    return out;
}

/**
 * Infers the mirrored partner name for standard anatomical left/right naming conventions:
 *   - `_L` <-> `_R`
 *   - `.L` <-> `.R`
 *   - `Left_` <-> `Right_`
 *   - `_Left` <-> `_Right`
 * Returns an empty string if `p_name` has no bilateral side marker (midline node).
 */
[[nodiscard]] inline std::string infer_mirror_partner_name(std::string_view p_name) {
    if (p_name.size() >= 2u) {
        const std::string_view tail2 = p_name.substr(p_name.size() - 2u);
        if (tail2 == "_L") return std::string(p_name.substr(0u, p_name.size() - 2u)) + "_R";
        if (tail2 == "_R") return std::string(p_name.substr(0u, p_name.size() - 2u)) + "_L";
        if (tail2 == ".L") return std::string(p_name.substr(0u, p_name.size() - 2u)) + ".R";
        if (tail2 == ".R") return std::string(p_name.substr(0u, p_name.size() - 2u)) + ".L";
    }
    if (p_name.size() >= 5u && p_name.substr(0u, 5u) == "Left_") {
        return std::string("Right_") + std::string(p_name.substr(5u));
    }
    if (p_name.size() >= 6u && p_name.substr(0u, 6u) == "Right_") {
        return std::string("Left_") + std::string(p_name.substr(6u));
    }
    if (p_name.size() >= 5u && p_name.substr(p_name.size() - 5u) == "_Left") {
        return std::string(p_name.substr(0u, p_name.size() - 5u)) + "_Right";
    }
    if (p_name.size() >= 6u && p_name.substr(p_name.size() - 6u) == "_Right") {
        return std::string(p_name.substr(0u, p_name.size() - 6u)) + "_Left";
    }
    // Also handle mid-string `_L_` <-> `_R_` (e.g., `Front_L_Leg` <-> `Front_R_Leg`)
    if (const size_t pos = p_name.find("_L_"); pos != std::string_view::npos) {
        std::string out(p_name);
        out.replace(pos, 3u, "_R_");
        return out;
    }
    if (const size_t pos = p_name.find("_R_"); pos != std::string_view::npos) {
        std::string out(p_name);
        out.replace(pos, 3u, "_L_");
        return out;
    }
    return {};
}

[[nodiscard]] inline bool is_right_side_name(std::string_view p_name) noexcept {
    if (p_name.size() >= 2u) {
        const std::string_view tail2 = p_name.substr(p_name.size() - 2u);
        if (tail2 == "_R" || tail2 == ".R") return true;
    }
    if (p_name.size() >= 6u && p_name.substr(0u, 6u) == "Right_") return true;
    if (p_name.size() >= 6u && p_name.substr(p_name.size() - 6u) == "_Right") return true;
    if (p_name.find("_R_") != std::string_view::npos) return true;
    return false;
}

class SymmetryPairMap {
public:
    static constexpr uint32_t INVALID_ID = 0xFFFFFFFFu;

private:
    std::unordered_map<uint32_t, uint32_t> pairs_;

public:
    void clear() noexcept { pairs_.clear(); }

    void bind_pair(uint32_t p_a, uint32_t p_b) {
        if (p_a == INVALID_ID || p_b == INVALID_ID || p_a == p_b) return;
        unbind(p_a);
        unbind(p_b);
        pairs_[p_a] = p_b;
        pairs_[p_b] = p_a;
    }

    void unbind(uint32_t p_id) {
        if (auto it = pairs_.find(p_id); it != pairs_.end()) {
            const uint32_t other = it->second;
            pairs_.erase(it);
            pairs_.erase(other);
        }
    }

    [[nodiscard]] uint32_t get_partner(uint32_t p_id) const noexcept {
        if (auto it = pairs_.find(p_id); it != pairs_.end()) {
            return it->second;
        }
        return INVALID_ID;
    }

    [[nodiscard]] bool is_paired(uint32_t p_id) const noexcept {
        return pairs_.contains(p_id);
    }

    [[nodiscard]] size_t pair_count() const noexcept {
        return pairs_.size() / 2u;
    }
};

} // namespace ideam::core
