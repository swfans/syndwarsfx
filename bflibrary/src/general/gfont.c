/******************************************************************************/
// Bullfrog Engine Emulation Library - for use to remake classic games like
// Syndicate Wars, Magic Carpet, Genewars or Dungeon Keeper.
/******************************************************************************/
/** @file gfont.c
 *     Handling of sprite fonts on single character level.
 * @par Purpose:
 *     Provides basics for drawing text on screen.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     12 Nov 2008 - 05 Nov 2021
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "bffont.h"
#include "bfsprite.h"
#include "bfscreen.h"
#include "bftext.h"
#include "bfline.h"
#include "bfanywnd.h"

#define DOUBLE_UNDERLINE_BOUND 16

TbBool lbKoreanFont = false;

TbBool is_wide_charcode(ulong chr)
{
    return lbKoreanFont && chr >= 0xb0 && chr <= 0xc8;
}

/* Sprites may be queued for drawing, so each glyph needs stable storage.
 * Each row takes at most nine run headers, nine pixels and a terminator. */
static const struct TbSprite *hangul_sprite(unsigned index)
{
    static const ushort rows[2350][9] = {
#include "galmuri.inc"
    };
    static struct TbSprite sprites[2350];
    static ubyte pixels[2350][9 * 19];
    struct TbSprite *spr = &sprites[index];
    ubyte *out = pixels[index];
    int y;

    if (spr->Data != NULL)
        return spr;
    spr->Data = out;
    spr->SWidth = 10;
    spr->SHeight = 9;
    for (y = 0; y < 9; y++) {
        unsigned mask = 256;
        while (mask) {
            int filled = !!(rows[index][y] & mask);
            ubyte *run = out++;
            int count = 0;
            do {
                if (filled)
                    *out++ = 255;
                count++;
                mask >>= 1;
            } while (mask && !!(rows[index][y] & mask) == filled);
            *run = filled ? count : -count;
        }
        *out++ = 0;
    }
    return spr;
}

long LbGetJustifiedCharPosX(long startx, long all_chars_width,
  long spr_width, long mul_width, ushort fdflags)
{
    long justifyx;
    if ((fdflags & Lb_TEXT_HALIGN_LEFT) != 0)
    {
        return startx;
    } else
    if ((fdflags & Lb_TEXT_HALIGN_RIGHT) != 0)
    {
        justifyx = lbTextJustifyWindow.x - lbTextClipWindow.x;
        return startx + (lbTextJustifyWindow.width + justifyx +
          mul_width*spr_width - all_chars_width);
    } else
    if ((fdflags & Lb_TEXT_HALIGN_CENTER) != 0)
    {
        justifyx = lbTextJustifyWindow.x - lbTextClipWindow.x;
        return startx + (lbTextJustifyWindow.width + justifyx +
          mul_width*spr_width - all_chars_width) / 2;
    } else
    if ((fdflags & Lb_TEXT_HALIGN_JUSTIFY) != 0)
    {
        return startx;
    }
    return startx;
}

long LbGetJustifiedCharPosY(long starty, long all_lines_height,
  long spr_height, ushort fdflags)
{
    // No vertical justification supported - so the decision is simple
    return starty;
}

long LbGetJustifiedCharWidth(long all_chars_width, long spr_width,
  long words_count, int units_per_px, ushort fdflags)
{
    long justifyx;
    long space_width;
    if ((fdflags & Lb_TEXT_HALIGN_JUSTIFY) != 0)
    {
        space_width = LbTextCharWidth(' ') * units_per_px / 16;
        justifyx = lbTextJustifyWindow.x - lbTextClipWindow.x;
        if (words_count > 0)
            return spr_width + (lbTextJustifyWindow.width + justifyx +
              space_width - all_chars_width) / words_count;
        return spr_width;
    }
    return spr_width;
}

long LbGetJustifiedCharHeight(long all_lines_height, long spr_height,
  long lines_count, ushort fdflags)
{
    // No vertical justification supported - so the decision is simple
    return spr_height;
}

void LbDrawCharUnderline(long pos_x, long pos_y, long width, long height,
  TbPixel draw_colr, TbPixel shadow_colr)
{
    long w,h;
    h = height;
    w = width;
    // Draw shadow
    if ((lbDisplay.DrawFlags & Lb_TEXT_UNDERLNSHADOW) != 0) {
        long shadow_x;
        shadow_x = pos_x+1;
        if (height > 2*DOUBLE_UNDERLINE_BOUND)
            shadow_x++;
        LbDrawHVLine(shadow_x, pos_y+h, shadow_x+w, pos_y+h, shadow_colr);
        h--;
        if (height > DOUBLE_UNDERLINE_BOUND) {
            LbDrawHVLine(shadow_x, pos_y+h, shadow_x+w, pos_y+h, shadow_colr);
            h--;
        }
    }
    // Draw underline
    LbDrawHVLine(pos_x, pos_y+h, pos_x+w, pos_y+h, draw_colr);
    h--;
    if (height > DOUBLE_UNDERLINE_BOUND) {
        LbDrawHVLine(pos_x, pos_y+h, pos_x+w, pos_y+h, draw_colr);
        h--;
    }
}

long LbTextLineHeight(void)
{
    return LbSprFontCharHeight(lbFontPtr, 'W');
}

long LbTextHeight(const char *text)
{
    return LbSprFontCharHeight(lbFontPtr, 'W');
}

long LbTextCharWidth(const ulong chr)
{
    return LbSprFontCharWidth(lbFontPtr,chr);
}

long LbTextCharHeight(const ulong chr)
{
    return LbSprFontCharHeight(lbFontPtr,chr);
}

long LbSprFontCharWidth(const struct TbSprite *font, const ulong chr)
{
    const struct TbSprite *spr;

    spr = LbFontCharSprite(font, chr);
    if (spr == NULL)
        return 0;
    return spr->SWidth;
}

long LbSprFontCharHeight(const struct TbSprite *font, const ulong chr)
{
  const struct TbSprite *spr;
  spr = LbFontCharSprite(font, chr);
  if (spr == NULL)
    return 0;
  return spr->SHeight;
}

const struct TbSprite *LbFontCharSprite(const struct TbSprite *font,
  const ulong chr)
{
    if (font == NULL)
        return NULL;
    if (is_wide_charcode(chr >> 8) && (chr & 255) >= 0xa1 && (chr & 255) <= 0xfe)
        return hangul_sprite(((chr >> 8) - 0xb0) * 94 + (chr & 255) - 0xa1);
    if ((chr >= 31) && (chr < 256))
        return &font[(chr-31)];
    return NULL;
}

/******************************************************************************/
