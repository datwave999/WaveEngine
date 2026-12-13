#include "Core/Window.h"
#include <iostream>

namespace Wave {

Window::Window(int widthInt, int heightInt, const char* title) : width(widthInt), height(heightInt)
{
	// OpenGL version 4.6
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);

	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Compatibility with MacOS
#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	//Creating window
	glfwWindow = glfwCreateWindow(width, height, title, NULL, NULL);
	if (glfwWindow == nullptr) {
		std::cout << "Could not create window." << std::endl;
		return;
	}

	// Tie this C++ Window instance to the GLFWwindow (Helps get window* ptr through GLFWwindow*)
	glfwSetWindowUserPointer(glfwWindow, this);

	// Set this window's context to the current OpenGL context
	glfwMakeContextCurrent(glfwWindow);

	// Initialize GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		glfwDestroyWindow(glfwWindow);
		glfwWindow = nullptr;
		return;
	}

	glViewport(0, 0, width, height);

	// Route GLFW events to this window's input.
	glfwSetKeyCallback(glfwWindow, KeyCallback);
	glfwSetMouseButtonCallback(glfwWindow, MouseButtonCallback);
	glfwSetCursorPosCallback(glfwWindow, CursorPosCallback);
	glfwSetScrollCallback(glfwWindow, MouseWheelCallback);

	// Callback to handle resizing
	glfwSetFramebufferSizeCallback(glfwWindow, FramebufferSizeCallback);
}

bool Window::shouldClose() {
	return glfwWindowShouldClose(glfwWindow);
}

void Window::swapBuffers() {
	glfwSwapBuffers(glfwWindow);
}

void Window::EndInputFrame() {
	input.EndFrame();
}

int Window::getWidth() const {
	return width;
}

int Window::getHeight() const {
	return height;
}

void Window::setWindowTitle(const char* newTitle)
{
	glfwSetWindowTitle(glfwWindow, newTitle);
}

void Window::SetCursorCaptured(bool captured) {
	const int cursorMode = captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL;
	if (glfwWindow == nullptr || glfwGetInputMode(glfwWindow, GLFW_CURSOR) == cursorMode) {
		return;
	}

	glfwSetInputMode(glfwWindow, GLFW_CURSOR, cursorMode);
	input.ResetMouseMovement();
}

void Window::KeyCallback(GLFWwindow* handle, int key, int, int action, int) {
	if (action != GLFW_PRESS && action != GLFW_RELEASE) return;

	Window* myWindow = static_cast<Window*>(glfwGetWindowUserPointer(handle));
	if (myWindow != nullptr) {
		myWindow->input.OnKey(static_cast<KeyCode>(key), action == GLFW_PRESS);
	}
}

void Window::MouseButtonCallback(GLFWwindow* handle, int mouseButton, int action, int) {
	if (action != GLFW_PRESS && action != GLFW_RELEASE) return;

	Window* myWindow = static_cast<Window*>(glfwGetWindowUserPointer(handle));
	if (myWindow != nullptr) {
		myWindow->input.OnMouseButton(static_cast<MouseButtonCode>(mouseButton), action == GLFW_PRESS);
	}
}

void Window::CursorPosCallback(GLFWwindow* handle, double x, double y) {
	Window* myWindow = static_cast<Window*>(glfwGetWindowUserPointer(handle));
	if (myWindow != nullptr) {
		myWindow->input.OnCursorPosition(x, y);
	}
}

void Window::MouseWheelCallback(GLFWwindow* handle, double xOffset, double yOffset) {
	Window* myWindow = static_cast<Window*>(glfwGetWindowUserPointer(handle));
	if (myWindow != nullptr) {
		myWindow->input.OnMouseWheel(xOffset, yOffset);
	}
}


void Window::FramebufferSizeCallback(GLFWwindow* glfwWindow, int newWidth, int newHeight) {
	glViewport(0, 0, newWidth, newHeight);

	// get the window ptr (this ptr)
	Window* myWindow = static_cast<Window*>(glfwGetWindowUserPointer(glfwWindow));

	// update internal width and height variables
	if (myWindow != nullptr) {
		myWindow->width = newWidth;
		myWindow->height = newHeight;
	}
}

Window::~Window() {
	if (glfwWindow != nullptr) {
		glfwDestroyWindow(glfwWindow);
	}
}

} // namespace Wave
