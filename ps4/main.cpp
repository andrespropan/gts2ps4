#include <time.h>
#include "../src/vehicle.hpp"
#include "render/graphics.h"
#include "controller.h"
#include <sstream>
#include <unistd.h>

std::stringstream debugLogStream;

static void drawBar(Scene2D& scene, int x, int y, int width, int height, double value, Color fill) {
    const Color frame = {80,90,105}, empty = {24,31,42};
    if (value < 0) value = 0; if (value > 1) value = 1;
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
    input.gear=1; input.clutch=true;
    for (int i=0;i<100;++i) truck.step(input,0.02);

    Scene2D scene(1920,1080,4);
    if (!scene.Init(0xC000000,2)) for (;;) usleep(1000000);
    scene.SetActiveFrameBuffer(0);
    int frame=0;
    for (;;) {
        input.clutch=false;
        input.throttle=pad.R2Pressed()?0.85:0.0;
        input.brake=pad.L2Pressed()?0.85:0.0;
        input.steering=pad.DpadLeftPressed()?-0.65:(pad.DpadRightPressed()?0.65:0.0);
        if (pad.DpadUpPressed() && input.gear<3) ++input.gear;
        if (pad.DpadDownPressed() && input.gear>1) --input.gear;
        truck.step(input,1.0/60.0);
        const gts2::Telemetry& t=truck.telemetry();
        const Color bg={12,18,28}, panel={27,38,54}, cyan={32,190,220};
        const Color green={65,205,130}, orange={235,155,55}, white={225,232,240};
        scene.FrameBufferFill(bg);
        scene.DrawRectangle(0,0,1920,14,cyan);
        scene.DrawRectangle(120,130,1680,820,panel);
        scene.DrawRectangle(820,250,280,470,{18,25,35});
        for(int y=270;y<690;y+=100) scene.DrawRectangle(955,y,10,52,white);
        double speedNorm=t.speed_mps*3.6/120.0;
        double rpmNorm=(t.rpm-650.0)/1950.0;
        drawBar(scene,220,300,500,64,speedNorm,green);
        drawBar(scene,220,420,500,64,rpmNorm,orange);
        scene.DrawRectangle(1240,300,330,250,{16,25,37});
        int gearBars=t.gear>0?t.gear:1;
        for(int i=0;i<gearBars && i<10;++i) scene.DrawRectangle(1280+i*25,390,16,90,cyan);
        drawBar(scene,1240,620,330,46,t.fuel_l/300.0,green);
        scene.DrawRectangle(220,620,500,5,white);
        scene.DrawRectangle(220,620,static_cast<int>(500.0*(speedNorm>1?1:speedNorm)),5,cyan);
        scene.SubmitFlip(frame);
        scene.FrameWait(frame);
        scene.FrameBufferSwap();
        ++frame;
    }
}
