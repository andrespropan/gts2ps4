#include "software3d.h"
#include "../../src/traffic.hpp"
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

void Software3D::boxTilted(Scene2D& target, Vec3 center, Vec3 size, Color color, float pitch, float roll) {
    const float x=size.x*0.5f,y=size.y*0.5f,z=size.z*0.5f;
    Vec3 v[8]={
        {-x,-y,-z},{x,-y,-z},{x,y,-z},{-x,y,-z},
        {-x,-y,z},{x,-y,z},{x,y,z},{-x,y,z}
    };
    const float cp=std::cos(pitch), sp=std::sin(pitch);
    const float cr=std::cos(roll), sr=std::sin(roll);
    for(int i=0;i<8;++i) {
        const float py=v[i].y*cp-v[i].z*sp;
        const float pz=v[i].y*sp+v[i].z*cp;
        const float rx=v[i].x*cr-py*sr;
        const float ry=v[i].x*sr+py*cr;
        v[i]={center.x+rx,center.y+ry,center.z+pz};
    }
    const Color shade[6]={
        color,
        {static_cast<unsigned char>(color.r*0.72f),static_cast<unsigned char>(color.g*0.72f),static_cast<unsigned char>(color.b*0.72f)},
        {static_cast<unsigned char>(color.r*0.84f),static_cast<unsigned char>(color.g*0.84f),static_cast<unsigned char>(color.b*0.84f)},
        {static_cast<unsigned char>(color.r*0.55f),static_cast<unsigned char>(color.g*0.55f),static_cast<unsigned char>(color.b*0.55f)},
        {static_cast<unsigned char>(color.r*0.9f),static_cast<unsigned char>(color.g*0.9f),static_cast<unsigned char>(color.b*0.9f)},
        {static_cast<unsigned char>(color.r*0.62f),static_cast<unsigned char>(color.g*0.62f),static_cast<unsigned char>(color.b*0.62f)}
    };
    const int faces[6][4]={{0,1,2,3},{4,7,6,5},{0,4,5,1},{3,2,6,7},{0,3,7,4},{1,5,6,2}};
    for(int face=0;face<6;++face)
        quad(target,v[faces[face][0]],v[faces[face][1]],v[faces[face][2]],v[faces[face][3]],shade[face]);
}

