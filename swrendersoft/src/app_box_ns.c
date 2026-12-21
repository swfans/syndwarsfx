/******************************************************************************/
// Bullfrog Engine Emulation Library - for use to remake classic games like
// Syndicate Wars, Magic Carpet, Genewars or Dungeon Keeper.
/******************************************************************************/
/** @file app_box_ns.c
 *     Implementation of related functions.
 * @par Purpose:
 *     App-specific box drawing, for box filled with static noise.
 * @par Comment:
 *     This is a modification of `gbox.c` from bflibrary.
 * @author   Tomasz Lis
 * @date     22 Apr 2023 - 02 Oct 2026
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "app_box.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "bfscreen.h"
#include "bfutility.h"

/******************************************************************************/

ubyte byte_1DDC44[640];
ubyte byte_1DDEC4 = 0;
ubyte byte_1C4B7F = 0;
ubyte byte_1C6DED = 0;
ubyte byte_155189 = 247;

void AppDrawNoiseBox(s32 X, s32 Y, s32 Width, s32 Height)
{
    uint dx, dy;
    ushort rnd;

    if (!byte_1DDEC4 || byte_1C6DED)
    {
        for (dx = 0; dx < sizeof(byte_1DDC44); dx++)
        {
            byte_1DDC44[dx] = 0;
            rnd = LbRandomAnyShort();
            if ((rnd % 9) > 4) {
                byte_1DDC44[dx] = byte_155189;
            }
        }
        byte_1C6DED = 0;
        byte_1DDEC4 = 1;
    }

    if (!byte_1C4B7F)
    {
        ubyte *out;
        ubyte *inp;

        for (dy = 1; dy < (uint)Height - 1; dy++)
        {
            rnd = LbRandomAnyShort();
            out = &lbDisplay.WScreen[X + 1 + (Y + dy) * lbDisplay.GraphicsScreenWidth];
            inp = &byte_1DDC44[rnd % (sizeof(byte_1DDC44) - Width)];
            memcpy(out, inp, Width - 2);
        }
    }
}

/******************************************************************************/
