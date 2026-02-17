// egl_context.cpp
#include "egl_context.h"

#include <windows.h>
#include <stdio.h>

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

// Opaque context structure
struct EGLContextHandle {
    HMODULE    egl_lib;
    HMODULE    gles_lib;
    EGLDisplay display;
    EGLSurface surface;
    EGLContext context;
};

EGLContextHandle* egl_create_context(void)
{
    HMODULE egl_lib  = LoadLibraryA("libEGL.dll");
    HMODULE gles_lib = LoadLibraryA("libGLESv2.dll");
    if (!egl_lib || !gles_lib) {
        fprintf(stderr, "Missing EGL/GLES DLLs\n");
        if (egl_lib)  FreeLibrary(egl_lib);
        if (gles_lib) FreeLibrary(gles_lib);
        return nullptr;
    }

    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY || !eglInitialize(display, nullptr, nullptr)) {
        fprintf(stderr, "EGL display/init failed\n");
        FreeLibrary(egl_lib);
        FreeLibrary(gles_lib);
        return nullptr;
    }

    EGLConfig config;
    EGLint num_configs = 0;
    EGLint config_attribs[] = {
        EGL_SURFACE_TYPE,    EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_NONE
    };

    if (!eglChooseConfig(display, config_attribs, &config, 1, &num_configs) || num_configs == 0) {
        config_attribs[3] = EGL_OPENGL_ES2_BIT;
        if (!eglChooseConfig(display, config_attribs, &config, 1, &num_configs) || num_configs == 0) {
            eglTerminate(display);
            FreeLibrary(egl_lib);
            FreeLibrary(gles_lib);
            return nullptr;
        }
    }

    EGLint pbuffer_attribs[] = {
        EGL_WIDTH,  1,
        EGL_HEIGHT, 1,
        EGL_NONE
    };

    EGLSurface surface = eglCreatePbufferSurface(display, config, pbuffer_attribs);
    if (surface == EGL_NO_SURFACE) {
        eglTerminate(display);
        FreeLibrary(egl_lib);
        FreeLibrary(gles_lib);
        return nullptr;
    }

    EGLint context_attribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE
    };

    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, context_attribs);
    if (context == EGL_NO_CONTEXT) {
        context_attribs[1] = 2;
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, context_attribs);
        if (context == EGL_NO_CONTEXT) {
            eglDestroySurface(display, surface);
            eglTerminate(display);
            FreeLibrary(egl_lib);
            FreeLibrary(gles_lib);
            return nullptr;
        }
    }

    if (!eglMakeCurrent(display, surface, surface, context)) {
        eglDestroyContext(display, context);
        eglDestroySurface(display, surface);
        eglTerminate(display);
        FreeLibrary(egl_lib);
        FreeLibrary(gles_lib);
        return nullptr;
    }

    return new EGLContextHandle{
        egl_lib, gles_lib, display, surface, context
    };
}

void egl_destroy_context(EGLContextHandle* ctx)
{
    if (!ctx) return;

    eglMakeCurrent(ctx->display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(ctx->display, ctx->context);
    eglDestroySurface(ctx->display, ctx->surface);
    eglTerminate(ctx->display);

    FreeLibrary(ctx->egl_lib);
    FreeLibrary(ctx->gles_lib);

    delete ctx;
}

void* egl_get_proc_address(const char* name)
{
    // First try EGL
    void* proc = (void*)eglGetProcAddress(name);
    if (proc) return proc;

    // Fallback: core symbols in libGLESv2.dll (Windows / ANGLE)
    static HMODULE gles = LoadLibraryA("libGLESv2.dll");
    if (gles) {
        proc = (void*)GetProcAddress(gles, name);
    }
    return proc;
}
