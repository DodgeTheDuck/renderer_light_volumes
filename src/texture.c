#include "texture.h"
#include "assets.h"

bool texture_upload_from_png(Texture* texture, const char* filepath) {
    if (!texture) return false;
    texture->id = 0;
    texture->width = 0;
    texture->height = 0;

    // load image data from PNG file
    u32 width, height;
    byte* image_data = NULL;
    if (!asset_read_png(filepath, &width, &height, &image_data)) {
        return false; // failed
    }
    
    // upload to gpu
    glGenTextures(1, &texture->id);
    glBindTexture(GL_TEXTURE_2D, texture->id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    texture->width = width;
    texture->height = height;
    free(image_data);

    ASSERT_NO_GL_ERROR();

    return true;
}

void texture_destroy(Texture *texture)
{
    if (!texture || texture->id == 0)
        return;

    glDeleteTextures(1, &texture->id);
    texture->id = 0;
    texture->width = texture->height = 0;
}
