#pragma once

#include <game_window.h>
#include <EGL/egl.h>

class HeadlessWindow : public GameWindow {
    int width, height;
    bool cursorDisabled = false;
    EGLDisplay display;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;

public:
    HeadlessWindow(const std::string& title, int width, int height, GraphicsApi api);
    ~HeadlessWindow() override;

    void makeCurrent(bool active) override;
    void setIcon(std::string const&) override {}
    void show() override {}
    void close() override;
    void pollEvents() override {}
    void setCursorDisabled(bool disabled) override { cursorDisabled = disabled; }
    bool getCursorDisabled() override { return cursorDisabled; }
    bool getFullscreen() override { return false; }
    void setFullscreen(bool) override {}
    void getWindowSize(int& w, int& h) const override { w = width; h = height; }
    void setClipboardText(std::string const&) override {}
    void swapBuffers() override;
    void setSwapInterval(int interval) override;
};
