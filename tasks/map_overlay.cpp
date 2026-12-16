#include <cstdio>

#include <opencv2/core.hpp>
#include <proj.h>

#include "display.hpp"
#include "lidar.hpp"

namespace {

const char *SJTSK =
    "+proj=krovak +ellps=bessel "
    "+towgs84=570.8,85.7,462.8,4.998,1.587,5.261,3.56 +type=crs";
const char *WGS84 = "+proj=longlat +ellps=WGS84 +datum=WGS84 +no_defs +type=crs";

}  // namespace

int main(int argc, char **argv) {
    const std::string file = data_file(argc, argv);
    const LidarBounds b = get_min_max(file);
    if (!require_bounds(b)) return 1;

    PJ_CONTEXT *ctx = proj_context_create();
    PJ *raw = proj_create_crs_to_crs(ctx, SJTSK, WGS84, nullptr);
    if (!raw) {
        std::fprintf(stderr, "proj_create_crs_to_crs failed\n");
        return 1;
    }
    PJ *P = proj_normalize_for_visualization(ctx, raw);
    proj_destroy(raw);

    const PJ_COORD sw = proj_trans(P, PJ_FWD, proj_coord(b.min_x, b.min_y, 0, 0));
    const PJ_COORD ne = proj_trans(P, PJ_FWD, proj_coord(b.max_x, b.max_y, 0, 0));
    std::printf("const southWest = [%.7f, %.7f];\n", sw.lp.phi, sw.lp.lam);
    std::printf("const northEast = [%.7f, %.7f];\n", ne.lp.phi, ne.lp.lam);

    proj_destroy(P);
    proj_context_destroy(ctx);

    // fill_image puts min_y (the south edge) in row 0, but Leaflet's ImageOverlay
    // draws row 0 along the north edge of the bounds, so the overlay is flipped.
    cv::Mat overlay;
    cv::flip(fill_image(file, b), overlay, 0);
    save_result(GIS_PROGRAM, "heightmap_north_up", overlay);
    return 0;
}
