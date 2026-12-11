#include <time.h>
#include "../src/vehicle.hpp"
#include "render/graphics.h"
#include "controller.h"
#include <sstream>
#include <unistd.h>

std::stringstream debugLogStream;

static void drawBar(Scene2D& scene, int x, int y, int width, int height, double value, Color fill) {
    const Color frame = {80,90,105}, empty = {24,31,42};
    if (value < 0) value = 0;
    if (value > 1) value = 1;
    scene.DrawRectangle(x,y,width,height,frame);
    scene.DrawRectangle(x+4,y+4,width-8,height-8,empty);
    int w = static_cast<int>((width-8)*value);
    if (w > 0) scene.DrawRectangle(x+4,y+4,w,height-8,fill);
}

int main() {
    gts2::Vehicle truck;
    Controller pad;
    if (!pad.Init(-1)) for (;;) usleep(1000000);

    gts2::Input input;
    input.gear=1;
    input.clutch=true;
    for (int i=0;i<100;++i) truck.step(input,0.02);

    Scene2D scene(1920,1080,4);
    if (!scene.Init(0xC000000,2)) for (;;) usleep(1000000);
    scene.SetActiveFrameBuffer(0);
    bool engineOn = true;
    int frame=0;

    for (;;) {
        pad.Update();
        if (pad.DpadUpPressed() && input.gear < 8) ++input.gear;
        if (pad.DpadDownPressed() && input.gear > -1) --input.gear;
        if (pad.CirclePressed()) engineOn = !engineOn;

        input.engine_on = engineOn;
        input.clutch = false;
        input.throttle = pad.R2Pressed()?0.85:0.0;
        input.brake = pad.L2Pressed()?0.85:0.0;
        input.handbrake = pad.L1Held();
        input.steering = pad.DpadLeftPressed()?-0.65:(pad.DpadRightPressed()?0.65:0.0);
        truck.step(input,1.0/60.0);

        const gts2::Telemetry& t=truck.telemetry();
        const Color bg={12,18,28}, panel={27,38,54}, cyan={32,190,220};
        const Color green={65,205,130}, orange={235,155,55}, white={225,232,240};
        const Color red={220,65,70};
        scene.FrameBufferFill(bg);
        scene.DrawRectangle(0,0,1920,14,cyan);
        scene.DrawRectangle(120,100,1680,880,panel);
        scene.DrawRectangle(820,220,280,470,{18,25,35});
        for(int y=240;y<660;y+=100) scene.DrawRectangle(955,y,10,52,white);

        double speedNorm=std::abs(t.speed_mps)*3.6/120.0;
        double rpmNorm=(t.rpm-650.0)/1950.0;
        drawBar(scene,220,250,500,64,speedNorm,green);
        drawBar(scene,220,365,500,64,rpmNorm,orange);
        drawBar(scene,220,520,500,48,(t.engine_temp_c-20.0)/130.0,red);
        drawBar(scene,220,625,500,48,t.damage,red);

        scene.DrawRectangle(1240,250,400,300,{16,25,37});
        const Color gearColor = t.gear < 0 ? red : (t.gear == 0 ? orange : cyan);
        int gearBars = t.gear < 0 ? 1 : (t.gear == 0 ? 0 : t.gear);
        for(int i=0;i<gearBars && i<8;++i)
            scene.DrawRectangle(1280+i*38,360,25,100,gearColor);
        if (t.gear < 0) scene.DrawRectangle(1280,480,25,18,red);
        if (t.gear == 0) scene.DrawRectangle(1280,480,25,18,orange);

        drawBar(scene,1240,610,400,46,t.fuel_l/300.0,green);
        scene.DrawRectangle(1240,710,400,8,white);
        scene.DrawRectangle(1240,710,static_cast<int>(400.0*(engineOn?1.0:0.0)),8,engineOn?green:red);

        scene.SubmitFlip(frame);
        scene.FrameWait(frame);
        scene.FrameBufferSwap();
        ++frame;
    }
}
