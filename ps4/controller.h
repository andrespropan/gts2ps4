#include <orbis/Pad.h>
#include <orbis/UserService.h>

#ifndef CONTROLLER_H
#define CONTROLLER_H

class Controller {
    int pad;
    int userID;
    int prevButtonState;
    int buttonState;
    OrbisPadData padData;
    void setButtonState(int state);
public:
    Controller();
    ~Controller();
    bool Init(int controllerUserID);
    bool Update();
    bool CheckButtonsPressed(int stateToCheck) const;
    bool CheckButtonsHeld(int stateToCheck) const;

    bool TrianglePressed() const;
    bool CirclePressed() const;
    bool XPressed() const;
    bool SquarePressed() const;
    bool L1Pressed() const;
    bool L1Held() const;
    bool L2Pressed() const;
    bool R1Pressed() const;
    bool R1Held() const;
    bool R2Pressed() const;
    bool L3Pressed() const;
    bool R3Pressed() const;
    bool StartPressed() const;
    bool DpadUpPressed() const;
    bool DpadRightPressed() const;
    bool DpadLeftHeld() const;
    bool DpadRightHeld() const;
    bool DpadDownPressed() const;
    bool DpadLeftPressed() const;
    bool TouchpadPressed() const;
};

#endif
