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

static void saveCareer(const gts2::Career& career) {
    FILE* out = std::fopen("/data/gts2ps4_save.txt", "w");
    if (!out) return;
    std::fprintf(out, "%.2f %d\n", career.money, career.deliveries);
    std::fclose(out);
}

int main() {
    gts2::Vehicle truck;
    gts2::Career career;
    // A missing or invalid save simply starts a new career.
    FILE* save = std::fopen("/data/gts2ps4_save.txt", "r");
    if (save) {
        double money = career.money;
        int deliveries = career.deliveries;
        if (std::fscanf(save, "%lf %d", &money, &deliveries) == 2 &&
            std::isfinite(money) && money >= 0.0 && money <= 100000000.0 &&
            deliveries >= 0 && deliveries <= 1000000) {
            career.money = money;
            career.deliveries = deliveries;
        }
        std::fclose(save);
    }

    Controller pad;
    if (!pad.Init(-1)) for (;;) usleep(1000000);

    gts2::Input input;
    input.gear=1;
    input.clutch=true;
    for (int i=0;i<100;++i) truck.step(input,0.02);

    Scene2D scene(1920,1080,4);
    if (!scene.Init(0xC000000,2)) for (;;) usleep(1000000);
    scene.SetActiveFrameBuffer(0);
    Software3D world(650,540);
    bool engineOn = true;
    int frame=0;

    for (;;) {
        pad.Update();
        if (pad.DpadUpPressed() && input.gear < 8) ++input.gear;
        if (pad.DpadDownPressed() && input.gear > -1) --input.gear;
        if (pad.CirclePressed()) engineOn = !engineOn;

        if (pad.XPressed() && !career.job_active)
            career.startDelivery(truck.telemetry().odometer_m, truck.telemetry().damage);

        bool careerChanged = false;
        if (pad.TrianglePressed()) {
            double fuel = truck.telemetry().fuel_l;
            careerChanged = career.refuel(fuel, 300.0, 20.0);
            if (careerChanged) truck.refuel(20.0);
        }
        if (pad.SquarePressed()) {
            double damage = truck.telemetry().damage;
            const bool repaired = career.repair(damage, 0.25);
            if (repaired) truck.repair(0.25);
            careerChanged = careerChanged || repaired;
        }

        input.engine_on = engineOn;
        input.clutch = false;
        input.throttle = pad.R2Pressed()?0.85:0.0;
        input.brake = pad.L2Pressed()?0.85:0.0;
        input.handbrake = pad.L1Held();
        input.steering = pad.DpadLeftHeld()?-0.65:(pad.DpadRightHeld()?0.65:0.0);
        truck.step(input,1.0/60.0);

        const gts2::Telemetry& t=truck.telemetry();
        const bool delivered = career.update(t.odometer_m, t.damage);
        if (delivered || careerChanged) saveCareer(career);

        const Color bg={12,18,28}, panel={27,38,54}, cyan={32,190,220};
        const Color green={65,205,130}, orange={235,155,55}, white={225,232,240};
        const Color red={220,65,70};
        scene.FrameBufferFill(bg);
        world.Render(scene,t);

        // Instrument and career panel. Labels are represented by fixed visual gauges.
        scene.DrawRectangle(1300,90,500,970,panel);
        scene.DrawRectangle(1300,90,500,12,cyan);
        drawBar(scene,1360,220,380,68,std::abs(t.speed_mps)*3.6/120.0,green);
        drawBar(scene,1360,340,380,68,(t.rpm-650.0)/1950.0,orange);
        drawBar(scene,1360,470,380,54,(t.engine_temp_c-20.0)/130.0,red);
        drawBar(scene,1360,580,380,54,t.damage,red);
        drawBar(scene,1360,700,380,54,t.fuel_l/300.0,green);
        drawBar(scene,1360,770,380,34,std::abs(t.articulation_rad)/0.65,cyan);

        const Color gearColor = t.gear < 0 ? red : (t.gear == 0 ? orange : cyan);
        const int gearBars = t.gear < 0 ? 1 : (t.gear == 0 ? 0 : t.gear);
        for(int i=0;i<gearBars && i<8;++i)
            scene.DrawRectangle(1360+i*43,830,30,55,gearColor);
        if (t.gear < 0) scene.DrawRectangle(1360,895,30,14,red);
        if (t.gear == 0) scene.DrawRectangle(1360,895,30,14,orange);

        drawBar(scene,1360,925,380,34,career.job_active?career.progress():1.0,career.job_active?orange:green);
        drawBar(scene,1360,975,380,24,career.money/100000.0,green);
        scene.DrawRectangle(1360,1025,380,8,white);
        scene.DrawRectangle(1360,1025,static_cast<int>(380.0*(engineOn?1.0:0.0)),8,engineOn?green:red);

        scene.SubmitFlip(frame);
        scene.FrameWait(frame);
        scene.FrameBufferSwap();
        ++frame;
    }
}
