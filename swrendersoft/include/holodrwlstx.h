/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file holodrwlstx.h
 *     Header file for holodrwlstx.c.
 * @par Purpose:
 *     Drawlists execution for the holographic projector menu.
 * @par Comment:
 *     Just a header file - #defines, typedefs, function prototypes etc.
 * @author   Tomasz Lis
 * @date     16 May 2024 - 23 Sep 2026
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#ifndef HOLODRWLSTX_H
#define HOLODRWLSTX_H

#include "bftypes.h"

#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************************/

#pragma pack(1)

enum DrawItemHoloType {
  DIHoloT_NONE = 0,
  DIHoloT_BOX,
  DIHoloT_TEXT,
  DIHoloT_UNK03,
  DIHoloT_COPYBOX,
  DIHoloT_SPRITE,
  DIHoloT_HOLORAY, /**< Textured triangle from projector origin point to given line */
  DIHoloT_FLIC,
  DIHoloT_NOISEBOX,
  DIHoloT_LINE,
  DIHoloT_HVLINE,
  DIHoloT_TRIANGLE,
  DIHoloT_HOTSPOT,
};

struct SRect {
	short x;
	short y;
	short w;
	short h;
};

struct DIHoloTrig { // sizeof=48
	ulong *vlcbuf[2];
	long vlcid;
	ushort *imgbuf;
	struct SRect rect[2];
	long rectid; // offs=0x20
	struct SRect slice;
	long isdone; // offs=0x2C
};

struct DIHoloTriangle {
	short X1;
	short Y1;
	short X2;
	short Y2;
	short X3;
	short Y3;
	ubyte Colour;
};

struct DIHoloBox {
	short X;
	short Y;
	short Width;
	short Height;
	ubyte Colour;
};

struct DIHoloLine {
	short X1;
	short Y1;
	short X2;
	short Y2;
	ubyte Colour;
};

struct DIHoloSprite { // sizeof=12
	short X;
	short Y;
	const struct TbSprite *Sprite;
	ubyte Colour;
};

struct DIHoloText { // sizeof=23
	short WindowX;
	short WindowY;
	short Width;
	short Height;
	short X;
	short Y; // offs=0x0A
	const char *Text;
	const struct TbSprite *Font;
	ushort Line;
	ubyte Colour; // offs=0x16
};

struct DIHoloFlic {
	void (*Function)();
	void *Param;
	ubyte Colour;
};

struct DIHoloHotspot {
	short X;
	short Y;
};

struct DrawItemHolo { // sizeof=26
	union {
		//struct DIHoloTrig Trig; // unused? too large to be here
		struct DIHoloTriangle Triangle;
		struct DIHoloBox Box;
		struct DIHoloLine Line;
		struct DIHoloSprite Sprite;
		struct DIHoloText Text;
		struct DIHoloFlic Flic;
		struct DIHoloHotspot Hotspot;
	} U;
	ubyte Type;
	ushort Flags;
};

#pragma pack()
/******************************************************************************/

extern struct DrawItemHolo *holo_draw_list;
extern ushort holo_draw_index;

/******************************************************************************/

void holo_draw_drawitems(void);

/******************************************************************************/
#ifdef __cplusplus
}
#endif
#endif
