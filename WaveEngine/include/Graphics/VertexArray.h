#pragma once

#include<glad/glad.h>

#include "Graphics/Buffer.h"

namespace Wave {

class VertexArray
{
public:
	VertexArray();

	VertexArray(const VertexArray&) = delete;
	VertexArray& operator=(const VertexArray&) = delete;

	void addVertexBuffer(const Buffer& VBO, GLuint location, GLint size, GLenum type, GLsizei stride, int offset);
	void setIndexBuffer(const Buffer& EBO);

	void bind() const;
	void unbind() const;

	GLuint getID() const { return vaoID; }

	~VertexArray();

private:
	GLenum vaoID = 0;
};

} // namespace Wave
