/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <assert.h>
#include "../src/x86-win-sdl2/viewport.h"
#include "bfmouse.h"
#include "bfscreen.h"

#ifdef main
#undef main
#endif

extern SDL_Window *lbWindow;
TbResult MEvent(const SDL_Event *event);

static void check_click(int x, int y, int logical_x, int logical_y)
{
    SDL_Event event = {0};
    event.type = SDL_MOUSEMOTION;
    event.motion.x = x;
    event.motion.y = y;
    MEvent(&event);
    assert(lbDisplay.MMouseX == logical_x && lbDisplay.MMouseY == logical_y);
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.x = x;
    event.button.y = y;
    lbDisplay.LeftButton = 0;
    MEvent(&event);
    assert(lbDisplay.LeftButton);
    assert(lbDisplay.MouseX == logical_x && lbDisplay.MouseY == logical_y);
    event.type = SDL_MOUSEBUTTONUP;
    MEvent(&event);
    assert(lbDisplay.RMouseX == logical_x && lbDisplay.RMouseY == logical_y);
}

int main(void)
{
    int w, h;
    SDL_Rect view = LbGameViewport(1920, 1243, 640, 480);
    assert(view.x == 131 && view.w == 1657 && view.y == 0 && view.h == 1243);
    assert(LbViewportCoord(131, view.x, view.w, 640) == 0);
    assert(LbViewportCoord(1787, view.x, view.w, 640) == 639);
    assert(LbViewportCoord(960, view.x, view.w, 640) == 320);
    view = LbGameViewport(1920, 1243, 320, 200);
    assert(view.y == 21 && view.h == 1200);

    SDL_SetMainReady();
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    lbWindow = SDL_CreateWindow("test", 0, 0, 640, 480, SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (lbWindow == NULL) return 1;
    SDL_GetWindowSize(lbWindow, &w, &h);
    lbMouseAutoReset = false;
    for (int scale = 1; scale <= 2; scale++) {
        lbScreenSurfaceDimensions.Width = scale * w;
        lbScreenSurfaceDimensions.Height = scale * h;
        for (int mode = 0; mode <= 1; mode++) {
            int gw = lbDisplay.GraphicsScreenWidth = mode ? 320 : 640;
            int gh = lbDisplay.GraphicsScreenHeight = mode ? 200 : 480;
            if (LbMouseSetup(NULL, 256, 256) != Lb_SUCCESS) return 1;
            view = LbGameViewport(scale*w, scale*h, gw, gh);
            for (int i = 1; i < 10; i++) {
                int x = (view.x + view.w * i / 10) / scale;
                int y = (view.y + view.h * i / 10) / scale;
                int px = x*scale + scale/2 - view.x;
                int py = y*scale + scale/2 - view.y;
                check_click(x, y, ((2*px+1)*gw-1)/(2*view.w), ((2*py+1)*gh-1)/(2*view.h));
            }
            if (view.x || view.y) {
                SDL_Event event = {0};
                event.type = SDL_MOUSEBUTTONDOWN;
                event.button.button = SDL_BUTTON_LEFT;
                lbDisplay.LeftButton = 0;
                MEvent(&event);
                assert(!lbDisplay.LeftButton);
            }
        }
    }
    LbMouseSuspend();
    SDL_DestroyWindow(lbWindow);
    SDL_Quit();
    return 0;
}
