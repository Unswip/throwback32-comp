#include <array>

struct SensorConfig {
    int rotation_deg = 90;
    bool swap_xy = true;
    bool invert_x = false;
    bool invert_y = false;
    bool invert_z = false;
    std::array<float, 3> bias{0.0f, 0.0f, 0.0f};
};

inline std::array<float, 3> remap_gyro(float x, float y, float z, const SensorConfig& cfg) {
    float rx = x - cfg.bias[0];
    float ry = y - cfg.bias[1];
    float rz = z - cfg.bias[2];

    float ox = rx, oy = ry;
    switch (cfg.rotation_deg) {
        case 90:  ox = -ry; oy = rx;  break;
        case 180: ox = -rx; oy = -ry; break;
        case 270: ox = ry;  oy = -rx; break;
        default:  ox = rx;  oy = ry;  break;
    }
    if (cfg.swap_xy) {
        float tmp = ox; ox = oy; oy = tmp;
    }
    if (cfg.invert_x) ox = -ox;
    if (cfg.invert_y) oy = -oy;
    float oz = cfg.invert_z ? -rz : rz;
    return {ox, oy, oz};
}
