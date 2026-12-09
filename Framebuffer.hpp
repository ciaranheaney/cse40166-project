#ifndef __FRAMEBUFFER_HPP__
#define __FRAMEBUFFER_HPP__

#include <iostream>
#include <vector>

#include "GLHeaders.hpp"

class Framebuffer
{
    public:
        Framebuffer(int, int, int, bool = true);
        ~Framebuffer();

        Framebuffer(const Framebuffer&) = delete;
        Framebuffer& operator=(const Framebuffer&) = delete;

        bool bind(int) const;
        void unbind() const;
        void clear() const;
        void blitDepthToDefault() const;

        int getTextureCount() const;
        GLuint getTexture(int) const;

        int getWidth() const;
        int getHeight() const;

        enum Attachment { ALBEDO = 0, NORMAL = 1, POSITION = 2 };

    private:
        GLuint FBO;
        GLuint RBO;
        std::vector<GLuint> textures;

        int width;
        int height;

        void setActiveOutputs(int) const;
};

#endif