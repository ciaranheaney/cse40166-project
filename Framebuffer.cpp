#include "Framebuffer.hpp"

static const GLenum COLOR_ATTACHMENTS[10] = {
    GL_COLOR_ATTACHMENT0,
    GL_COLOR_ATTACHMENT0 + 1,
    GL_COLOR_ATTACHMENT0 + 2,
    GL_COLOR_ATTACHMENT0 + 3,
    GL_COLOR_ATTACHMENT0 + 4,
    GL_COLOR_ATTACHMENT0 + 5,
    GL_COLOR_ATTACHMENT0 + 6,
    GL_COLOR_ATTACHMENT0 + 7,
    GL_COLOR_ATTACHMENT0 + 8,
    GL_COLOR_ATTACHMENT0 + 9,
};

Framebuffer::Framebuffer(int count, int x, int y, bool useRBO)
    : FBO{0}, RBO{0}, width(x), height(y)
{
    if (count < 1) count = 1;
    if (count > 10) count = 10;

    glGenFramebuffers(1, &FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);

    textures.resize(count);
    glGenTextures(count, textures.data());

    for (int i = 0; i < count; ++i)
    {
        glBindTexture(GL_TEXTURE_2D, textures[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, x, y, 0, GL_RGBA, GL_FLOAT, NULL);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, textures[i], 0);
    }

    glDrawBuffers(count, COLOR_ATTACHMENTS);

    if (useRBO)
    {
        glGenRenderbuffers(1, &RBO);
        glBindRenderbuffer(GL_RENDERBUFFER, RBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, x, y);

        glFramebufferRenderbuffer(
            GL_FRAMEBUFFER,
            GL_DEPTH_STENCIL_ATTACHMENT,
            GL_RENDERBUFFER,
            RBO
        );
    }

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "Framebuffer is not complete.\n";

        if (RBO != 0) glDeleteRenderbuffers(1, &RBO);
        if (!textures.empty()) glDeleteTextures((GLsizei)textures.size(), textures.data());

        glDeleteFramebuffers(1, &FBO);

        FBO = 0;
        RBO = 0;
        textures.clear();
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


Framebuffer::~Framebuffer()
{
    if (RBO != 0) glDeleteRenderbuffers(1, &RBO);
    if (!textures.empty()) glDeleteTextures((GLsizei)textures.size(), textures.data());
    if (FBO != 0) glDeleteFramebuffers(1, &FBO);
}


bool Framebuffer::bind(int outputs) const
{
    if (FBO == 0)
    {
        std::cerr << "Tried to bind an invalid framebuffer.\n";
        return false;
    }

    if (getTextureCount() < outputs)
    {
        std::cerr << "FBO has " << getTextureCount() << " textures but shader writes " << outputs << ".\n";
        return false;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, FBO);
    setActiveOutputs(outputs);

    return true;
}


void Framebuffer::unbind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void Framebuffer::clear() const
{
    const GLfloat clearColor[] = {0.0f, 0.0f, 0.0f, 0.0f};

    for (int i = 0; i < (int)textures.size(); ++i)
    {
        glClearBufferfv(GL_COLOR, i, clearColor);
    }

    glClear(GL_DEPTH_BUFFER_BIT);
}


void Framebuffer::blitDepthToDefault() const
{
    glBindFramebuffer(GL_READ_FRAMEBUFFER, FBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

    glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_DEPTH_BUFFER_BIT, GL_NEAREST);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void Framebuffer::setActiveOutputs(int n) const
{
    if (n < 1) n = 1;
    if (n > (int)textures.size()) n = (int)textures.size();

    glDrawBuffers(n, COLOR_ATTACHMENTS);
}


int Framebuffer::getTextureCount() const
{
    return (int)textures.size();
}


GLuint Framebuffer::getTexture(int i) const
{
    if (i < 0 || i >= (int)textures.size()) return 0;

    return textures[i];
}


int Framebuffer::getWidth() const
{
    return width;
}


int Framebuffer::getHeight() const
{
    return height;
}