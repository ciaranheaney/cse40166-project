#ifndef __UBO_HPP__
#define __UBO_HPP__

#include <cstddef>

#include "GLHeaders.hpp"

template <typename T, std::size_t N>
class UBO
{
	public:
		UBO(GLuint bindPoint = 0) : buffer{0}, bindingPoint{bindPoint}, data{}
		{
			glGenBuffers(1, &buffer);
			glBindBuffer(GL_UNIFORM_BUFFER, buffer);
			glBufferData(GL_UNIFORM_BUFFER, N * sizeof(T), nullptr, GL_DYNAMIC_DRAW);
			glBindBuffer(GL_UNIFORM_BUFFER, 0);
			glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, buffer);
		}

		~UBO()
		{
			if (buffer != 0) glDeleteBuffers(1, &buffer);
		}

		void set(std::size_t index, const T& value)
		{
			if (index >= N) return;

			data[index] = value;

			glBindBuffer(GL_UNIFORM_BUFFER, buffer);
			glBufferSubData(GL_UNIFORM_BUFFER, index * sizeof(T), sizeof(T), &data[index]);
			glBindBuffer(GL_UNIFORM_BUFFER, 0);
		}

		const T& get(std::size_t index) const 
		{ 
			return data[index]; 
		}

		GLuint getBindingPoint() const 
		{ 
			return bindingPoint; 
		}

	private:
		GLuint buffer;
		GLuint bindingPoint;
		T data[N];
};

#endif
