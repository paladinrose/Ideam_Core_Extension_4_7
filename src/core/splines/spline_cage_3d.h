#pragma once

/**
 * spline_cage_3d.h
 * Pure C++26 Multi-Spline Volumetric Cage Engine (`ideam::core::SplineCageVolume3D<T>`)
 * in `src/core/splines/`.
 *
 * Defines a closed, sculptural 3D volume from two orthogonal families of `Spline3D<T>` curves:
 *   - Meridian splines (2..N, default 4): longitudinal profiles running from south pole (`v = 0`)
 *     to north pole (`v = 1`) around azimuth `u in [0, 1)`.
 *   - Latitude rib splines (0..K, default 1..2): closed (`wrap = true`) cross-section loops at
 *     parametric heights `v_k in (0, 1)`.
 *
 * Features:
 *   - Automatic coincident-vertex pinning (`rebuild_junction_pins`) at poles and meridian-rib
 *     intersections so dragging a control point moves all intersecting splines atomically.
 *   - Optional bilateral X-axis symmetry (`bilateral_symmetry_`) mirroring edits across `X = 0`.
 *   - Gordon-style transfinite surface evaluation (`sample_position(u, v)`, `sample_frame(u, v)`)
 *     passing smoothly through every meridian and latitude rib, compatible with `IdeamSurfaces`
 *     (`SurfaceFrame3DPOD<T>`, `SurfaceQuadMesh3D<T>`) and `IdeamCharacters` Layers 2-4.
 *   - Analytic-to-cage fitting (`setup_from_surface_sampler`, `setup_ellipsoid_cage`) so any
 *     Loomis `FormScaffoldCore` primitive can be promoted into a live editable spline cage.
 */

#include "spline_3d.h"
#include "../surfaces/surface_common.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <functional>
#include <vector>

namespace ideam::core {

enum class CageSplineFamily : uint8_t {
    MERIDIAN = 0,
    LATITUDE = 1
};

struct CageSplinePointRef {
    CageSplineFamily family = CageSplineFamily::MERIDIAN;
    uint32_t spline_index   = 0u;
    uint32_t point_index    = 0u;

    [[nodiscard]] constexpr bool operator==(const CageSplinePointRef &p_other) const noexcept {
        return family == p_other.family &&
               spline_index == p_other.spline_index &&
               point_index == p_other.point_index;
    }
};

struct CageJunctionPin {
    std::vector<CageSplinePointRef> members;
};

template <FloatingPointScalar T = float>
class SplineCageVolume3D {
public:
    using Vec3  = glm::vec<3, T>;
    using Frame = SurfaceFrame3DPOD<T>;

private:
    std::vector<Spline3D<T>> meridians_;
    std::vector<Spline3D<T>> latitudes_;
    std::vector<T> latitude_v_params_;
    std::vector<CageJunctionPin> junction_pins_;
    bool bilateral_symmetry_ = true;

    [[nodiscard]] Vec3 _eval_meridian_loft(T p_u, T p_v) const;
    void _apply_pin_group(const CageSplinePointRef &p_ref, const Vec3 &p_pos);
    [[nodiscard]] bool _find_mirror_partner(
        const CageSplinePointRef &p_ref,
        const Vec3 &p_before_pos,
        CageSplinePointRef &r_partner
    ) const noexcept;

public:
    SplineCageVolume3D() = default;
    ~SplineCageVolume3D() = default;

    void clear();

    [[nodiscard]] bool is_valid() const noexcept { return meridians_.size() >= 2u; }

    void set_bilateral_symmetry(bool p_enable) noexcept { bilateral_symmetry_ = p_enable; }
    [[nodiscard]] bool get_bilateral_symmetry() const noexcept { return bilateral_symmetry_; }

    [[nodiscard]] const std::vector<Spline3D<T>> &meridians() const noexcept { return meridians_; }
    [[nodiscard]] std::vector<Spline3D<T>> &meridians_mut() noexcept { return meridians_; }

    [[nodiscard]] const std::vector<Spline3D<T>> &latitudes() const noexcept { return latitudes_; }
    [[nodiscard]] std::vector<Spline3D<T>> &latitudes_mut() noexcept { return latitudes_; }

    [[nodiscard]] const std::vector<T> &latitude_v_params() const noexcept { return latitude_v_params_; }
    [[nodiscard]] std::vector<T> &latitude_v_params_mut() noexcept { return latitude_v_params_; }

    [[nodiscard]] const std::vector<CageJunctionPin> &junction_pins() const noexcept { return junction_pins_; }

    uint32_t add_meridian(const Spline3D<T> &p_spline);
    uint32_t add_latitude(const Spline3D<T> &p_spline, T p_v_param);

    /**
     * Scans all meridian and latitude control points and groups points within `p_tolerance`
     * into shared `CageJunctionPin` records (north pole, south pole, meridian-rib intersections).
     */
    void rebuild_junction_pins(T p_tolerance = static_cast<T>(1e-3));

    /**
     * Returns true if `p_ref` is the canonical owner of its pin group (or is unpinned).
     * Gizmos use this to avoid emitting overlapping handles at shared poles and intersections.
     */
    [[nodiscard]] bool is_canonical_point(const CageSplinePointRef &p_ref) const noexcept;

    /**
     * Moves `p_ref` to `p_new_pos`, updates all pinned mates atomically, and (if
     * `p_apply_symmetry && bilateral_symmetry_`) mirrors across X = 0 to the symmetric partner.
     */
    void propagate_point_edit(
        const CageSplinePointRef &p_ref,
        const Vec3 &p_new_pos,
        bool p_apply_symmetry = true
    );

    // --- Parametric Surface Evaluation & Quad-Mesh Tessellation ---

    [[nodiscard]] Vec3 sample_position(T p_u, T p_v) const;

    [[nodiscard]] Frame sample_frame(
        T p_u,
        T p_v,
        uint32_t p_patch_id = 0u
    ) const;

    [[nodiscard]] SurfaceQuadMesh3D<T> tessellate_quad_mesh(
        uint32_t p_u_subdivs = 16u,
        uint32_t p_v_subdivs = 12u,
        uint32_t p_patch_id = 0u
    ) const;

    // --- Preset & Analytic-Surface Cage Builders ---

    void setup_ellipsoid_cage(
        const Vec3 &p_half_extents,
        T p_egg_taper = static_cast<T>(0),
        uint32_t p_meridians = 4u,
        uint32_t p_latitudes = 1u
    );

    void setup_from_surface_sampler(
        const std::function<Vec3(T p_u, T p_v)> &p_sampler,
        uint32_t p_meridians = 4u,
        uint32_t p_latitudes = 1u,
        uint32_t p_meridian_points = 5u
    );
};

} // namespace ideam::core
