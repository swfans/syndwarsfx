/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file purpldrwlst.c
 *     Drawlists handling for the purple projector screens.
 * @par Purpose:
 *     Implements functions for filling and using drawlists.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     22 Apr 2024 - 28 Sep 2024
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "purpldrwlst.h"

#include <stdlib.h>
#include "bfjoyst.h"
#include "bfbox.h"
#include "bfline.h"
#include "bfmouse.h"
#include "bftext.h"
#include "bftringl.h"
#include "bfscreen.h"
#include "bfscrcopy.h"
#include "bfsprite.h"
#include "poly.h"

#include "app_box.h"
#include "holodrwlstx.h"

#include "display.h"
#include "guiboxes.h"
#include "mydraw.h"
#include "swlog.h"
/******************************************************************************/

struct ScreenPoint proj_origin = {319, 269};

struct ScreenPoint *hotspot_buffer = NULL;
ushort hotspot_next = 1;

ubyte purple_joy_move = 0;

/******************************************************************************/

ushort find_closest_hotspot_down(void)
{
    ulong hmin;
    short imin, i;

    hmin = 0x80000000;
    imin = 0;
    for (i = 1; i < hotspot_next; i++)
    {
        short ms_x, ms_y;
        short shift_w, shift_h;

        ms_x = lbDisplay.MMouseX;
        ms_y = lbDisplay.MMouseY;
        shift_w = hotspot_buffer[i].X - ms_x;
        shift_h = hotspot_buffer[i].Y - ms_y;
        if ((shift_h > 0) && (shift_h > abs(shift_w)))
        {
            ulong hcur;
            if (shift_h <= abs(shift_w))
                hcur = (shift_h >> 1) + abs(shift_w);
            else
                hcur = shift_h + (abs(shift_w) >> 1);
            if ((hcur < hmin) && (hcur != 0)) {
                hmin = hcur;
                imin = i;
            }
        }
    }
    if (hmin == 0x80000000)
        return 0;
    return imin;
}

ushort find_closest_hotspot_up(void)
{
    ulong hmin;
    short imin, i;

    hmin = 0x80000000;
    imin = 0;
    for (i = 1; i < hotspot_next; i++)
    {
        short ms_x, ms_y;
        short shift_w, shift_h;

        ms_x = lbDisplay.MMouseX;
        ms_y = lbDisplay.MMouseY;
        shift_w = hotspot_buffer[i].X - ms_x;
        shift_h = ms_y - hotspot_buffer[i].Y;
        if ((shift_h > 0) && (shift_h > abs(shift_w)))
        {
            ulong hcur;
            if (shift_h <= abs(shift_w))
                hcur = (shift_h >> 1) + abs(shift_w);
            else
                hcur = shift_h + (abs(shift_w) >> 1);
            if ((hcur < hmin) && (hcur != 0)) {
                hmin = hcur;
                imin = i;
            }
        }
    }
    if (hmin == 0x80000000)
        return 0;
    return imin;
}

ushort find_closest_hotspot_right(void)
{
    ulong hmin;
    short imin, i;

    hmin = 0x80000000;
    imin = 0;
    for (i = 1; i < hotspot_next; i++)
    {
        short ms_x, ms_y;
        short shift_w, shift_h;

        ms_x = lbDisplay.MMouseX;
        ms_y = lbDisplay.MMouseY;
        shift_w = hotspot_buffer[i].X - ms_x;
        shift_h = hotspot_buffer[i].Y - ms_y;
        if ((shift_w > 0) && (shift_w > abs(shift_h)))
        {
            ulong hcur;
            if (abs(shift_h) <= shift_w)
                hcur = shift_w + (abs(shift_h) >> 1);
            else
                hcur = (shift_w >> 1) + abs(shift_h);
            if ((hcur < hmin) && (hcur != 0)) {
                hmin = hcur;
                imin = i;
            }
        }
    }
    if (hmin == 0x80000000)
        return 0;
    return imin;
}

