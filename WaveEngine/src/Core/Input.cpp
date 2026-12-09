#include "Core/Input.h"

namespace Wave {

Input::Input() = default;

void Input::EndFrame() {
	for (auto& key : keys) {
		key.pressed = false;
		key.released = false;
	}

	for (auto& mouseButton : mouseButtons) {
		mouseButton.pressed = false;
		mouseButton.released = false;
	}

	dx = 0.0;
	dy = 0.0;
	scrollDX = 0.0;
	scrollDY = 0.0;
}

void Input::ResetMouseMovement() {
	dx = 0.0;
	dy = 0.0;
	firstMouse = true;
}

void Input::UpdateButtonState(ButtonState& state, int action) {
	if (action == GLFW_PRESS && !state.held) {
		state.held = true;
		state.pressed = true;
	}
	else if (action == GLFW_RELEASE && state.held) {
		state.held = false;
		state.released = true;
	}
}

/*
KEYBOARD
*/


// Key state callback
void Input::keyCallback(GLFWwindow*, int key, int, int action, int) {
	if (key < 0 || key >= KEY_COUNT) return;
	UpdateButtonState(keys[key], action);
}

// accessors
bool Input::keyHeld(int key) const {
	if (key < 0 || key >= KEY_COUNT) return false;
	return keys[key].held;
}

bool Input::keyWentUp(int key) const {
	if (key < 0 || key >= KEY_COUNT) return false;
	return keys[key].released;
}

bool Input::keyWentDown(int key) const {
	if (key < 0 || key >= KEY_COUNT) return false;
	return keys[key].pressed;
}


/*
MOUSE
*/

void Input::cursorPosCallback(GLFWwindow*, double _x, double _y) {
	x = _x;
	y = _y;

	if (firstMouse) {
		lastX = x;
		lastY = y;
		firstMouse = false;
	}

	dx += x - lastX;
	dy += lastY - y; // invertex as topleft is 0,0
	lastX = x;
	lastY = y;
}

void Input::mouseButtonCallback(GLFWwindow*, int mouseButton, int action, int) {
	if (mouseButton < 0 || mouseButton >= MOUSE_BUTTON_COUNT) return;
	UpdateButtonState(mouseButtons[mouseButton], action);
}

void Input::mouseWheelCallback(GLFWwindow*, double xOffset, double yOffset) {
	scrollDX += xOffset;
	scrollDY += yOffset;
}

double Input::getMouseX() const {
	return x;
}
double Input::getMouseY() const {
	return y;
}

double Input::getDX() const {
	return dx;
}

double Input::getDY() const {
	return dy;
}

double Input::getScrollDX() const {
	return scrollDX;
}

double Input::getScrollDY() const {
	return scrollDY;
}

bool Input::mouseButtonHeld(int mouseButton) const {
	if (mouseButton < 0 || mouseButton >= MOUSE_BUTTON_COUNT) return false;
	return mouseButtons[mouseButton].held;
}

bool Input::mouseButtonWentUp(int mouseButton) const {
	if (mouseButton < 0 || mouseButton >= MOUSE_BUTTON_COUNT) return false;
	return mouseButtons[mouseButton].released;
}

bool Input::mouseButtonWentDown(int mouseButton) const {
	if (mouseButton < 0 || mouseButton >= MOUSE_BUTTON_COUNT) return false;
	return mouseButtons[mouseButton].pressed;
}

} // namespace Wave
