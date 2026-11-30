#pragma once

/**
 * csg_spline_3d.h
 * Pure C++26 Hierarchical 3D Spline CSG Compiler & Postfix SDF Evaluator
 * (`ideam::core::CSGSplineTree3D<T>`) in `src/core/splines/`.
 *
 * Mirrors `csg_2d.h` (`CSGMath2D`) in 3D space while pairing directly with
 * `SDFMath<T>` (`src/core/geometry/sdf_math.h`) and `SplineCageVolume3D<T>`:
 *   - Supports all 4 standard Boolean operations (`UNION`, `INTERSECTION`,
 *     `DIFFERENCE`, `XOR`) plus C1-continuous `SMOOTH_UNION` and `SMOOTH_DIFFERENCE`
 *     for organic Andrew Loomis volume joins (shoulder-to-thorax, jaw-to-cranium).
 *   - Compiles an arbitrary SceneTree hierarchy of spline cages, swept 3D spline tubes,
 *     and closed `SurfaceQuadMesh3D` proxies into a flat, cache-friendly postfix
 *     bytecode buffer (`std::vector<CSGSplineOpPod>`) with zero heap allocations
 *     during `evaluate_sdf(p)` hot loops.
 *   - Provides 3D cell classification (`ClipClassification3D`: `FULLY_OUTSIDE`,
 *     `FULLY_INSIDE`, `STRADDLING_BOUNDARY`) and analytical central-difference
 *     gradients ready for Phase 3 Dual Contouring and Collider baking.
 */

#include "spline_3d.h"
#include "spline_cage_3d.h"
#include "../geometry/sdf_math.h"
#include "../surfaces/surface_common.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <utility>
#include <vector>

namespace ideam::core {

enum class CSGSplineOperation3D : uint8_t {
    UNION             = 0, ///< min(A, B)
    INTERSECTION      = 1, ///< max(A, B)
    DIFFERENCE        = 2, ///< max(A, -B)
    XOR               = 3, ///< max(min(A, B), -max(A, B))
    SMOOTH_UNION      = 4, ///< polynomial smin(A, B, k)
    SMOOTH_DIFFERENCE = 5  ///< polynomial smax(A, -B, k)
};

enum class CSGSplineLeafKind : uint8_t {
    SPLINE_CAGE        = 0,
    SWEPT_TUBE         = 1,
    SURFACE_MESH_PROXY = 2
};

enum class ClipClassification3D : uint8_t {
    FULLY_OUTSIDE       = 0,
    FULLY_INSIDE        = 1,
    STRADDLING_BOUNDARY = 2
};

enum class CSGSplineBytecodeKind : uint8_t {
    PUSH_LEAF  = 0,
    COMBINE_OP = 1
};

/**
 * Cache-friendly 16-byte postfix CSG instruction.
 */
struct alignas(16) CSGSplineOpPod {
    CSGSplineBytecodeKind kind = CSGSplineBytecodeKind::PUSH_LEAF;
    CSGSplineOperation3D op    = CSGSplineOperation3D::UNION;
    uint8_t invert_result      = 0u;
    uint8_t reserved           = 0u;
    uint32_t leaf_index        = 0u;
    float smooth_k             = 0.0f;
    float pad                  = 0.0f;
};
static_assert(sizeof(CSGSplineOpPod) == 16, "CSGSplineOpPod must be 16 bytes.");

template <FloatingPointScalar T = float>
struct CSGSplineTriangle {
    glm::vec<3, T> a{static_cast<T>(0)};
    glm::vec<3, T> b{static_cast<T>(0)};
    glm::vec<3, T> c{static_cast<T>(0)};
    glm::vec<3, T> normal{static_cast<T>(0), static_cast<T>(1), static_cast<T>(0)};
};

template <FloatingPointScalar T = float>
struct CSGSplineLeaf3D {
    using Vec3 = glm::vec<3, T>;
    using Mat4 = glm::mat<4, 4, T>;

    CSGSplineLeafKind kind = CSGSplineLeafKind::SPLINE_CAGE;
    Mat4 local_to_root     = Mat4(static_cast<T>(1));
    Mat4 root_to_local     = Mat4(static_cast<T>(1));
    Vec3 local_aabb_min{static_cast<T>(0)};
    Vec3 local_aabb_max{static_cast<T>(0)};
    Vec3 root_aabb_min{static_cast<T>(0)};
    Vec3 root_aabb_max{static_cast<T>(0)};
    T uniform_scale_approx = static_cast<T>(1);
    bool invert_volume     = false;

