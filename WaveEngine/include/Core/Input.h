#pragma once

#include "Core/InputCodes.h"

namespace Wave {

class Input {
	friend class Window;

public:

	Input();

	/*
	KEYBOARD
	*/

	bool keyHeld(KeyCode key) const;
	bool keyWentUp(KeyCode key) const;
	bool keyWentDown(KeyCode key) const;

	/*
	MOUSE
	*/

	bool mouseButtonHeld(MouseButtonCode button) const;
	bool mouseButtonWentUp(MouseButtonCode button) const;
	bool mouseButtonWentDown(MouseButtonCode button) const;

	double getMouseX() const;
	double getMouseY() const;

	double getDX() const;
	double getDY() const;

	double getScrollDX() const;
	double getScrollDY() const;

private:

	struct ButtonState {
		bool held = false;
		bool pressed = false;
		bool released = false;
	};
	static void UpdateButtonState(ButtonState& state, bool pressed);

	/*
	KEYBOARD
	*/
	void OnKey(KeyCode key, bool pressed);

	ButtonState keys[Key::Count]{};

	/*
	MOUSE
	*/
	void OnCursorPosition(double x, double y);
	void OnMouseButton(MouseButtonCode button, bool pressed);
	void OnMouseWheel(double xOffset, double yOffset);

	double x = 0.0;
	double y = 0.0;

	double lastX = 0.0;
	double lastY = 0.0;

	double dx = 0.0;
	double dy = 0.0;

	double scrollDX = 0.0;
	double scrollDY = 0.0;

	bool firstMouse = true;

	ButtonState mouseButtons[MouseButton::Count]{};

	// Reset Functions
	void EndFrame();
	void ResetMouseMovement();
};

} // namespace Wave