ushort find_closest_hotspot_left(void)
{
    ulong hmin;
    short imin, i;

    hmin = 0x80000000;
    imin = 0;
    for (i = 1; i < hotspot_next; i++)
    {
        short ms_x, ms_y;
        short shift_w, shift_h;

        ms_x = lbDisplay.MMouseX;
        ms_y = lbDisplay.MMouseY;
        shift_w = ms_x - hotspot_buffer[i].X;
        shift_h = hotspot_buffer[i].Y - ms_y;
        if ((shift_w > 0) && (shift_w > abs(shift_h)))
        {
            ulong hcur;
            if (abs(shift_h) <= shift_w)
                hcur = shift_w + (abs(shift_h) >> 1);
            else
                hcur = (shift_w >> 1) + abs(shift_h);
            if ((hcur < hmin) && (hcur != 0)) {
                hmin = hcur;
                imin = i;
            }
        }
    }
    if (hmin == 0x80000000)
        return 0;
    return imin;
}

void input_screen_hotspots(void)
{
    ushort hs;

    hs = 0;
    if (purple_joy_move)
    {
        if ((joy.DigitalY[0] == 0) && (joy.DigitalX[0] == 0))
            purple_joy_move = 0;
    }
    else if (joy.DigitalY[0] == 1)
    {
        hs = find_closest_hotspot_down();
        purple_joy_move = 1;
    }
    else if (joy.DigitalY[0] == -1)
    {
        hs = find_closest_hotspot_up();
        purple_joy_move = 1;
    }
    else if (joy.DigitalX[0] == 1)
    {
        hs = find_closest_hotspot_right();
        purple_joy_move = 1;
    }
    else if (joy.DigitalX[0] == -1)
    {
        hs = find_closest_hotspot_left();
        purple_joy_move = 1;
    }

    if (hs > 0) {
        LbMouseSetPosition(hotspot_buffer[hs].X, hotspot_buffer[hs].Y);
    }
}

void screen_hotspots_clear(void)
{
    hotspot_next = 1;
    hotspot_buffer[0].X = lbDisplay.GraphicsScreenWidth / 2;
    hotspot_buffer[0].Y = lbDisplay.GraphicsScreenHeight / 2;
}

void screen_hotspot_add(int x, int y)
{
    ushort hs;
    hs = hotspot_next;
    if (hs + 1 > hotspot_buffer_len)
        return;
    hotspot_next++;
    hotspot_buffer[hs].X = x;
    hotspot_buffer[hs].Y = y;
}

static void holo_hotspot_at_box(struct DIHoloBox *p_diBox)
{
    short x, y;
    short shift_w, shift_h;

    x = p_diBox->X;
    y = p_diBox->Y;
    shift_w = (p_diBox->Width >> 1);
    shift_h = (p_diBox->Height >> 1);
    screen_hotspot_add(x + shift_w, y + shift_h);
}

static void holo_hotspot_at_text(struct DIHoloText *p_diText)
{
    short x, y;
    short text_w;
    short shift_w, shift_h;

    lbFontPtr = p_diText->Font;
    my_set_text_window(p_diText->WindowX, p_diText->WindowY,
      p_diText->Width, p_diText->Height);

    text_w = my_string_width(p_diText->Text);
    if ((text_w >= p_diText->Width)
      || ((lbDisplay.DrawFlags & Lb_TEXT_HALIGN_CENTER)) != 0)
    {
        x = p_diText->WindowX;
        shift_w = p_diText->Width >> 1;
    }
    else
    {
        x = p_diText->X + p_diText->WindowX;
        shift_w = text_w >> 1;
    }
    shift_h = my_char_height('A') >> 1;
    y = p_diText->WindowY + p_diText->Y;
    screen_hotspot_add(x + shift_w, y + shift_h);
}

