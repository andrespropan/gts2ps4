#include "controller.h"
#include "log.h"

Controller::Controller() : pad(-1), userID(-1), prevButtonState(0), buttonState(0), padData{} {}
Controller::~Controller() {}

bool Controller::Init(int controllerUserID) {
    if (scePadInit() != 0) {
        DEBUGLOG << "[ERROR] scePadInit failed";
        return false;
    }
    if (controllerUserID < 0) {
        OrbisUserServiceInitializeParams param{};
        param.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;
        if (sceUserServiceInitialize(&param) < 0 ||
            sceUserServiceGetInitialUser(&userID) < 0) {
            DEBUGLOG << "[ERROR] Could not obtain initial user";
            return false;
        }
    } else {
        userID = controllerUserID;
    }
    pad = scePadOpen(userID, 0, 0, NULL);
    if (pad < 0) {
        DEBUGLOG << "[ERROR] scePadOpen failed";
        return false;
    }
    return true;
}

bool Controller::Update() {
    if (pad < 0 || scePadReadState(pad, &padData) < 0) return false;
    setButtonState(padData.buttons);
    return true;
}

void Controller::setButtonState(int state) {
    prevButtonState = buttonState;
    buttonState = state;
}

bool Controller::CheckButtonsHeld(int mask) const {
    return (buttonState & mask) == mask;
}

bool Controller::CheckButtonsPressed(int mask) const {
    return (buttonState & mask) == mask && (prevButtonState & mask) != mask;
}

bool Controller::TrianglePressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_TRIANGLE); }
bool Controller::CirclePressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_CIRCLE); }
bool Controller::XPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_CROSS); }
bool Controller::SquarePressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_SQUARE); }
bool Controller::L1Pressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_L1); }
bool Controller::L1Held() const { return CheckButtonsHeld(ORBIS_PAD_BUTTON_L1); }
bool Controller::L2Pressed() const { return CheckButtonsHeld(ORBIS_PAD_BUTTON_L2); }
bool Controller::R1Pressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_R1); }
bool Controller::R1Held() const { return CheckButtonsHeld(ORBIS_PAD_BUTTON_R1); }
bool Controller::R2Pressed() const { return CheckButtonsHeld(ORBIS_PAD_BUTTON_R2); }
bool Controller::L3Pressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_L3); }
bool Controller::R3Pressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_R3); }
bool Controller::StartPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_OPTIONS); }
bool Controller::DpadUpPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_UP); }
bool Controller::DpadRightPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_RIGHT); }
bool Controller::DpadLeftHeld() const { return CheckButtonsHeld(ORBIS_PAD_BUTTON_LEFT); }
bool Controller::DpadRightHeld() const { return CheckButtonsHeld(ORBIS_PAD_BUTTON_RIGHT); }
bool Controller::DpadDownPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_DOWN); }
bool Controller::DpadLeftPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_LEFT); }
bool Controller::TouchpadPressed() const { return CheckButtonsPressed(ORBIS_PAD_BUTTON_TOUCH_PAD); }
