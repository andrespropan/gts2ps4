#pragma once
#include "graphics.h"
#include "../../src/vehicle.hpp"
#include <vector>

class Software3D {
public:
    struct Vec3 { float x, y, z; };
    struct ScreenVertex { float x, y, z; };
    Software3D(int width = 960, int height = 540);
    void Render(Scene2D& target, const gts2::Telemetry& telemetry, int cameraMode = 0);
private:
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
    void boxTilted(Scene2D& target, Vec3 center, Vec3 size, Color color, float pitch, float roll);
    void cylinderX(Scene2D& target, Vec3 center, float radius, float halfWidth, Color sideColor, Color capColor, float rotation = 0.0f);
    void wheel(Scene2D& target, float x, float y, float z, float rotation);
    void boxRotated(Scene2D& target, Vec3 center, Vec3 size, Color color, float yaw, float pivotZ);
    Vec3 rotateTrailer(Vec3 point, float yaw, float pivotZ) const;
    void quad(Scene2D& target, Vec3 a, Vec3 b, Vec3 c, Vec3 d, Color color);
};
