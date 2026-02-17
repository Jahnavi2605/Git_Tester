// egl_context.h - Minimal EGL context management API
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Opaque context handle
typedef struct EGLContextHandle EGLContextHandle;

// Create headless GLES context (GLES3 preferred, GLES2 fallback)
EGLContextHandle* egl_create_context(void);

// Destroy context and release all resources
void egl_destroy_context(EGLContextHandle* ctx);

// Get GLES / EGL function pointer by name
void* egl_get_proc_address(const char* name);

#ifdef __cplusplus
}
#endif
