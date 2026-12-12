#include <time.h>
#include "../src/vehicle.hpp"
#include "../src/career.hpp"
#include "render/graphics.h"
#include "render/software3d.h"
#include "controller.h"
#include <sstream>
#include <unistd.h>
#include <cstdio>
#include <cmath>

std::stringstream debugLogStream;

static void drawBar(Scene2D& scene, int x, int y, int width, int height, double value, Color fill) {
    const Color frame = {80,90,105}, empty = {24,31,42};
    if (value < 0) value = 0;
    if (value > 1) value = 1;
    scene.DrawRectangle(x,y,width,height,frame);
    scene.DrawRectangle(x+4,y+4,width-8,height-8,empty);
    const int w = static_cast<int>((width-8)*value);
    if (w > 0) scene.DrawRectangle(x+4,y+4,w,height-8,fill);
}

static void drawDigit(Scene2D& scene, int x, int y, int digit, int scale, Color color) {
    static const unsigned char masks[10] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
    if (digit < 0 || digit > 9) return;
    const int t=4*scale, w=22*scale, h=38*scale;
    const unsigned char m=masks[digit];
    if(m&0x01) scene.DrawRectangle(x+t,y,w, t,color);
    if(m&0x02) scene.DrawRectangle(x+w+t,y+t,t,h/2-t,color);
    if(m&0x04) scene.DrawRectangle(x+w+t,y+h/2,t,h/2-t,color);
    if(m&0x08) scene.DrawRectangle(x+t,y+h,w,t,color);
    if(m&0x10) scene.DrawRectangle(x,y+h/2,t,h/2-t,color);
    if(m&0x20) scene.DrawRectangle(x,y+t,t,h/2-t,color);
    if(m&0x40) scene.DrawRectangle(x+t,y+h/2-t/2,w,t,color);
}

static void drawNumber(Scene2D& scene, int x, int y, unsigned value, int digits, int scale, Color color) {
    const int advance=34*scale;
    for(int i=digits-1;i>=0;--i) {
        drawDigit(scene,x+i*advance,y,static_cast<int>(value%10),scale,color);
        value/=10;
    }
}

static void saveCareer(const gts2::Career& career) {
    FILE* out = std::fopen("/data/gts2ps4_save.txt", "w");
    if (!out) return;
    std::fprintf(out, "%.2f %d\n", career.money, career.deliveries);
    std::fclose(out);
}

int main() {
    gts2::Vehicle truck;
    gts2::Career career;
    // Version 2 stores the truck state; legacy two-number saves remain readable.
    FILE* save = std::fopen("/data/gts2ps4_save.txt", "r");
    if (save) {
        char magic[24] = {};
        if (std::fscanf(save, "%23s", magic) == 1 && std::strcmp(magic, "GTS2SAVE2") == 0) {
            gts2::Telemetry t = truck.telemetry();
            double money = career.money;
            int deliveries = 0, gear = 0, engineRunning = 1;
            const int read = std::fscanf(save,
                "%lf %d %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %d %d",
                &money, &deliveries, &t.speed_mps, &t.rpm, &t.x, &t.z, &t.yaw,
                &t.trailer_yaw, &t.fuel_l, &t.engine_temp_c, &t.engine_load,
                &t.odometer_m, &t.damage, &gear, &engineRunning);
            t.gear = gear;
            t.engine_running = engineRunning != 0;
            if (read == 15 && std::isfinite(money) && money >= 0.0 &&
                money <= 100000000.0 && deliveries >= 0 && deliveries <= 1000000 &&
                truck.restore(t)) {
                career.money = money;
                career.deliveries = deliveries;
            }
        } else {
            std::rewind(save);
            double money = career.money;
            int deliveries = career.deliveries;
            if (std::fscanf(save, "%lf %d", &money, &deliveries) == 2 &&
                std::isfinite(money) && money >= 0.0 && money <= 100000000.0 &&
                deliveries >= 0 && deliveries <= 1000000) {
                career.money = money;
                career.deliveries = deliveries;
            }
        }
        std::fclose(save);
    }
