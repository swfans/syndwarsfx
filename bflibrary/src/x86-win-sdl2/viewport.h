/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef BFLIB_SDL_VIEWPORT_H
#define BFLIB_SDL_VIEWPORT_H

#include <SDL.h>

/* SDL mouse events are in window coordinates. The surface can have more
 * pixels than the window, and only the centred rectangle contains the game. */
static inline SDL_Rect LbGameViewport(int w, int h, int game_w, int game_h)
{
    SDL_Rect rect = {0, 0, w, h};
    if (w <= 0 || h <= 0 || game_w <= 0 || game_h <= 0)
        return rect;
    if ((Sint64)w * game_h > (Sint64)h * game_w)
        rect.w = SDL_max(1, (int)((Sint64)h * game_w / game_h));
    else
        rect.h = SDL_max(1, (int)((Sint64)w * game_h / game_w));
    rect.x = (w - rect.w) / 2;
    rect.y = (h - rect.h) / 2;
    return rect;
}

static inline int LbWindowPixel(int coord, int window, int surface)
{
    return (int)(((2 * (Sint64)coord + 1) * surface) / (2 * window));
}

/* Match LbI_SDL_BlitScaled's half-step sampling, including ties. */
static inline int LbViewportCoord(int pixel, int origin, int extent, int logical)
{
    if (pixel <= origin) return 0;
    if (pixel >= origin + extent - 1) return logical - 1;
    return (int)(((2 * (Sint64)(pixel - origin) + 1) * logical - 1) / (2 * extent));
}
#endif
