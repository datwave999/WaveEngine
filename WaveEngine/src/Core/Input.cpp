#include "Core/Input.h"

namespace Wave {

Input::Input() = default;

void Input::UpdateButtonState(ButtonState& state, bool pressed) {
	if (pressed && !state.held) {
		state.held = true;
		state.pressed = true;
	}
	else if (!pressed && state.held) {
		state.held = false;
		state.released = true;
	}
}

/*
KEYBOARD
*/

void Input::OnKey(KeyCode key, bool pressed) {
	if (key < 0 || key >= Key::Count) return;
	UpdateButtonState(keys[key], pressed);
}

// accessors
bool Input::keyHeld(KeyCode key) const {
	return IsAvailable(key) && keys[key].held;
}

bool Input::keyWentUp(KeyCode key) const {
	return IsAvailable(key) && keys[key].released;
}

bool Input::keyWentDown(KeyCode key) const {
	return IsAvailable(key) && keys[key].pressed;
}


/*
MOUSE
*/

void Input::OnCursorPosition(double cursorX, double cursorY) {
	x = cursorX;
	y = cursorY;

	if (firstMouse) {
		lastX = x;
		lastY = y;
		firstMouse = false;
	}

	dx += x - lastX;
	dy += lastY - y; // Invert Y so upward movement is positive.
	lastX = x;
	lastY = y;
}

void Input::OnMouseButton(MouseButtonCode mouseButton, bool pressed) {
	if (mouseButton >= MouseButton::Count) return;
	UpdateButtonState(mouseButtons[mouseButton], pressed);
}

void Input::OnMouseWheel(double xOffset, double yOffset) {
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
	return blocked.mouseMovement ? 0.0 : dx;
}

double Input::getDY() const {
	return blocked.mouseMovement ? 0.0 : dy;
}

double Input::getScrollDX() const {
	return blocked.scroll ? 0.0 : scrollDX;
}

double Input::getScrollDY() const {
	return blocked.scroll ? 0.0 : scrollDY;
}

bool Input::mouseButtonHeld(MouseButtonCode button) const {
	return IsAvailable(button) && mouseButtons[button].held;
}

bool Input::mouseButtonWentUp(MouseButtonCode button) const {
	return IsAvailable(button) && mouseButtons[button].released;
}

bool Input::mouseButtonWentDown(MouseButtonCode button) const {
	return IsAvailable(button) && mouseButtons[button].pressed;
}

/*
Consumption of Inputs
*/

void Input::UpdateConsumption() {
	blocked.keys |= pending.keys;
	blocked.mouseButtons |= pending.mouseButtons;
	blocked.mouseMovement |= pending.mouseMovement;
	blocked.scroll |= pending.scroll;
	pending = {};
}

bool Input::IsAvailable(KeyCode key) const {
	return key >= 0 && key < Key::Count && !blocked.keys[key];
}

bool Input::IsAvailable(MouseButtonCode button) const {
	return button < MouseButton::Count && !blocked.mouseButtons[button];
}

void Input::Consume(KeyCode key) {
	if (IsAvailable(key)) pending.keys.set(key);
}

void Input::Consume(MouseButtonCode button) {
	if (IsAvailable(button)) pending.mouseButtons.set(button);
}

void Input::ConsumeKeyboard() {
	pending.keys.set();
}

void Input::ConsumeMouseButtons() {
	pending.mouseButtons.set();
}

void Input::ConsumeMouseMovement() {
	pending.mouseMovement = true;
}

void Input::ConsumeScroll() {
	pending.scroll = true;
}

void Input::ConsumeMouse() {
	ConsumeMouseButtons();
	ConsumeMouseMovement();
	ConsumeScroll();
}

void Input::ConsumeAll() {
	ConsumeKeyboard();
	ConsumeMouse();
}

// Reset Functions

void Input::EndFrame() {
	blocked = {};
	pending = {};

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

} // namespace Wave