static void holo_hotspot_at_sprite(struct DIHoloSprite *p_diSprite)
{
    const struct TbSprite *p_spr;
    short x, y;
    short shift_w, shift_h;

    x = p_diSprite->X;
    y = p_diSprite->Y;
    p_spr = p_diSprite->Sprite;
    shift_w = (p_spr->SWidth >> 1);
    shift_h = (p_spr->SHeight >> 1);
    screen_hotspot_add(x + shift_w, y + shift_h);
}

void holo_hotspots_add_at_drawitems(void)
{
    ushort ditm;

    for (ditm = 0; ditm < holo_draw_index; ditm++)
    {
        struct DrawItemHolo *p_ditem;

        p_ditem = &holo_draw_list[ditm];

        lbDisplay.DrawFlags = p_ditem->Flags;

        switch (p_ditem->Type)
        {
        case DIHoloT_BOX:
            if ((lbDisplay.DrawFlags & App_DRWITM_HAS_HOTSPOT) != 0)
                holo_hotspot_at_box(&p_ditem->U.Box);
            break;
        case DIHoloT_TEXT:
            if ((lbDisplay.DrawFlags & App_DRWITM_HAS_HOTSPOT) != 0)
                holo_hotspot_at_text(&p_ditem->U.Text);
            break;
        case DIHoloT_SPRITE:
            if ((lbDisplay.DrawFlags & App_DRWITM_HAS_HOTSPOT) != 0)
                holo_hotspot_at_sprite(&p_ditem->U.Sprite);
            break;
        case DIHoloT_HOTSPOT:
            screen_hotspot_add(p_ditem->U.Hotspot.X, p_ditem->U.Hotspot.Y);
            break;
        default:
            // not all draw item types can have hotspots
            break;
        }
    }
}

static void holo_draw_box(struct DIHoloBox *p_diBox)
{
    short x, y;
    short w, h;

    x = p_diBox->X;
    y = p_diBox->Y;
    w = p_diBox->Width;
    h = p_diBox->Height;

    LbDrawBox(x, y, w, h, p_diBox->Colour);
}

static void holo_draw_text(struct DIHoloText *p_diText)
{
    lbDisplay.DrawColour = p_diText->Colour;
    lbFontPtr = p_diText->Font;
    my_set_text_window(p_diText->WindowX, p_diText->WindowY,
      p_diText->Width, p_diText->Height);

    my_draw_text(p_diText->X, p_diText->Y,
      p_diText->Text, p_diText->Line);
}

static void holo_draw_copy_box(struct DIHoloBox *p_diBox)
{
    short x, y;
    short w, h;

    x = p_diBox->X;
    y = p_diBox->Y;
    w = p_diBox->Width;
    h = p_diBox->Height;

    LbScreenCopyBox(lbDisplay.WScreen, back_buffer,
        x, y, x, y, w, h);
}

static void holo_draw_noise_box(struct DIHoloBox *p_diBox)
{
    short x, y;
    short w, h;

    x = p_diBox->X;
    y = p_diBox->Y;
    w = p_diBox->Width;
    h = p_diBox->Height;

    AppDrawNoiseBox(x, y, w, h);
}

static void holo_draw_sprite(struct DIHoloSprite *p_diSprite)
{
    const struct TbSprite *p_spr;
    short x, y;

    x = p_diSprite->X;
    y = p_diSprite->Y;
    p_spr = p_diSprite->Sprite;
    lbDisplay.DrawColour = p_diSprite->Colour;
    if ((lbDisplay.DrawFlags & Lb_TEXT_ONE_COLOR) != 0)
        LbSpriteDrawOneColour(x, y, p_spr, lbDisplay.DrawColour);
    else
        LbSpriteDraw(x, y, p_spr);
}

static void holo_draw_trig(struct PolyPoint *p_ptA,
  struct PolyPoint *p_ptB, struct PolyPoint *p_ptC, TbPixel color)
{
    vec_colour = color;
    if ((p_ptC->Y - p_ptB->Y) * (p_ptB->X - p_ptA->X)
        - (p_ptB->Y - p_ptA->Y) * (p_ptC->X - p_ptB->X) > 0)
        trig(p_ptA, p_ptB, p_ptC);
    else
        trig(p_ptA, p_ptC, p_ptB);
}

