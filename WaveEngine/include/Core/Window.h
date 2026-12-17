#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Core/Input.h"

namespace Wave {

class Window {
public:
	Window(int widthInt, int heightInt, const char* title);
	~Window();

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;
	Window(Window&&) = delete;
	Window& operator=(Window&&) = delete;

	bool shouldClose();
	void swapBuffers();

	// ==== Getters ====
	int getWidth() const;
	int getHeight() const;
	Input& GetInput() { return input; }

	// ==== Setters ====
	void setWindowTitle(const char* newTitle);
	void SetCursorCaptured(bool captured);
	 
	GLFWwindow* getNativeWindow() const { return glfwWindow; }

private:
	GLFWwindow* glfwWindow = nullptr;
	Input input;
	int width;
	int height;

	static void FramebufferSizeCallback(GLFWwindow* glfwWindow, int width, int height);
	static void KeyCallback(GLFWwindow* handle, int key, int scancode, int action, int mods);
	static void MouseButtonCallback(GLFWwindow* handle, int mouseButton, int action, int mods);
	static void CursorPosCallback(GLFWwindow* handle, double x, double y);
	static void MouseWheelCallback(GLFWwindow* handle, double xOffset, double yOffset);
};

} // namespace Wave
