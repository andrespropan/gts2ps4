#include "software3d.h"
#include <algorithm>
#include <cmath>

namespace {
float dot3(Software3D::Vec3 a, Software3D::Vec3 b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
Software3D::Vec3 sub3(Software3D::Vec3 a, Software3D::Vec3 b) {
    return {a.x-b.x, a.y-b.y, a.z-b.z};
}
Software3D::Vec3 cross3(Software3D::Vec3 a, Software3D::Vec3 b) {
    return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}
Software3D::Vec3 normalize3(Software3D::Vec3 v) {
    const float n = std::sqrt(dot3(v,v));
    if (n < 0.0001f) return {0,0,1};
    return {v.x/n,v.y/n,v.z/n};
}
float edge(float ax,float ay,float bx,float by,float px,float py) {
    return (px-ax)*(by-ay)-(py-ay)*(bx-ax);
}
}

Software3D::Software3D(int width, int height)
    : width_(width), height_(height), depth_(static_cast<size_t>(width)*height, 1.0e9f) {
    camera_ = {5.5f, 7.0f, -18.0f};
    forward_ = normalize3(sub3({0.0f,1.7f,1.0f},camera_));
    right_ = normalize3(cross3(forward_,{0.0f,1.0f,0.0f}));
    up_ = normalize3(cross3(right_,forward_));
}

Software3D::ScreenVertex Software3D::project(Vec3 p) const {
    const Vec3 rel = sub3(p,camera_);
    const float cx = dot3(rel,right_);
    const float cy = dot3(rel,up_);
    const float cz = dot3(rel,forward_);
    if (cz <= 0.15f) return {-10000.0f,-10000.0f,-1.0f};
    const float focal = static_cast<float>(height_)*0.92f;
    return {width_*0.5f + cx*focal/cz, height_*0.52f - cy*focal/cz, cz};
}

void Software3D::triangle(Scene2D& target, Vec3 a, Vec3 b, Vec3 c, Color color) {
    const ScreenVertex p0=project(a), p1=project(b), p2=project(c);
    if (p0.z<=0 || p1.z<=0 || p2.z<=0) return;
    const float area=edge(p0.x,p0.y,p1.x,p1.y,p2.x,p2.y);
    if (std::abs(area)<0.001f) return;
    const int minX=std::max(0,static_cast<int>(std::floor(std::min(p0.x,std::min(p1.x,p2.x)))));
    const int maxX=std::min(width_-1,static_cast<int>(std::ceil(std::max(p0.x,std::max(p1.x,p2.x)))));
    const int minY=std::max(0,static_cast<int>(std::floor(std::min(p0.y,std::min(p1.y,p2.y)))));
    const int maxY=std::min(height_-1,static_cast<int>(std::ceil(std::max(p0.y,std::max(p1.y,p2.y)))));
    for(int y=minY;y<=maxY;++y) {
        for(int x=minX;x<=maxX;++x) {
            const float px=x+0.5f, py=y+0.5f;
            const float w0=edge(p1.x,p1.y,p2.x,p2.y,px,py)/area;
            const float w1=edge(p2.x,p2.y,p0.x,p0.y,px,py)/area;
            const float w2=1.0f-w0-w1;
            if(w0<0 || w1<0 || w2<0) continue;
            const float z=w0*p0.z+w1*p1.z+w2*p2.z;
            const size_t index=static_cast<size_t>(y)*width_+x;
            if(z>=depth_[index]) continue;
            depth_[index]=z;
            target.DrawRectangle(x*2,y*2,2,2,color);
        }
    }
}

void Software3D::quad(Scene2D& target, Vec3 a, Vec3 b, Vec3 c, Vec3 d, Color color) {
    triangle(target,a,b,c,color);
    triangle(target,a,c,d,color);
}

void Software3D::box(Scene2D& target, Vec3 center, Vec3 size, Color color) {
    const float x=size.x*0.5f,y=size.y*0.5f,z=size.z*0.5f;
    Vec3 v[8]={
        {center.x-x,center.y-y,center.z-z},{center.x+x,center.y-y,center.z-z},
        {center.x+x,center.y+y,center.z-z},{center.x-x,center.y+y,center.z-z},
        {center.x-x,center.y-y,center.z+z},{center.x+x,center.y-y,center.z+z},
        {center.x+x,center.y+y,center.z+z},{center.x-x,center.y+y,center.z+z}
    };
    const Color shade[6]={
        {color.r,color.g,color.b},
        {static_cast<unsigned char>(color.r*0.72f),static_cast<unsigned char>(color.g*0.72f),static_cast<unsigned char>(color.b*0.72f)},
        {static_cast<unsigned char>(color.r*0.84f),static_cast<unsigned char>(color.g*0.84f),static_cast<unsigned char>(color.b*0.84f)},
        {static_cast<unsigned char>(color.r*0.55f),static_cast<unsigned char>(color.g*0.55f),static_cast<unsigned char>(color.b*0.55f)},
        {static_cast<unsigned char>(color.r*0.9f),static_cast<unsigned char>(color.g*0.9f),static_cast<unsigned char>(color.b*0.9f)},
        {static_cast<unsigned char>(color.r*0.62f),static_cast<unsigned char>(color.g*0.62f),static_cast<unsigned char>(color.b*0.62f)}
    };
    const int faces[6][4]={{0,1,2,3},{4,7,6,5},{0,4,5,1},{3,2,6,7},{0,3,7,4},{1,5,6,2}};
    for(int f=0;f<6;++f)
        quad(target,v[faces[f][0]],v[faces[f][1]],v[faces[f][2]],v[faces[f][3]],shade[f]);
}

void Software3D::cylinderX(Scene2D& target, Vec3 center, float radius, float halfWidth, Color sideColor, Color capColor) {
    const int segments = 16;
    Vec3 left[segments], right[segments];
    for (int i=0;i<segments;++i) {
        const float angle = static_cast<float>(i) * 6.28318530718f / segments;
        const float y = std::cos(angle) * radius;
        const float z = std::sin(angle) * radius;
        left[i] = {center.x-halfWidth, center.y+y, center.z+z};
        right[i] = {center.x+halfWidth, center.y+y, center.z+z};
    }
    for (int i=0;i<segments;++i) {
        const int n=(i+1)%segments;
        quad(target,left[i],right[i],right[n],left[n],sideColor);
        triangle(target,{center.x-halfWidth,center.y,center.z},left[n],left[i],capColor);
        triangle(target,{center.x+halfWidth,center.y,center.z},right[i],right[n],capColor);
    }
}

void Software3D::Render(Scene2D& target, const gts2::Telemetry& telemetry) {
    std::fill(depth_.begin(),depth_.end(),1.0e9f);
    target.DrawRectangle(0,0,width_*2,height_*2,{112,174,218});
    const float c=static_cast<float>(std::cos(telemetry.yaw));
    const float s=static_cast<float>(std::sin(telemetry.yaw));
    const auto roadPoint=[&](float x,float y,float z) -> Vec3 {
        const float dx=x-static_cast<float>(telemetry.x);
        const float dz=z-static_cast<float>(telemetry.z);
        return {c*dx-s*dz,y,s*dx+c*dz};
    };

    // A static proving road is transformed around the moving truck, so it scrolls and turns with telemetry.
    const float nearZ=static_cast<float>(telemetry.z)-40.0f;
    const float farZ=static_cast<float>(telemetry.z)+180.0f;
    quad(target,roadPoint(-90.0f,-0.05f,nearZ),roadPoint(90.0f,-0.05f,nearZ),
         roadPoint(90.0f,-0.05f,farZ),roadPoint(-90.0f,-0.05f,farZ),{74,119,70});
    quad(target,roadPoint(-7.0f,0.0f,nearZ),roadPoint(7.0f,0.0f,nearZ),
         roadPoint(7.0f,0.0f,farZ),roadPoint(-7.0f,0.0f,farZ),{55,59,64});
    const int firstStripe=static_cast<int>(std::floor((telemetry.z-24.0)/12.0))*12;
    for(int z=firstStripe;z<telemetry.z+130.0;z+=12) {
        quad(target,roadPoint(-0.12f,0.025f,static_cast<float>(z)),
             roadPoint(0.12f,0.025f,static_cast<float>(z)),
             roadPoint(0.12f,0.025f,static_cast<float>(z+6)),
             roadPoint(-0.12f,0.025f,static_cast<float>(z+6)),{232,222,170});
    }
    const int firstBarrier=static_cast<int>(std::floor((telemetry.z-30.0)/18.0))*18;
    for(int z=firstBarrier;z<telemetry.z+120.0;z+=18) {
        box(target,roadPoint(-7.8f,0.35f,static_cast<float>(z)),{0.45f,0.7f,0.45f},{185,190,195});
        box(target,roadPoint(7.8f,0.35f,static_cast<float>(z)),{0.45f,0.7f,0.45f},{185,190,195});
    }

    // Reconstructed generic 6x4 tractor with a box trailer; all dimensions are approximate.
    box(target,{0.0f,1.25f,-3.4f},{2.05f,0.55f,8.2f},{42,49,57}); // chassis
    box(target,{0.0f,2.75f,-6.1f},{2.55f,3.35f,7.2f},{188,193,199}); // trailer
    box(target,{0.0f,1.05f,0.25f},{2.35f,0.65f,4.0f},{45,53,62}); // tractor frame
    box(target,{0.0f,2.25f,2.45f},{2.55f,2.45f,2.8f},{184,42,38}); // cab
    box(target,{0.0f,3.58f,2.5f},{2.45f,0.22f,2.55f},{155,32,31}); // roof
    box(target,{0.0f,2.55f,3.88f},{1.95f,1.0f,0.08f},{94,157,183}); // windshield
    box(target,{-1.29f,1.55f,3.45f},{0.12f,0.28f,0.18f},{235,220,170});
    box(target,{1.29f,1.55f,3.45f},{0.12f,0.28f,0.18f},{235,220,170});
    // Cab glazing, grille, bumper, mirrors, steps and trailer reinforcement.
    box(target,{-1.22f,2.62f,2.62f},{0.07f,0.92f,1.35f},{75,125,151});
    box(target,{1.22f,2.62f,2.62f},{0.07f,0.92f,1.35f},{75,125,151});
    box(target,{0.0f,1.82f,3.90f},{1.55f,0.48f,0.12f},{65,70,75});
    box(target,{0.0f,1.52f,3.98f},{2.45f,0.22f,0.35f},{110,116,122});
    box(target,{-0.82f,2.05f,4.00f},{0.38f,0.22f,0.12f},{238,220,155});
    box(target,{0.82f,2.05f,4.00f},{0.38f,0.22f,0.12f},{238,220,155});
    box(target,{-1.48f,2.85f,3.15f},{0.42f,0.08f,0.72f},{45,48,52});
    box(target,{1.48f,2.85f,3.15f},{0.42f,0.08f,0.72f},{45,48,52});
    box(target,{-1.60f,2.82f,3.42f},{0.08f,0.62f,0.08f},{55,58,62});
    box(target,{1.60f,2.82f,3.42f},{0.08f,0.62f,0.08f},{55,58,62});
    box(target,{-1.16f,1.12f,2.85f},{0.12f,0.18f,0.72f},{125,130,135});
    box(target,{1.16f,1.12f,2.85f},{0.12f,0.18f,0.72f},{125,130,135});
    box(target,{-1.16f,2.05f,1.55f},{0.16f,1.55f,0.16f},{65,68,72});
    for(int rib=0;rib<9;++rib) {
        const float y=1.35f+static_cast<float>(rib)*0.34f;
        box(target,{0.0f,y,-9.72f},{2.42f,0.035f,0.035f},{145,150,155});
    }
    box(target,{-0.62f,2.75f,-9.78f},{0.045f,2.75f,0.06f},{105,110,115});
    box(target,{0.62f,2.75f,-9.78f},{0.045f,2.75f,0.06f},{105,110,115});

    // Five axles with round tyres, metal rims and central hubs.
    const float axleZ[5]={-8.5f,-5.6f,-0.2f,1.5f,2.9f};
    for(int axle=0;axle<5;++axle) {
        for(int side=-1;side<=1;side+=2) {
            const float x=side*1.43f;
            const Vec3 wheelCenter={x,0.62f,axleZ[axle]};
            cylinderX(target,wheelCenter,0.53f,0.24f,{22,24,27},{18,20,23});
            const Vec3 rimCenter={x+side*0.205f,0.62f,axleZ[axle]};
            cylinderX(target,rimCenter,0.285f,0.025f,{105,112,119},{145,151,157});
            const Vec3 hubCenter={x+side*0.24f,0.62f,axleZ[axle]};
            cylinderX(target,hubCenter,0.115f,0.035f,{65,72,80},{180,184,188});
            for(int bolt=0;bolt<8;++bolt) {
                const float a=static_cast<float>(bolt)*0.78539816339f;
                box(target,{x+side*0.255f,0.62f+std::cos(a)*0.205f,axleZ[axle]+std::sin(a)*0.205f},
                    {0.035f,0.065f,0.065f},{195,198,201});
            }

        }
    }

    // Front fascia, grille slats, bumper and mirrors.
    box(target,{0.0f,1.72f,3.88f},{1.35f,0.52f,0.12f},{52,58,64});
    for(int grille=0;grille<7;++grille)
        box(target,{0.0f,1.53f+grille*0.055f,3.96f},{1.12f,0.018f,0.035f},{135,143,149});
    box(target,{0.0f,1.15f,4.12f},{2.5f,0.22f,0.28f},{82,88,94});
    box(target,{-1.48f,2.45f,2.25f},{0.12f,0.12f,1.1f},{48,52,58});
    box(target,{1.48f,2.45f,2.25f},{0.12f,0.12f,1.1f},{48,52,58});
    box(target,{-1.56f,2.88f,2.35f},{0.38f,0.52f,0.12f},{35,39,44});
    box(target,{1.56f,2.88f,2.35f},{0.38f,0.52f,0.12f},{35,39,44});
    box(target,{-1.05f,1.72f,3.97f},{0.36f,0.22f,0.12f},{235,218,164});
    box(target,{1.05f,1.72f,3.97f},{0.36f,0.22f,0.12f},{235,218,164});

    // Trailer rear door frame, hinges and repeated reinforcement ribs.
    box(target,{0.0f,2.75f,-9.73f},{2.45f,3.0f,0.12f},{145,151,157});
    box(target,{-0.62f,2.75f,-9.82f},{0.035f,2.72f,0.035f},{74,80,86});
    box(target,{0.62f,2.75f,-9.82f},{0.035f,2.72f,0.035f},{74,80,86});
    for(int rib=0;rib<9;++rib)
        box(target,{-1.12f+rib*0.28f,2.75f,-9.84f},{0.025f,2.72f,0.025f},{105,111,117});
    box(target,{-1.12f,2.75f,-9.9f},{0.10f,0.18f,0.08f},{205,65,48});
    box(target,{1.12f,2.75f,-9.9f},{0.10f,0.18f,0.08f},{205,65,48});
}
