// main.cpp - GLES capability query (pure usage)
#include <stdio.h>

#include <GLES3/gl3.h>

#include "egl_context.h"

// Correct GLES function pointer type
typedef void (*PFNGLGETINTEGERVPROC)(GLenum pname, GLint* data);

int main(void)
{
    EGLContextHandle* ctx = egl_create_context();
    if (!ctx) return 1;

    PFNGLGETINTEGERVPROC glGetIntegervPtr =
        (PFNGLGETINTEGERVPROC)egl_get_proc_address("glGetIntegerv");

    if (!glGetIntegervPtr) {
        fprintf(stderr, "Failed to load glGetIntegerv\n");
        egl_destroy_context(ctx);
        return 1;
    }

    GLint fragment_units = 0;
    GLint vertex_units   = 0;
    GLint combined_units = 0;

    glGetIntegervPtr(GL_MAX_TEXTURE_IMAGE_UNITS, &fragment_units);
    glGetIntegervPtr(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS, &vertex_units);
    glGetIntegervPtr(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &combined_units);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        fprintf(stderr, "GL error: 0x%x\n", err);
    }

    printf("GLES Texture Limits:\n");
    printf("  Fragment shader: %d\n", fragment_units);
    printf("  Vertex shader:   %d\n", vertex_units);
    printf("  Combined total:  %d\n", combined_units);

    egl_destroy_context(ctx);
    return 0;
}
