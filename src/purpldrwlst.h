/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file purpldrwlst.h
 *     Header file for purpldrwlst.c.
 * @par Purpose:
 *     Drawlists handling for the purple projector screens.
 * @par Comment:
 *     Just a header file - #defines, typedefs, function prototypes etc.
 * @author   Tomasz Lis
 * @date     22 Apr 2024 - 28 Sep 2024
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#ifndef PURPLDRWLST_H
#define PURPLDRWLST_H

#include "bftypes.h"

#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************************/
/** Extra DrawFlags bit for marking input hotspot on draw items.
 */
#define App_DRWITM_HAS_HOTSPOT      0x8000

#pragma pack(1)

#pragma pack()
/******************************************************************************/

extern struct ScreenPoint *hotspot_buffer;
#define hotspot_buffer_len 512

extern struct ScreenPoint proj_origin;

void draw_purple_screen(void);

/******************************************************************************/
#ifdef __cplusplus
}
#endif
#endif
