#pragma once

#include<glad/glad.h>

namespace Wave {

class Buffer
{
public:
	Buffer() = default;
	Buffer(GLenum type, GLsizeiptr size, const void* data, GLenum drawType);

	// Delete implicit copying since Buffer owns an OpenGL resource
	Buffer(const Buffer&) = delete;
	Buffer& operator=(const Buffer&) = delete;

	void bind() const;
	void unbind() const;

	// Update existing buffer data (for UBOs)
	void bindBase(GLuint index) const;
	void updateData(GLintptr offset, GLsizeiptr size, const void* data) const;

	// Getters
	GLuint getBufferID() const { return bufferID; }
	GLenum getBufferType() const { return bufferType; }

	~Buffer();

private:
	GLuint bufferID = 0;
	GLenum bufferType = GL_FALSE;
	GLsizeiptr bufferSize = 0;
};

} // namespace Wave