static void holo_draw_flic(struct DIHoloFlic *p_diFlic)
{
    //TODO avoid function callbacks from render
    p_diFlic->Function();
}

static void holo_draw_line(struct DIHoloLine *p_diLine)
{
    LbDrawLine(p_diLine->X1, p_diLine->Y1,
      p_diLine->X2, p_diLine->Y2, p_diLine->Colour);
}

static void holo_draw_hvline(struct DIHoloLine *p_diLine)
{
    LbDrawHVLine(p_diLine->X1, p_diLine->Y1,
      p_diLine->X2, p_diLine->Y2, p_diLine->Colour);
}

static void holo_draw_triangle(struct DIHoloTriangle *p_diTrngl)
{
    LbDrawTriangle(p_diTrngl->X1, p_diTrngl->Y1,
      p_diTrngl->X2, p_diTrngl->Y2,
      p_diTrngl->X3, p_diTrngl->Y3, p_diTrngl->Colour);
}

void holo_draw_drawitems(void)
{
    struct PolyPoint point_a;
    struct PolyPoint point_c;
    struct PolyPoint point_b;
    ushort ditm;

    point_a.X = proj_origin.X;
    point_a.Y = proj_origin.Y;
    point_a.S = 0x200000;
    point_c.S = 0x200000;
    point_b.S = 0x8000;

    for (ditm = 0; ditm < holo_draw_index; ditm++)
    {
        struct DrawItemHolo *p_ditem;

        p_ditem = &holo_draw_list[ditm];

        lbDisplay.DrawFlags = p_ditem->Flags;

        switch (p_ditem->Type)
        {
        case DIHoloT_BOX:
            holo_draw_box(&p_ditem->U.Box);
            break;
        case DIHoloT_TEXT:
            holo_draw_text(&p_ditem->U.Text);
            break;
        case DIHoloT_UNK03:
            break;
        case DIHoloT_COPYBOX:
            holo_draw_copy_box(&p_ditem->U.Box);
            break;
        case DIHoloT_SPRITE:
            holo_draw_sprite(&p_ditem->U.Sprite);
            break;
        case DIHoloT_HOLORAY:
            point_c.X = p_ditem->U.Line.X1;
            point_c.Y = p_ditem->U.Line.Y1;
            point_b.X = p_ditem->U.Line.X2;
            point_b.Y = p_ditem->U.Line.Y2;
            holo_draw_trig(&point_a, &point_b, &point_c, p_ditem->U.Line.Colour);
            break;
        case DIHoloT_FLIC:
            holo_draw_flic(&p_ditem->U.Flic);
            break;
        case DIHoloT_NOISEBOX:
            holo_draw_noise_box(&p_ditem->U.Box);
            break;
        case DIHoloT_LINE:
            holo_draw_line(&p_ditem->U.Line);
            break;
        case DIHoloT_HVLINE:
            holo_draw_hvline(&p_ditem->U.Line);
            break;
        case DIHoloT_TRIANGLE:
            holo_draw_triangle(&p_ditem->U.Triangle);
            break;
        case DIHoloT_HOTSPOT:
            // no draw action
            break;
        }
    }
}

void draw_purple_screen(void)
{
    LbScreenSetGraphicsWindow(0, 0, lbDisplay.GraphicsScreenWidth,
        lbDisplay.GraphicsScreenHeight);
    my_set_text_window(0, 0, lbDisplay.GraphicsScreenWidth,
        lbDisplay.GraphicsScreenHeight);
    screen_hotspots_clear();
    holo_hotspots_add_at_drawitems();
    vec_mode = RendVec_mode17;
    holo_draw_drawitems();
    holo_draw_index = 0;
    lbDisplay.DrawFlags = 0;
    // TODO Input should be separated from drawing
    input_screen_hotspots();
}

/******************************************************************************/
