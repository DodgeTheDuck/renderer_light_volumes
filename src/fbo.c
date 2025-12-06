#include "fbo.h"

bool fbo_create(Fbo* fbo, int width, int height)
{
    if (!fbo)
        return false;

    fbo->width = width;
    fbo->height = height;

    glGenFramebuffers(1, &fbo->id);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo->id);

    // color tex
    glGenTextures(1, &fbo->color_textures[0]);
    glBindTexture(GL_TEXTURE_2D, fbo->color_textures[0]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fbo->color_textures[0], 0);

    // depth tex
    glGenTextures(1, &fbo->depth_texture);
    glBindTexture(GL_TEXTURE_2D, fbo->depth_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, fbo->depth_texture, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        return false;
    }
    
    fbo->color_count = 1;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return true;
}

bool fbo_create_gbuffer(Fbo* fbo, int width, int height)
{
    if (!fbo) return false;

    fbo->width  = width;
    fbo->height = height;
    fbo->color_count = 3;

    glGenFramebuffers(1, &fbo->id);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo->id);

    // position buffer
    glGenTextures(1, &fbo->color_textures[0]);
    glBindTexture(GL_TEXTURE_2D, fbo->color_textures[0]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height,
                 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                           GL_TEXTURE_2D, fbo->color_textures[0], 0);

    // normal buffer
    glGenTextures(1, &fbo->color_textures[1]);
    glBindTexture(GL_TEXTURE_2D, fbo->color_textures[1]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height,
                 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1,
                           GL_TEXTURE_2D, fbo->color_textures[1], 0);

    // albedo/spec buffer
    glGenTextures(1, &fbo->color_textures[2]);
    glBindTexture(GL_TEXTURE_2D, fbo->color_textures[2]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2,
                           GL_TEXTURE_2D, fbo->color_textures[2], 0);
    
    GLenum attachments[3] = {
        GL_COLOR_ATTACHMENT0,
        GL_COLOR_ATTACHMENT1,
        GL_COLOR_ATTACHMENT2
    };
    glDrawBuffers(3, attachments);

    // depth tex
    glGenTextures(1, &fbo->depth_texture);
    glBindTexture(GL_TEXTURE_2D, fbo->depth_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
                 width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                           GL_TEXTURE_2D, fbo->depth_texture, 0);

    // verify
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        return false;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return true;
}


void fbo_bind(Fbo* fbo)
{
    glBindFramebuffer(GL_FRAMEBUFFER, fbo->id);
}

void fbo_unbind(void)
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void fbo_destroy(Fbo* fbo)
{
    if (!fbo) return;

    glDeleteFramebuffers(1, &fbo->id);
    glDeleteTextures(fbo->color_count, fbo->color_textures);
    glDeleteTextures(1, &fbo->depth_texture);
}
