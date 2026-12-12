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
#include <cstring>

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

static void saveCareer(const gts2::Career& career, const gts2::Vehicle& truck) {
    FILE* out = std::fopen("/data/gts2ps4_save.txt", "w");
    if (!out) return;
    const gts2::Telemetry& t = truck.telemetry();
    std::fprintf(out, "GTS2SAVE4\n%.2f %d %.6f %.3f %.6f %.6f %.6f %.6f %.3f %.3f %.4f %.3f %.3f %.4f %d %d %d %.3f %.3f %.4f %.2f\n",
        career.money, career.deliveries, t.speed_mps, t.rpm, t.x, t.z, t.yaw,
        t.trailer_yaw, t.fuel_l, t.engine_temp_c, t.engine_load, t.odometer_m,
        t.traffic_time_s, t.damage, t.gear, t.engine_running ? 1 : 0,
        career.job_active ? 1 : 0, career.job_distance_m, career.job_progress_m,
        career.job_start_damage, career.job_reward);
    std::fclose(out);
}

int main() {
    gts2::Vehicle truck;
    gts2::Career career;
    // Version 2 stores the truck state; legacy two-number saves remain readable.
    FILE* save = std::fopen("/data/gts2ps4_save.txt", "r");
    if (save) {
        char magic[24] = {};
        const bool hasMagic = std::fscanf(save, "%23s", magic) == 1;
        if (hasMagic && (std::strcmp(magic, "GTS2SAVE4") == 0 ||
                         std::strcmp(magic, "GTS2SAVE3") == 0 ||
                         std::strcmp(magic, "GTS2SAVE2") == 0)) {
            const bool version4 = std::strcmp(magic, "GTS2SAVE4") == 0;
            const bool version3 = version4 || std::strcmp(magic, "GTS2SAVE3") == 0;
            gts2::Telemetry t = truck.telemetry();
            double money = career.money;
            int deliveries = 0, gear = 0, engineRunning = 1, jobActive = 0;
            double jobDistance = 0.0, jobProgress = 0.0, jobStartDamage = 0.0, jobReward = 18000.0;
            int read = 0;
            if (version4) {
                read = std::fscanf(save,
                    "%lf %d %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %d %d %d %lf %lf %lf %lf",
                    &money, &deliveries, &t.speed_mps, &t.rpm, &t.x, &t.z, &t.yaw,
                    &t.trailer_yaw, &t.fuel_l, &t.engine_temp_c, &t.engine_load,
                    &t.odometer_m, &t.traffic_time_s, &t.damage, &gear, &engineRunning,
                    &jobActive, &jobDistance, &jobProgress, &jobStartDamage, &jobReward);
            } else if (version3) {
                read = std::fscanf(save,
                    "%lf %d %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %d %d",
                    &money, &deliveries, &t.speed_mps, &t.rpm, &t.x, &t.z, &t.yaw,
                    &t.trailer_yaw, &t.fuel_l, &t.engine_temp_c, &t.engine_load,
                    &t.odometer_m, &t.traffic_time_s, &t.damage, &gear, &engineRunning);
            } else {
                read = std::fscanf(save,
                    "%lf %d %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %d %d",
                    &money, &deliveries, &t.speed_mps, &t.rpm, &t.x, &t.z, &t.yaw,
                    &t.trailer_yaw, &t.fuel_l, &t.engine_temp_c, &t.engine_load,
                    &t.odometer_m, &t.damage, &gear, &engineRunning);
            }
            t.gear = gear;
            t.engine_running = engineRunning != 0;
            if (read == (version4 ? 21 : (version3 ? 16 : 15)) && std::isfinite(money) && money >= 0.0 &&
                money <= 100000000.0 && deliveries >= 0 && deliveries <= 1000000 &&
                truck.restore(t) && career.restoreDelivery(jobActive != 0, jobDistance, jobProgress,
                    jobStartDamage, jobReward, t.odometer_m)) {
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

    Controller pad;
    if (!pad.Init(-1)) for (;;) usleep(1000000);

    gts2::Input input;
    input.gear=truck.telemetry().gear == 0 ? 1 : truck.telemetry().gear;
    input.clutch=true;
    for (int i=0;i<100;++i) truck.step(input,0.02);

    Scene2D scene(1920,1080,4);
    if (!scene.Init(0xC000000,2)) for (;;) usleep(1000000);
    scene.SetActiveFrameBuffer(0);
    Software3D world(650,540);
    bool engineOn = true;
    bool paused = false;
    int cameraMode = 0;
    int missionType = 0;
    int frame=0;

    for (;;) {
        pad.Update();
        if (pad.StartPressed()) paused = !paused;
        if (!paused && pad.TouchpadPressed()) cameraMode = (cameraMode + 1) % 4;
        if (!paused && !career.job_active && pad.L3Pressed()) missionType = (missionType + 2) % 3;
        if (!paused && !career.job_active && pad.R3Pressed()) missionType = (missionType + 1) % 3;
        if (!paused && pad.R1Held() && pad.DpadUpPressed() && input.gear < 8) ++input.gear;
        if (!paused && pad.R1Held() && pad.DpadDownPressed() && input.gear > -1) --input.gear;
        if (!paused && pad.CirclePressed()) engineOn = !engineOn;

        if (!paused && pad.XPressed() && !career.job_active) {
            static const double distances[3] = {5000.0,15000.0,30000.0};
            static const double rewards[3] = {18000.0,55000.0,120000.0};
            career.startDelivery(truck.telemetry().odometer_m, truck.telemetry().damage,
                                 distances[missionType], rewards[missionType]);
        }

        bool careerChanged = false;
        if (!paused && pad.TrianglePressed()) {
            double fuel = truck.telemetry().fuel_l;
            careerChanged = career.refuel(fuel, 300.0, 20.0);
            if (careerChanged) truck.refuel(20.0);
        }
        if (!paused && pad.SquarePressed()) {
            double damage = truck.telemetry().damage;
            const bool repaired = career.repair(damage, 0.25);
            if (repaired) truck.repair(0.25);
            careerChanged = careerChanged || repaired;
        }

        input.engine_on = engineOn;
        input.clutch = pad.R1Held();
        input.throttle = (!paused && pad.R2Pressed())?0.85:0.0;
        input.brake = (!paused && pad.L2Pressed())?0.85:0.0;
        input.handbrake = !paused && pad.L1Held();
        input.steering = paused?0.0:(pad.DpadLeftHeld()?-0.65:(pad.DpadRightHeld()?0.65:0.0));
        if (!paused) truck.step(input,1.0/60.0);

        const gts2::Telemetry& t=truck.telemetry();
        const bool delivered = career.update(t.odometer_m, t.damage);
        if (delivered || careerChanged || frame % 300 == 0) saveCareer(career,truck);

        const Color bg={12,18,28}, panel={27,38,54}, cyan={32,190,220};
        const Color green={65,205,130}, orange={235,155,55}, white={225,232,240};
        const Color red={220,65,70};
        scene.FrameBufferFill(bg);
        world.Render(scene,t,cameraMode);

        // Instrument and career panel. Labels are represented by fixed visual gauges.
        scene.DrawRectangle(1300,90,500,970,panel);
        scene.DrawRectangle(1300,90,500,12,cyan);
        drawNumber(scene,1360,155,static_cast<unsigned>(std::abs(t.speed_mps)*3.6),3,1,white);
        drawBar(scene,1360,220,380,68,std::abs(t.speed_mps)*3.6/120.0,green);
        drawNumber(scene,1360,275,static_cast<unsigned>(t.rpm),4,1,white);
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
        // Three illuminated blocks indicate the selected delivery contract.
        for(int m=0;m<3;++m)
            scene.DrawRectangle(1360+m*58,910,42,8,(missionType==m)?cyan:Color{65,75,88});
        // Camera mode indicator: one, two or three illuminated bars.
        for(int c=0;c<4;++c)
            scene.DrawRectangle(1650+c*22,115,14,22,(cameraMode==c)?cyan:Color{65,75,88});
        drawNumber(scene,1360,975,static_cast<unsigned>(career.money),6,1,white);
        drawBar(scene,1360,1015,380,18,career.money/100000.0,green);
        scene.DrawRectangle(1360,1045,380,8,white);
        scene.DrawRectangle(1360,1045,static_cast<int>(380.0*(engineOn?1.0:0.0)),8,engineOn?green:red);
        // R1 clutch indicator: full bar means clutch pedal is held down.
        scene.DrawRectangle(1360,1062,380,6,{65,75,88});
        if (pad.R1Held()) scene.DrawRectangle(1360,1062,380,6,cyan);

        if (paused) {
            const Color shade={8,12,20}, border={45,185,215};
            scene.DrawRectangle(480,300,960,420,shade);
            scene.DrawRectangle(480,300,960,12,border);
            scene.DrawRectangle(650,420,80,180,white);
            scene.DrawRectangle(790,420,80,180,white);
            scene.DrawRectangle(1040,420,250,18,border);
            scene.DrawRectangle(1040,465,190,18,white);
            scene.DrawRectangle(1040,510,220,18,white);
            scene.DrawRectangle(1040,555,160,18,white);
            scene.DrawRectangle(650,650,620,8,green);
        }

        scene.SubmitFlip(frame);
        scene.FrameWait(frame);
        scene.FrameBufferSwap();
        ++frame;
    }
}
