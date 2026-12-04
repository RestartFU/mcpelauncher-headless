#include "window_headless.h"
#include <game_window_manager.h>
#include <EGL/eglext.h>
#include <stdexcept>

static EGLDisplay headlessDisplay() {
    static EGLDisplay display = [] {
        auto getPlatformDisplay = (PFNEGLGETPLATFORMDISPLAYEXTPROC) eglGetProcAddress("eglGetPlatformDisplayEXT");
        EGLDisplay d = getPlatformDisplay ? getPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr) : EGL_NO_DISPLAY;
        if(d == EGL_NO_DISPLAY)
            throw std::runtime_error("EGL surfaceless platform not available (install Mesa's EGL)");
        if(!eglInitialize(d, nullptr, nullptr))
            throw std::runtime_error("eglInitialize failed");
        return d;
    }();
    return display;
}

HeadlessWindow::HeadlessWindow(const std::string& title, int width, int height, GraphicsApi api) : GameWindow(title, width, height, api), width(width), height(height), display(headlessDisplay()) {
    bool gles = api == GraphicsApi::OPENGL_ES2;
    eglBindAPI(gles ? EGL_OPENGL_ES_API : EGL_OPENGL_API);
    EGLint configAttribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, gles ? EGL_OPENGL_ES3_BIT : EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24, EGL_STENCIL_SIZE, 8,
        EGL_NONE};
    EGLConfig config;
    EGLint count = 0;
    if(!eglChooseConfig(display, configAttribs, &config, 1, &count) || count == 0)
        throw std::runtime_error("no EGL pbuffer config");
    EGLint surfaceAttribs[] = {EGL_WIDTH, width, EGL_HEIGHT, height, EGL_NONE};
    surface = eglCreatePbufferSurface(display, config, surfaceAttribs);
    EGLint gles3[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_NONE};
    EGLint core[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3, EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE};
    context = eglCreateContext(display, config, EGL_NO_CONTEXT, gles ? gles3 : core);
    if(surface == EGL_NO_SURFACE || context == EGL_NO_CONTEXT)
        throw std::runtime_error("cannot create the EGL pbuffer or context");
}

HeadlessWindow::~HeadlessWindow() {
    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if(context != EGL_NO_CONTEXT)
        eglDestroyContext(display, context);
    if(surface != EGL_NO_SURFACE)
        eglDestroySurface(display, surface);
}

void HeadlessWindow::makeCurrent(bool active) {
    if(active)
        eglMakeCurrent(display, surface, surface, context);
    else
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
}

void HeadlessWindow::close() {
    onClose();
}

void HeadlessWindow::swapBuffers() {
    eglSwapBuffers(display, surface);
}

void HeadlessWindow::setSwapInterval(int interval) {
    eglSwapInterval(display, interval);
}

class HeadlessWindowManager : public GameWindowManager {
public:
    ProcAddrFunc getProcAddrFunc() override {
        return (ProcAddrFunc) eglGetProcAddress;
    }
    std::shared_ptr<GameWindow> createWindow(const std::string& title, int width, int height, GraphicsApi api) override {
        return std::make_shared<HeadlessWindow>(title, width, height, api);
    }
    void addGamepadMappingFile(const std::string&) override {}
    void addGamePadMapping(const std::string&) override {}
};

std::shared_ptr<GameWindowManager> GameWindowManager::createManager() {
    return std::make_shared<HeadlessWindowManager>();
}