    // Pre-sampled geometric acceleration payload (in leaf-local coordinates)
    std::vector<CSGSplineTriangle<T>> triangles; ///< Used by SPLINE_CAGE & SURFACE_MESH_PROXY
    std::vector<Vec3> tube_points;               ///< Used by SWEPT_TUBE
    T tube_radius = static_cast<T>(0.15);

    [[nodiscard]] T evaluate_sdf_root(const Vec3 &p_root_pos) const noexcept;
};

/**
 * Recursive authoring descriptor passed into `CSGSplineTree3D::compile()`.
 */
template <FloatingPointScalar T = float>
struct CSGSplineNodeDesc {
    using Vec3 = glm::vec<3, T>;
    using Mat4 = glm::mat<4, 4, T>;

    CSGSplineOperation3D operation = CSGSplineOperation3D::UNION;
    T smooth_blend_radius          = static_cast<T>(0.08);
    bool enabled                   = true;
    bool invert_volume             = false;
    bool has_own_operand           = false;
    CSGSplineLeafKind leaf_kind    = CSGSplineLeafKind::SPLINE_CAGE;
    Mat4 local_to_root             = Mat4(static_cast<T>(1));

    SplineCageVolume3D<T> cage;
    Spline3D<T> tube_spline;
    T tube_radius                  = static_cast<T>(0.15);
    uint32_t sample_subdivisions   = 10u;
    SurfaceQuadMesh3D<T> mesh_proxy;

    std::vector<CSGSplineNodeDesc<T>> children;
};

template <FloatingPointScalar T = float>
class CSGSplineTree3D {
public:
    using Vec3 = glm::vec<3, T>;
    using Mat4 = glm::mat<4, 4, T>;

private:
    std::vector<CSGSplineLeaf3D<T>> leaves_;
    std::vector<CSGSplineOpPod> ops_;
    Vec3 root_aabb_min_{static_cast<T>(0)};
    Vec3 root_aabb_max_{static_cast<T>(0)};
    bool has_valid_bounds_ = false;

    uint32_t _add_leaf_from_desc(const CSGSplineNodeDesc<T> &p_desc);
    bool _compile_node(const CSGSplineNodeDesc<T> &p_desc);
    void _expand_root_bounds(const Vec3 &p_min, const Vec3 &p_max) noexcept;

public:
    CSGSplineTree3D() = default;
    ~CSGSplineTree3D() = default;

    void clear();

    /**
     * Compiles a recursive `CSGSplineNodeDesc` hierarchy into flat postfix bytecode.
     */
    bool compile(const CSGSplineNodeDesc<T> &p_root);

    [[nodiscard]] bool is_valid() const noexcept { return !ops_.empty() && !leaves_.empty(); }
    [[nodiscard]] size_t get_leaf_count() const noexcept { return leaves_.size(); }
    [[nodiscard]] size_t get_op_count() const noexcept { return ops_.size(); }
    [[nodiscard]] const std::vector<CSGSplineLeaf3D<T>> &leaves() const noexcept { return leaves_; }
    [[nodiscard]] const std::vector<CSGSplineOpPod> &ops() const noexcept { return ops_; }

    [[nodiscard]] bool has_bounds() const noexcept { return has_valid_bounds_; }
    [[nodiscard]] Vec3 get_bounds_min() const noexcept { return root_aabb_min_; }
    [[nodiscard]] Vec3 get_bounds_max() const noexcept { return root_aabb_max_; }

    // --- Fast Hot-Loop SDF Evaluation & Spatial Queries ---

    [[nodiscard]] T evaluate_sdf(const Vec3 &p_root_pos) const noexcept;

    [[nodiscard]] Vec3 evaluate_gradient(
        const Vec3 &p_root_pos,
        T p_epsilon = static_cast<T>(1e-3)
    ) const noexcept;

    [[nodiscard]] bool is_point_inside(const Vec3 &p_root_pos) const noexcept {
        return evaluate_sdf(p_root_pos) <= static_cast<T>(0);
    }

    /**
     * Classifies an axis-aligned 3D cell against the CSG field using Lipschitz bound `|grad(d)| <= 1`.
     */
    [[nodiscard]] ClipClassification3D classify_aabb(
        const Vec3 &p_box_min,
        const Vec3 &p_box_max
    ) const noexcept;

    /**
     * Extracts approximate intersection seam segments where two or more leaf volumes'
     * zero-level surfaces cross (useful for CSG gizmo visualization & seam debugging).
     */
    [[nodiscard]] std::vector<std::pair<Vec3, Vec3>> extract_intersection_seam_segments(
        uint32_t p_grid_res = 20u
    ) const;
};

} // namespace ideam::core
