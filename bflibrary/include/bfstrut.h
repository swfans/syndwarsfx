/******************************************************************************/
// Bullfrog Engine Emulation Library - for use to remake classic games like
// Syndicate Wars, Magic Carpet, Genewars or Dungeon Keeper.
/******************************************************************************/
/** @file bfstrut.h
 *     Header file for sstrut.c.
 * @par Purpose:
 *     String utility routines wrapper.
 * @par Comment:
 *     Wraps standard c string routines with additional checks. Implements
 *     a few new ones as well.
 * @author   Tomasz Lis
 * @date     12 Nov 2008 - 25 Apr 2022
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#ifndef BFLIBRARY_BFSTRUT_H_
#define BFLIBRARY_BFSTRUT_H_

#include "bftypes.h"

#ifdef __cplusplus
extern "C" {
#endif

extern char lbEmptyString[];

/**
 * Return byte size of a wide charcode which the given byte starts.
 *
 * @param chr the 8-bit char to check
 * @return Length of the full character, in bytes.
 */
static inline ubyte LbStringCharcodeLen(ubyte chr)
{
    return 1;
}

/**
 * Return the next charcode and advance by its byte length.
 * Try not to cross end, but guarantee at least one increment to the cursor.
 */
static inline u32 LbStringNextChar(const char **cursor, const char *end)
{
    u32 code = (ubyte)*(*cursor)++;

    switch (LbStringCharcodeLen(code))
    {
    case 2:
        // Make sure any char looping by caller is terminated if buffer ends
        if ((end != NULL) && (*cursor >= end))
            return '\0';
        if ((ubyte)**cursor >= 0xa1 && (ubyte)**cursor <= 0xfe)
            return (code << 8) | (ubyte)*(*cursor)++;
        return '?';
    case 1:
    default:
        return code;
    }
}

/**
 * Store a charcode and advance by its byte length.
 * Do not cross end.
 */
static inline void LbStringStoreChar(char **cursor, const char *end, u32 chr)
{
    int n;
    n = 3;
    while (n > 0 && ((chr >> (8 * n)) == 0))
        n--;
    for (; n >= 0; n--)
    {
        if ((end != NULL) && (*cursor >= end))
            break;
        *(*cursor) = (chr >> (8 * n));
        (*cursor)++;
    }
}

void *LbStringCopy(char *dst, const char *src, const ulong dst_buflen);

/** Appends characters of source to destination, plus a terminating null-character.
 * Prevents string in dst of getting bigger than dst_buflen characters.
 */
void *LbStringConcat(char *dst, const char *src, const ulong dst_buflen);

/** Count length of the string in bytes.
 * This will count multibyte characers as several bytes.
 */
ulong LbStringLength(const char *str);

/** Count number of characters within the string.
 * This will count each multibyte characer as one.
 */
ulong LbStringCharCount(const char *str);

void *LbStringToLower(char *str);
void *LbStringToLowerCopy(char *dst, const char *src, const ulong dst_buflen);
void *LbStringToUpper(char *str);

#ifdef __cplusplus
};
#endif

#endif // BFLIBRARY_BFSTRUT_H_
/******************************************************************************/
