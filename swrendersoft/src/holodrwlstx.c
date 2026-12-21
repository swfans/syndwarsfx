/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file holodrwlstx.c
 *     Drawlists execution for the holographic projector menu.
 * @par Purpose:
 *     Implements functions for executing previously made drawlists,
 *     meaning the actual drawing based on primitives in the list.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     16 May 2024 - 23 Sep 2026
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "holodrwlstx.h"

#include <assert.h>

#include "bfbox.h"
#include "bfline.h"
#include "bfscreen.h"
#include "bftext.h"
#include "bftringl.h"
#include "bfscrcopy.h"
#include "bfsprite.h"
#include "poly.h"

/******************************************************************************/

struct DrawItemHolo *holo_draw_list = NULL;
ushort holo_draw_index = 0;

/******************************************************************************/

/******************************************************************************/
