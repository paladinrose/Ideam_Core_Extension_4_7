#pragma once

/**
 * subdivision_surface_3d.h
 * Pure C++26 Catmull-Clark Quad Subdivision Engine (`ideam::core::SubdivisionSurface3D<T>`)
 * with semi-sharp edge crease weights (`src/core/surfaces/`).
 *
 * Operates directly on any `SurfaceQuadMesh3D<T>`—whether emitted from `SplineCageVolume3D`,
 * `SurfaceNetwork3D`, `LoftSurface3D`, `RevolveSurface3D`, `BirailSweepSurface3D`,
 * `DualContouring3D`, or `IdeamTiles` quad layouts—smoothing coarse cages into C2
 * organic surfaces while preserving sharp boundaries and tagged crease edges.
 */

#include "surface_common.h"

#include <cstdint>
#include <unordered_map>

namespace ideam::core {

template <FloatingPointScalar T = float>
class SubdivisionSurface3D {
public:
    using Vec2 = glm::vec<2, T>;
    using Vec3 = glm::vec<3, T>;

    /**
     * Performs `p_iterations` (1..3) of Catmull-Clark quad subdivision on `p_input`.
     * Boundary edges and edges listed in `p_crease_weights` (`edge_key -> sharpness in [0, 1]`)
     * use boundary/crease rules so crisp Loomis planar breaks and tiled borders stay sharp.
     */
    [[nodiscard]] static SurfaceQuadMesh3D<T> subdivide_catmull_clark(
        const SurfaceQuadMesh3D<T> &p_input,
        uint32_t p_iterations = 1u,
        bool p_recompute_normals = true,
        const std::unordered_map<uint64_t, T> *p_crease_weights = nullptr
    );

    [[nodiscard]] static constexpr uint64_t make_edge_key(uint32_t p_a, uint32_t p_b) noexcept {
        const uint32_t lo = (p_a < p_b) ? p_a : p_b;
        const uint32_t hi = (p_a < p_b) ? p_b : p_a;
        return (static_cast<uint64_t>(lo) << 32u) | static_cast<uint64_t>(hi);
    }

private:
    [[nodiscard]] static SurfaceQuadMesh3D<T> _subdivide_once(
        const SurfaceQuadMesh3D<T> &p_in,
        const std::unordered_map<uint64_t, T> *p_crease_weights
    );
};

} // namespace ideam::core
