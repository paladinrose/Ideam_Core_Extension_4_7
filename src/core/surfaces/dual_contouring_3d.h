#pragma once

/**
 * dual_contouring_3d.h
 * Pure C++26 All-Quad Dual Contouring / Surface Nets Iso-Surface Mesher
 * (`ideam::core::DualContouring3D<T>`) in `src/core/surfaces/`.
 *
 * Compiles any `CSGSplineTree3D<T>` (or arbitrary SDF callback) into a watertight,
 * all-quad `SurfaceQuadMesh3D<T>`:
 *   - Evaluates the compiled postfix SDF tree across an adaptive grid scaled by
 *     `lod_level` (0..3), skipping empty exterior/interior cells.
 *   - Places one dual vertex per sign-change cell via Hermite edge-crossing averaging
 *     refined by 2 gradient-descent Newton steps onto the exact zero level-set,
 *     preserving both smooth organic Loomis fillets and crisp CSG cuts.
 *   - Emits oriented quads across every sign-change grid edge with analytical
 *     SDF-gradient normals and triplanar UVs.
 */

#include "surface_common.h"
#include "../splines/csg_spline_3d.h"

#include <glm/glm.hpp>

#include <cstdint>

namespace ideam::core {

template <FloatingPointScalar T = float>
class DualContouring3D {
public:
    using Vec3 = glm::vec<3, T>;

    /**
     * Extracts an all-quad watertight `SurfaceQuadMesh3D<T>` from a compiled `CSGSplineTree3D<T>`.
     * `p_base_resolution` is the voxel count along the longest AABB axis at LOD 0 (e.g. 24..48).
     */
    [[nodiscard]] static SurfaceQuadMesh3D<T> polygonize_csg_tree(
        const CSGSplineTree3D<T> &p_tree,
        uint32_t p_base_resolution = 24u,
        uint8_t p_lod_level = 0u,
        uint32_t p_patch_id = 0u
    );
};

} // namespace ideam::core
