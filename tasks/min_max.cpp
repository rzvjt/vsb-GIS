#include "lidar.hpp"

int main(int argc, char **argv) {
    const LidarBounds b = get_min_max(data_file(argc, argv));
    print_bounds(b);
    return 0;
}
