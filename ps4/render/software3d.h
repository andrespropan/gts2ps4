#pragma once
#include "graphics.h"
#include "../../../src/vehicle.hpp"
#include <vector>

class Software3D {
public:
    Software3D(int width = 960, int height = 540);
    void Render(Scene2D& target, const gts2::Telemetry& telemetry);
private:
    struct Vec3 { float x, y, z; };
    struct ScreenVertex { float x, y, z; };
    int width_;
    int height_;
    std::vector<float> depth_;
    Vec3 camera_;
    Vec3 forward_;
    Vec3 right_;
    Vec3 up_;
    ScreenVertex project(Vec3 p) const;
    void triangle(Scene2D& target, Vec3 a, Vec3 b, Vec3 c, Color color);
    void box(Scene2D& target, Vec3 center, Vec3 size, Color color);
    void quad(Scene2D& target, Vec3 a, Vec3 b, Vec3 c, Vec3 d, Color color);
};
