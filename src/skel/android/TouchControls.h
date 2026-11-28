//
// On-screen virtual gamepad state for Android, fed from TouchControlsView.java
// over JNI and consumed once per frame by CaptureTouchPad() in skel/sdl2/sdl2.cpp.
//

#ifndef RE3_TOUCHCONTROLS_H
#define RE3_TOUCHCONTROLS_H

#if defined ANDROID

struct TouchPadState
{
	// Movement / camera sticks, normalized -1..1 (same convention a real
	// gamepad's axes are converted to before being applied to CControllerState).
	float leftX, leftY;
	float rightX, rightY;

	// Everything below mirrors a real gamepad's digital buttons, using the
	// game's actual default PS2-style bindings for a 16-button pad (see
	// CControllerConfigManager::InitDefaultControlConfigJoyPad() in
	// ControllerConfig.cpp -- this is not a guess):
	//   Circle    = fire weapon
	//   Cross     = accelerate (vehicle) / sprint (on foot)
	//   Square    = brake (vehicle) / jump (on foot)
	//   Triangle  = enter / exit vehicle
	//   L1        = center camera behind player / change radio station
	//   R1        = handbrake / lock target (aim)
	//   L2        = cycle weapon left / look left (vehicle)
	//   R2        = cycle weapon right / look right (vehicle)
	//   Select    = change camera view
	//   L3        = horn
	//   R3        = look behind / toggle submissions
	//   Start     = pause
	//   D-Pad     = frontend/menu navigation (GO_FORWARD/BACK/LEFT/RIGHT)
	bool circle, cross, square, triangle;
	bool leftShoulder1, rightShoulder1; // L1, R1
	bool leftShoulder2, rightShoulder2; // L2, R2
	bool select, start;
	bool leftStickClick, rightStickClick; // L3, R3
	bool dpadUp, dpadDown, dpadLeft, dpadRight;

	// Frontend menus support real mouse hover/click (CMenuManager::CheckHover(),
	// see cursorCB() in skel/sdl2/sdl2.cpp for the desktop equivalent this
	// mirrors) -- letting a tap on a menu item work directly, instead of only
	// through the D-Pad. Screen-pixel coordinates, same space as a real
	// SDL_MOUSEMOTION event. Only applied while a menu is active.
	float menuMouseX, menuMouseY;
	bool menuMouseDown;
};

extern TouchPadState g_TouchState;

// Swipe-to-look. The Java side adds finger movement as it happens, already
// converted to "mouse counts" (see LOOK_SENSITIVITY in TouchControlsView.java);
// the game thread drains the total since its last frame once per frame.
// +X = swipe right, +Y = swipe down (same as a real mouse).
//
// On foot the result comes back as mouse deltas: the game's own mouse camera
// and free-aim code take per-frame deltas directly, which is frame-rate
// independent and has none of the dead zones the stick path applies
// (LookAroundLeftRight/UpDown ignore small stick values entirely).
// In a vehicle the camera reads the raw right stick, so it comes back as a
// -1..1 stick deflection instead. Whichever one doesn't apply is zero.
void TouchGetLook(float &mouseX, float &mouseY, float &stickX, float &stickY);

// Cheat codes typed on the on-screen keyboard (see the KEY button in
// TouchControlsView.java). Java queues letters from the UI thread; the game
// thread feeds them to the same cheat matcher the PC keyboard uses, once per
// frame.
void TouchProcessCheatQueue(void);

#endif

#endif //RE3_TOUCHCONTROLS_H
