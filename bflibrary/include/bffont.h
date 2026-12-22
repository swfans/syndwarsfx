/******************************************************************************/
// Bullfrog Engine Emulation Library - for use to remake classic games like
// Syndicate Wars, Magic Carpet, Genewars or Dungeon Keeper.
/******************************************************************************/
/** @file bffont.h
 *     Header file for bffont.c.
 * @par Purpose:
 *     Handling of sprite fonts on single character level.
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
#ifndef BFLIBRARY_BFFONT_H_
#define BFLIBRARY_BFFONT_H_

#include "bftypes.h"

#ifdef __cplusplus
extern "C" {
#endif

struct TbSprite;

/**
 * Return byte size of a wide charcode which the given byte starts.
 *
 * @param chr the 8-bit char to check
 * @return Length of the full character, in bytes.
 */
static inline ubyte LbTextCharcodeLen(ubyte chr)
{
    return 1;
}

/**
 * Return the next code and advance by its byte length. Never cross end.
 */
static inline u32 LbFontNextChar(const char **cursor, const char *end)
{
    ushort code = (ubyte)*(*cursor)++;

    switch (LbTextCharcodeLen(code))
    {
    case 2:
        if ((!end || *cursor < end) && (ubyte)**cursor >= 0xa1 && (ubyte)**cursor <= 0xfe)
            return (code << 8) | (ubyte)*(*cursor)++;
        return '?';
    case 1:
    default:
        return code;
    }
}

/** Computes standard height of a line of text, in currently set font.
 */
int LbTextLineHeight(void);

/** Computes height of a line of text, in currently set font.
 */
int LbTextHeight(const char *text);

/**
 * Computes width of a single character in current font.
 * For characters that do not have a sprite (like tab), returns 0.
 * The currently set font is used for the computations.
 */
int LbTextCharWidth(const u32 chr);

/**
 * Computes height of a single character in current font.
 * For characters that do not have a sprite (like tab), returns 0.
 * The currently set font is used for the computations.
 */
int LbTextCharHeight(const u32 chr);

/**
 * Computes width of a single character in given font.
 * For characters that do not have a sprite (like tab), returns 0.
 */
int LbSprFontCharWidth(const struct TbSprite *font, const u32 chr);

/**
 * Computes height of a single character in given font.
 * For characters that do not have a sprite (like tab), returns 0.
 */
int LbSprFontCharHeight(const struct TbSprite *font, const u32 chr);

/**
 * Returns sprite of a single character in given font.
 * For characters that do not have a sprite, returns NULL.
 */
const struct TbSprite *LbFontCharSprite(const struct TbSprite *font,
  const u32 chr);

/**
 * Draws an underline below the character.
 * @param pos_x
 * @param pos_y
 * @param width
 * @param height
 * @param draw_colr
 * @param shadow_colr
 */
void LbDrawCharUnderline(long pos_x, long pos_y, long width, long height,
  TbPixel draw_colr, TbPixel shadow_colr);

/**
 * Returns X coordinate for a text character on screen.
 * Takes into account the current text window and justification settings.
 */
long LbGetJustifiedCharPosX(long startx, long all_chars_width,
  long spr_width, long mul_width, ushort fdflags);

/**
 * Returns Y coordinate for a text character on screen.
 * Takes into account the current text window and justification settings.
 */
long LbGetJustifiedCharPosY(long starty, long all_lines_height,
  long spr_height, ushort fdflags);

/**
 * Returns width for an empty space between words in text on screen.
 * Takes into account the current text window and justification settings.
 */
long LbGetJustifiedCharWidth(long all_chars_width,
  long spr_width, long words_count, int units_per_px, ushort fdflags);

/**
 * Returns height for an empty space between lines in text on screen.
 * Takes into account the current text window and justification settings.
 */
long LbGetJustifiedCharHeight(long all_lines_height,
  long spr_height, long lines_count, ushort fdflags);

#ifdef __cplusplus
};
#endif

#endif // BFLIBRARY_BFFONT_H_
/******************************************************************************/
