// gl_egl_query.cpp
#include <windows.h>
#include <stdio.h>

// Proper C linkage for EGL/GLES (critical for C++)
extern "C" {
    #include "EGL/egl.h"
    #include "GLES3/gl3.h"  // GLES3 core API
}

// Helper macro to load functions safely
#define LOAD_EGL_FUNC(name) \
    auto name = (decltype(::name)*)GetProcAddress(eglLib, #name); \
    if (!name) { fprintf(stderr, "Missing EGL function: %s\n", #name); return 1; }

#define LOAD_GLES_FUNC(name) \
    auto name = (decltype(::name)*)GetProcAddress(glesLib, #name); \
    if (!name) { fprintf(stderr, "Missing GLES function: %s\n", #name); return 1; }

int main() {
    // Load ANGLE DLLs from current directory
    HMODULE eglLib = LoadLibraryA("libEGL.dll");
    HMODULE glesLib = LoadLibraryA("libGLESv2.dll");  // Yes, this DLL supports GLES3 too
    if (!eglLib || !glesLib) {
        fprintf(stderr, "ERROR: Missing libEGL.dll or libGLESv2.dll in current directory\n");
        fprintf(stderr, "Hint: Copy from Chrome: C:\\Program Files\\Google\\Chrome\\Application\\<version>\\\n");
        return 1;
    }

    // Load required EGL functions
    LOAD_EGL_FUNC(eglGetDisplay);
    LOAD_EGL_FUNC(eglInitialize);
    LOAD_EGL_FUNC(eglChooseConfig);
    LOAD_EGL_FUNC(eglCreatePbufferSurface);
    LOAD_EGL_FUNC(eglCreateContext);
    LOAD_EGL_FUNC(eglMakeCurrent);
    LOAD_EGL_FUNC(eglQueryString);

    // Load required GLES3 functions
    LOAD_GLES_FUNC(glGetIntegerv);

    // Create EGL display
    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) { fprintf(stderr, "eglGetDisplay failed\n"); return 1; }
    EGLint major, minor;
    if (!eglInitialize(display, &major, &minor)) { fprintf(stderr, "eglInitialize failed\n"); return 1; }
    printf("EGL %d.%d\n", major, minor);

    // Request GLES3-capable config
    EGLint configAttribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,  // Requires EGL_KHR_create_context
        EGL_NONE
    };
    EGLConfig config;
    EGLint numConfigs;
    if (!eglChooseConfig(display, configAttribs, &config, 1, &numConfigs) || numConfigs == 0) {
        // Fallback to GLES2 bit if extension not supported (ANGLE usually supports both)
        configAttribs[3] = EGL_OPENGL_ES2_BIT;
        if (!eglChooseConfig(display, configAttribs, &config, 1, &numConfigs) || numConfigs == 0) {
            fprintf(stderr, "eglChooseConfig failed (no GLES2/3 config)\n");
            return 1;
        }
    }

    // Create 1x1 pbuffer surface (headless)
    EGLint pbufferAttribs[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    EGLSurface surface = eglCreatePbufferSurface(display, config, pbufferAttribs);
    if (surface == EGL_NO_SURFACE) { fprintf(stderr, "eglCreatePbufferSurface failed\n"); return 1; }

    // Create GLES3 context
    EGLint contextAttribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,  // ← Request GLES3
        EGL_NONE
    };
    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttribs);
    if (context == EGL_NO_CONTEXT) {
        fprintf(stderr, "Warning: GLES3 context failed, falling back to GLES2\n");
        contextAttribs[1] = 2;
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttribs);
        if (context == EGL_NO_CONTEXT) {
            fprintf(stderr, "eglCreateContext failed (GLES2/3)\n");
            return 1;
        }
    }

    if (!eglMakeCurrent(display, surface, surface, context)) {
        fprintf(stderr, "eglMakeCurrent failed\n");
        return 1;
    }

    // Query GLES3 limits
    GLint maxFragmentUnits = 0;
    GLint maxCombinedUnits = 0;
    GLint maxVertexUnits = 0;

    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxFragmentUnits);
    glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxCombinedUnits);
    glGetIntegerv(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS, &maxVertexUnits);

    printf("\nGLES3 Texture Limits:\n");
    printf("  GL_MAX_TEXTURE_IMAGE_UNITS (fragment): %d\n", maxFragmentUnits);
    printf("  GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS:     %d\n", maxVertexUnits);
    printf("  GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS:   %d\n", maxCombinedUnits);

    // Cleanup
    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    FreeLibrary(glesLib);
    FreeLibrary(eglLib);
    return 0;
}