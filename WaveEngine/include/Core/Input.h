#pragma once

#include<glad/glad.h>
#include<GLFW/glfw3.h>

namespace Wave {

class Input
{
public:

	Input();

	/*
	KEYBOARD
	*/

	// Key state callback
	void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

	// accessors
	bool keyHeld(int key) const;
	bool keyWentUp(int key) const;
	bool keyWentDown(int key) const;

	/*
	MOUSE
	*/

	void cursorPosCallback(GLFWwindow* window, double _x, double _y);
	void mouseButtonCallback(GLFWwindow* window, int mouseButton, int action, int mods);
	void mouseWheelCallback(GLFWwindow* window, double xOffset, double yOffset);

	double getMouseX() const;
	double getMouseY() const;

	double getDX() const;
	double getDY() const;

	double getScrollDX() const;
	double getScrollDY() const;

	bool mouseButtonHeld(int mouseButton) const;
	bool mouseButtonWentUp(int mouseButton) const;
	bool mouseButtonWentDown(int mouseButton) const;

	//
	void EndFrame();
	void ResetMouseMovement();

private:
	// Key Counts
	static constexpr int KEY_COUNT = GLFW_KEY_LAST + 1;
	static constexpr int MOUSE_BUTTON_COUNT = GLFW_MOUSE_BUTTON_LAST + 1;

	struct ButtonState {
		bool held = false;
		bool pressed = false;
		bool released = false;
	};
	static void UpdateButtonState(ButtonState& state, int action);

	/*
	KEYBOARD
	*/

	ButtonState keys[KEY_COUNT]{};

	/*
	MOUSE
	*/

	double x = 0.0;
	double y = 0.0;

	double lastX = 0.0;
	double lastY = 0.0;

	double dx = 0.0;
	double dy = 0.0;

	double scrollDX = 0.0;
	double scrollDY = 0.0;

	bool firstMouse = true;

	ButtonState mouseButtons[MOUSE_BUTTON_COUNT]{};
};

} // namespace Wave