void Software3D::cylinderX(Scene2D& target, Vec3 center, float radius, float halfWidth, Color sideColor, Color capColor, float rotation) {
    const int segments = 16;
    Vec3 left[segments], right[segments];
    for (int i=0;i<segments;++i) {
        const float angle = static_cast<float>(i) * 6.28318530718f / segments;
        const float a = angle + rotation;
        const float y = std::cos(a) * radius;
        const float z = std::sin(a) * radius;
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



void Software3D::wheel(Scene2D& target,float x,float y,float z,float rotation) {
    cylinderX(target,{x,y,z},0.53f,0.19f,{22,24,27},{22,24,27},rotation);
    const float outward=x<0.0f?-0.205f:0.205f;
    cylinderX(target,{x+outward,y,z},0.285f,0.025f,{112,119,126},{112,119,126},rotation);
    cylinderX(target,{x+outward*1.18f,y,z},0.105f,0.025f,{54,61,68},{54,61,68},rotation);
    for(int bolt=0;bolt<6;++bolt) {
        const float a=bolt*1.04719755f+rotation;
        box(target,{x+outward*1.35f,y+static_cast<float>(std::cos(a)*0.19f),z+static_cast<float>(std::sin(a)*0.19f)},
            {0.025f,0.045f,0.045f},{190,194,198});
    }
}

Software3D::Vec3 Software3D::rotateTrailer(Vec3 p,float yaw,float pivotZ) const {
    const float c=std::cos(yaw), s=std::sin(yaw);
    const float z=p.z-pivotZ;
    return {c*p.x+s*z,p.y,-s*p.x+c*z+pivotZ};
}
void Software3D::boxRotated(Scene2D& target,Vec3 center,Vec3 size,Color color,float yaw,float pivotZ) {
    const float x=size.x*0.5f,y=size.y*0.5f,z=size.z*0.5f;
    Vec3 v[8]={
        {center.x-x,center.y-y,center.z-z},{center.x+x,center.y-y,center.z-z},
        {center.x+x,center.y+y,center.z-z},{center.x-x,center.y+y,center.z-z},
        {center.x-x,center.y-y,center.z+z},{center.x+x,center.y-y,center.z+z},
        {center.x+x,center.y+y,center.z+z},{center.x-x,center.y+y,center.z+z}
    };
    for(int i=0;i<8;++i) v[i]=rotateTrailer(v[i],yaw,pivotZ);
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

void Software3D::Render(Scene2D& target, const gts2::Telemetry& telemetry, int cameraMode) {
    std::fill(depth_.begin(),depth_.end(),1.0e9f);
    // Three viewpoints: offset chase, close bonnet view and elevated route view.
    if (cameraMode == 1) camera_ = {0.0f, 4.0f, 2.8f};
    else if (cameraMode == 2) camera_ = {0.0f, 17.0f, -12.0f};
    else if (cameraMode == 3) camera_ = {-0.52f, 2.55f, 0.55f};
    else camera_ = {5.5f, 7.0f, -18.0f};
    Vec3 lookAt = cameraMode == 1 ? Vec3{0.0f,2.0f,42.0f}
                 : (cameraMode == 2 ? Vec3{0.0f,0.0f,38.0f}
                 : (cameraMode == 3 ? Vec3{0.0f,2.35f,42.0f} : Vec3{0.0f,1.7f,7.0f}));
    forward_ = normalize3(sub3(lookAt,camera_));
    right_ = normalize3(cross3(forward_,{0.0f,1.0f,0.0f}));
    up_ = normalize3(cross3(right_,forward_));
    // Eight-minute day/night cycle with gradual sunrise and sunset.
    const float clock = static_cast<float>(std::fmod(telemetry.traffic_time_s, 480.0) / 480.0);
    const float sun = 0.5f + 0.5f * static_cast<float>(std::sin((clock - 0.25f) * 6.2831853f));
    const float night = std::max(0.0f, 0.62f - sun) / 0.62f;
    const auto tint = [](Color day, Color dark, float amount) -> Color {
        const float t = std::max(0.0f, std::min(1.0f, amount));
        return {static_cast<unsigned char>(day.r*(1.0f-t)+dark.r*t),
                static_cast<unsigned char>(day.g*(1.0f-t)+dark.g*t),
                static_cast<unsigned char>(day.b*(1.0f-t)+dark.b*t)};
    };
    const Color sky = tint({112,174,218},{10,17,39},night);
    const Color grass = tint({74,119,70},{27,48,39},night);
    const Color dryAsphalt = tint({55,59,64},{24,29,39},night);
    const float wet = static_cast<float>(std::max(0.0,std::min(1.0,telemetry.road_wetness)));
    const Color asphalt = tint(dryAsphalt,{43,59,72},wet*0.78f);
    target.DrawRectangle(0,0,width_*2,height_*2,sky);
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
         roadPoint(90.0f,-0.05f,farZ),roadPoint(-90.0f,-0.05f,farZ),grass);
    quad(target,roadPoint(-7.0f,0.0f,nearZ),roadPoint(7.0f,0.0f,nearZ),
         roadPoint(7.0f,0.0f,farZ),roadPoint(-7.0f,0.0f,farZ),{55,59,64});
    const int firstStripe=static_cast<int>(std::floor((telemetry.z-24.0)/12.0))*12;
    for(int z=firstStripe;z<telemetry.z+130.0;z+=12) {
        quad(target,roadPoint(-0.12f,0.025f,static_cast<float>(z)),
             roadPoint(0.12f,0.025f,static_cast<float>(z)),
             roadPoint(0.12f,0.025f,static_cast<float>(z+6)),
             roadPoint(-0.12f,0.025f,static_cast<float>(z+6)),{232,222,170});
    }
    // Route sectors cycle through countryside, dense forest and industrial outskirts.
    const int biome = static_cast<int>(std::floor(std::max(0.0,telemetry.z)/1200.0)) % 3;
    const int firstTree=static_cast<int>(std::floor((telemetry.z-25.0)/32.0))*32;
    for(int z=firstTree;z<telemetry.z+150.0;z+=32) {
        for(int side=-1;side<=1;side+=2) {
            if (biome == 2 && ((z/32+side)&1)) continue;
            const float offset=static_cast<float>(side)*(13.0f+static_cast<float>((z/32)%3)*1.8f);
            const Color trunk = biome==2 ? Color{92,91,82} : Color{91,69,48};
            const Color foliage = biome==1 ? Color{31,83,53} : (biome==2 ? Color{74,93,66} : Color{48,105,63});
            box(target,roadPoint(offset,1.15f,static_cast<float>(z)),{0.42f,2.3f,0.42f},trunk);
            box(target,roadPoint(offset,3.05f,static_cast<float>(z)),{2.9f,2.8f,2.9f},foliage);
            box(target,roadPoint(offset,4.15f,static_cast<float>(z)),{1.9f,1.7f,1.9f},tint(foliage,{18,43,34},night));
        }
    }
    const int firstHouse=static_cast<int>(std::floor((telemetry.z-70.0)/110.0))*110;
    for(int z=firstHouse;z<telemetry.z+180.0;z+=110) {
        for(int side=-1;side<=1;side+=2) {
            const float x=static_cast<float>(side)*(biome==2?27.0f:22.0f);
            if (biome==2) {
                box(target,roadPoint(x,2.4f,static_cast<float>(z)),{12.0f,4.8f,17.0f},{104,116,123});
                box(target,roadPoint(x,4.95f,static_cast<float>(z)),{12.8f,0.45f,17.8f},{63,73,81});
                for(int bay=0;bay<3;++bay)
                    box(target,roadPoint(x-4.0f+bay*4.0f,1.65f,static_cast<float>(z)+8.58f),{2.8f,2.8f,0.12f},{48,73,88});
            } else {
                box(target,roadPoint(x,1.8f,static_cast<float>(z)),{7.0f,3.6f,8.0f},{190,174,143});
                box(target,roadPoint(x,4.0f,static_cast<float>(z)),{8.0f,0.8f,9.0f},{117,67,52});
                box(target,roadPoint(x-static_cast<float>(side)*1.2f,1.65f,static_cast<float>(z)+4.05f),{1.1f,1.5f,0.12f},{71,112,137});
            }
        }
    }
    // Roadside lamps repeat at long intervals and glow at night.
    const int firstLamp=static_cast<int>(std::floor((telemetry.z-20.0)/95.0))*95;
    for(int z=firstLamp;z<telemetry.z+145.0;z+=95) {
        for(int side=-1;side<=1;side+=2) {
            const float x=static_cast<float>(side)*8.9f;
            box(target,roadPoint(x,2.6f,static_cast<float>(z)),{0.12f,5.2f,0.12f},{92,99,103});
            box(target,roadPoint(x-static_cast<float>(side)*0.75f,5.15f,static_cast<float>(z)),{1.55f,0.14f,0.35f},
                night>0.2f?Color{255,224,157}:Color{130,135,128});
        }
    }

    // Moving traffic: shared trajectories, opposing directions and visible braking.
    for (int lane=-1; lane<=1; lane+=2) {
        const double direction = lane < 0 ? -1.0 : 1.0;
        const int centerIndex = static_cast<int>(std::floor(
            (telemetry.z - 100.0 - direction * 18.0 * telemetry.traffic_time_s) / 92.0));
        for (int i=centerIndex-4; i<=centerIndex+4; ++i) {
            const gts2::TrafficCar traffic = gts2::trafficCar(i,lane,telemetry.traffic_time_s);
            if (traffic.z < telemetry.z-155.0 || traffic.z > telemetry.z+155.0) continue;
            const float laneX=static_cast<float>(traffic.x);
            const float trafficZ=static_cast<float>(traffic.z);
            const float bob=static_cast<float>(std::sin(trafficZ*0.08f+static_cast<float>(i)))*0.035f;
            const Color body=(traffic.model==0)?Color{188,52,43}:
                ((traffic.model==1)?Color{42,105,166}:
                ((traffic.model==2)?Color{194,188,164}:Color{52,132,92}));
            const Vec3 car=roadPoint(laneX,0.78f+bob,trafficZ);
            if (traffic.model==2) {
                box(target,car,{2.05f,1.02f,5.6f},body);
                box(target,roadPoint(laneX,1.35f+bob,trafficZ-0.15f),{1.82f,0.38f,2.3f},{83,119,139});
            } else if (traffic.model==3) {
                box(target,car,{2.05f,1.28f,4.8f},body);
                box(target,roadPoint(laneX,1.52f+bob,trafficZ+0.15f),{1.78f,0.72f,2.2f},{80,119,139});
            } else {
                box(target,car,{1.95f,0.82f,4.15f},body);
                box(target,roadPoint(laneX,1.25f+bob,trafficZ+0.25f),{1.72f,0.48f,1.85f},{88,133,157});
            }
            for(int axle=0;axle<2;++axle) for(int side=-1;side<=1;side+=2) {
                const Vec3 wheelPos=roadPoint(laneX+static_cast<float>(side)*1.0f,0.38f,
                    trafficZ+(axle==0?-1.55f:1.55f));
                cylinderX(target,wheelPos,0.29f,0.10f,{24,26,29},{105,110,115});
            }
            const bool forwardTraffic = lane > 0;
            const float frontZ = trafficZ + (forwardTraffic ? 2.12f : -2.12f);
            const float rearZ = trafficZ - (forwardTraffic ? 2.12f : -2.12f);
            const Color lamps = traffic.braking ? Color{255,35,24} : Color{155,35,30};
            for(int side=-1;side<=1;side+=2) {
                box(target,roadPoint(laneX+side*0.62f,0.72f,frontZ),{0.27f,0.22f,0.08f},{245,225,178});
                box(target,roadPoint(laneX+side*0.62f,0.72f,rearZ),{0.27f,0.22f,0.08f},lamps);
            }
        }
    }

    const int firstBarrier=static_cast<int>(std::floor((telemetry.z-30.0)/18.0))*18;
    for(int z=firstBarrier;z<telemetry.z+120.0;z+=18) {
        box(target,roadPoint(-7.8f,0.35f,static_cast<float>(z)),{0.45f,0.7f,0.45f},{185,190,195});
        box(target,roadPoint(7.8f,0.35f,static_cast<float>(z)),{0.45f,0.7f,0.45f},{185,190,195});
    }

    // Reconstructed 6x4 tractor and box trailer; dimensions remain approximate.
    const float bodyPitch=static_cast<float>(telemetry.body_pitch_rad);
    const float bodyRoll=static_cast<float>(telemetry.body_roll_rad);
    boxTilted(target,{0.0f,1.18f,-3.55f},{2.15f,0.48f,8.5f},{39,46,54},bodyPitch,bodyRoll);
    boxRotated(target,{0.0f,2.78f,-6.15f},{2.55f,3.30f,7.15f},{190,195,201},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    if (cameraMode != 3) {
    boxTilted(target,{0.0f,1.02f,0.25f},{2.42f,0.58f,4.15f},{45,52,61},bodyPitch,bodyRoll);
    boxTilted(target,{0.0f,2.22f,2.35f},{2.52f,2.42f,2.92f},{184,43,38},bodyPitch,bodyRoll);
    box(target,{0.0f,3.52f,2.38f},{2.50f,0.24f,2.82f},{151,31,29});
    box(target,{0.0f,2.68f,3.84f},{2.00f,0.92f,0.10f},{91,151,177});
    box(target,{-1.265f,2.48f,2.55f},{0.055f,1.10f,1.20f},{73,125,151});
    box(target,{1.265f,2.48f,2.55f},{0.055f,1.10f,1.20f},{73,125,151});
    box(target,{0.0f,1.48f,3.92f},{2.62f,0.38f,0.25f},{65,69,74});
    box(target,{0.0f,2.02f,3.91f},{1.35f,0.34f,0.10f},{49,55,62});
    for(int bar=0;bar<7;++bar) box(target,{0.0f,1.91f+bar*0.045f,3.975f},{1.18f,0.018f,0.025f},{145,151,156});
    box(target,{-0.88f,1.93f,3.94f},{0.36f,0.26f,0.12f},{235,220,164});
    box(target,{0.88f,1.93f,3.94f},{0.36f,0.26f,0.12f},{235,220,164});
    box(target,{-1.42f,2.74f,3.10f},{0.22f,0.18f,0.22f},{35,39,44});
    box(target,{1.42f,2.74f,3.10f},{0.22f,0.18f,0.22f},{35,39,44});
    box(target,{-1.50f,2.90f,3.16f},{0.10f,0.38f,0.28f},{32,37,42});
    box(target,{1.50f,2.90f,3.16f},{0.10f,0.38f,0.28f},{32,37,42});
    } else {
        // First-person cab: dashboard, driver seat, steering column and wheel.
        box(target,{0.0f,1.02f,0.25f},{2.42f,0.58f,4.15f},{45,52,61});
        box(target,{-0.50f,1.55f,2.62f},{1.95f,0.42f,0.82f},{34,42,50});
        box(target,{-0.50f,1.82f,2.25f},{1.80f,0.10f,0.38f},{17,24,32});
        box(target,{-0.50f,1.30f,0.55f},{0.88f,0.22f,0.95f},{45,49,54});
        box(target,{-0.50f,1.85f,0.10f},{0.82f,1.05f,0.22f},{55,59,65});
        box(target,{-0.50f,1.98f,1.55f},{0.12f,0.12f,0.72f},{65,70,76});
        cylinderX(target,{-0.50f,2.03f,1.92f},0.39f,0.045f,{27,32,38},{18,22,28},0.0f);
        cylinderX(target,{-0.50f,2.03f,1.92f},0.075f,0.065f,{110,116,122},{55,62,69},0.0f);
        // Windshield pillars and roof leave the road view open.
        box(target,{-1.18f,2.68f,3.62f},{0.12f,1.72f,0.16f},{38,43,49});
        box(target,{1.18f,2.68f,3.62f},{0.12f,1.72f,0.16f},{38,43,49});
        box(target,{0.0f,3.55f,2.50f},{2.42f,0.14f,2.75f},{49,54,60});
        box(target,{-0.48f,1.91f,2.88f},{0.76f,0.20f,0.08f},{12,18,25});
        box(target,{-0.70f,1.94f,2.94f},{0.10f,0.045f,0.025f},{45,205,220});
        box(target,{-0.48f,1.94f,2.94f},{0.10f,0.045f,0.025f},{80,205,130});
        box(target,{-0.26f,1.94f,2.94f},{0.10f,0.045f,0.025f},{230,165,60});
        if (telemetry.road_wetness > 0.12) {
            const float sweep=static_cast<float>(std::sin(telemetry.traffic_time_s*5.5)*0.42);
            boxTilted(target,{-0.48f,2.18f,3.02f},{1.22f,0.035f,0.045f},{28,35,42},0.0f,sweep);
            boxTilted(target,{0.43f,2.18f,3.02f},{1.02f,0.035f,0.045f},{28,35,42},0.0f,-sweep*0.85f);
        }
    }
    box(target,{-1.29f,1.62f,2.25f},{0.05f,0.07f,0.22f},{220,210,175});
    box(target,{1.29f,1.62f,2.25f},{0.05f,0.07f,0.22f},{220,210,175});
    box(target,{-1.05f,2.85f,0.55f},{0.16f,1.60f,0.18f},{72,76,81});
    box(target,{-1.05f,3.68f,0.55f},{0.22f,0.12f,0.24f},{40,44,48});
    boxRotated(target,{0.0f,4.48f,-6.15f},{2.62f,0.12f,7.28f},{157,163,169},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    boxRotated(target,{0.0f,1.20f,-6.15f},{2.64f,0.14f,7.25f},{105,112,119},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    for(int rib=0;rib<13;++rib) {
        const float z=-9.48f+rib*0.55f;
        boxRotated(target,{-1.285f,2.80f,z},{0.055f,3.02f,0.045f},{157,163,169},-static_cast<float>(telemetry.articulation_rad),-2.35f);
        boxRotated(target,{1.285f,2.80f,z},{0.055f,3.02f,0.045f},{157,163,169},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    }
    boxRotated(target,{0.0f,2.78f,-9.78f},{2.48f,3.05f,0.10f},{166,172,178},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    boxRotated(target,{-0.62f,2.78f,-9.85f},{0.035f,2.78f,0.07f},{95,101,107},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    boxRotated(target,{0.62f,2.78f,-9.85f},{0.035f,2.78f,0.07f},{95,101,107},-static_cast<float>(telemetry.articulation_rad),-2.35f);
    box(target,{-1.20f,1.38f,-9.84f},{0.16f,0.34f,0.08f},{190,40,36});
    box(target,{1.20f,1.38f,-9.84f},{0.16f,0.34f,0.08f},{190,40,36});
    // Headlamps and a forward light wash at night.
    const Color headlamp = night > 0.22f ? Color{255,246,205} : Color{235,220,164};
    box(target,{-0.88f,1.93f,3.94f},{0.36f,0.26f,0.12f},headlamp);
    box(target,{0.88f,1.93f,3.94f},{0.36f,0.26f,0.12f},headlamp);
    if (night > 0.22f) {
        quad(target,roadPoint(-1.05f,0.035f,telemetry.z+4.0f),
             roadPoint(1.05f,0.035f,telemetry.z+4.0f),
             roadPoint(4.8f,0.025f,telemetry.z+48.0f),
             roadPoint(-4.8f,0.025f,telemetry.z+48.0f),{75,75,59});
    }
    // Deterministic weather cycle: a rain shower in one quarter of the cycle.
    const int weatherPhase = static_cast<int>(std::fmod(telemetry.traffic_time_s, 360.0) / 90.0);
    if (weatherPhase == 1 && telemetry.road_wetness > 0.08) {
        const float rainTime = static_cast<float>(telemetry.traffic_time_s);
        const int rainCount = 35 + static_cast<int>(telemetry.road_wetness * 150.0);
        for (int drop=0; drop<rainCount; ++drop) {
            const unsigned seed = static_cast<unsigned>(drop*7919+17);
            const int x = static_cast<int>((seed*37u + static_cast<unsigned>(rainTime*91.0f)) % static_cast<unsigned>(width_*2));
            const int y = static_cast<int>((seed*61u + static_cast<unsigned>(rainTime*173.0f)) % static_cast<unsigned>(height_*2));
            target.DrawRectangle(x,y,2,13,{142,174,194});
        }
    }
    const float wheelZ[5]={-8.55f,-6.05f,-0.25f,1.15f,2.55f};
    for(int axle=0;axle<5;++axle) {
        const float z=wheelZ[axle];
        for(int side=-1;side<=1;side+=2) {
            const float x=side*1.38f;
            const bool onTrailer=axle<2;
            const float suspensionY=0.58f + (onTrailer?0.0f:side*bodyRoll*0.72f + (z>0.0f?1.0f:-1.0f)*bodyPitch*0.62f);
            const Vec3 wheelPos=onTrailer?rotateTrailer({x,0.58f,z},-static_cast<float>(telemetry.articulation_rad),-2.35f):Vec3{x,suspensionY,z};
            const float wheelRotation=static_cast<float>(telemetry.odometer_m/0.53)*(telemetry.speed_mps<0.0?-1.0f:1.0f);
            wheel(target,wheelPos.x,wheelPos.y,wheelPos.z,wheelRotation);
            if(onTrailer) boxRotated(target,{x,1.16f,z},{0.12f,0.10f,0.96f},{48,53,59},-static_cast<float>(telemetry.articulation_rad),-2.35f);
            else box(target,{x,1.16f,z},{0.12f,0.10f,0.96f},{48,53,59});
        }
    }
}
