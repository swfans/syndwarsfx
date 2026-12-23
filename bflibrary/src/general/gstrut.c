/******************************************************************************/
// Bullfrog Engine Emulation Library - for use to remake classic games like
// Syndicate Wars, Magic Carpet, Genewars or Dungeon Keeper.
/******************************************************************************/
/** @file gstrut.c
 *     String utility routines wrapper.
 * @par Purpose:
 *     Utilities for string handling.
 * @par Comment:
 *     Wraps standard c string routines with additional checks and multibyte
 *     support. Implements a few new ones as well.
 * @author   Tomasz Lis
 * @date     10 Feb 2008 - 26 Apr 2022
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "bfstrut.h"
#include <string.h>
#include <ctype.h>

char lbEmptyString[] = "";
/******************************************************************************/

void *LbStringConcat(char *dst, const char *src, const ulong dst_buflen)
{
    int max_num = dst_buflen - strlen(dst);
    if (max_num <= 0) return dst;
    strncat(dst, src, max_num);
    dst[dst_buflen-1] = '\0';
    return dst;
}

void *LbStringCopy(char *dst, const char *src, const ulong dst_buflen)
{
    if (dst_buflen < 1)
        return dst;
    // Multi-byte encoding rules ensur there are no zeroed bytes
    // inside the string, making it possible to reuse stdlib
    strncpy(dst, src, dst_buflen);
    dst[dst_buflen-1] = '\0';
    return dst;
}

void *LbStringToLowerCopy(char *dst, const char *src, const ulong dst_buflen)
{
    const char *ssrc;
    char *sdst;
    u32 chr;

    ssrc = src;
    sdst = dst;
    do {
        chr = LbStringNextChar(&ssrc, NULL);
        if (chr <= 255)
            chr = tolower(chr);
        LbStringStoreChar(&sdst, dst + dst_buflen, chr);
    } while (chr != '\0');

    dst[dst_buflen-1] = '\0';
    return dst;
}

void *LbStringToLower(char *str)
{
    const char *ssrc;
    char *sdst;
    u32 chr;

    ssrc = str;
    sdst = str;
    do {
        chr = LbStringNextChar(&ssrc, NULL);
        if (chr <= 255)
            chr = tolower(chr);
        LbStringStoreChar(&sdst, NULL, chr);
    } while (chr != '\0');

    return str;
}

void *LbStringToUpper(char *str)
{
    const char *ssrc;
    char *sdst;
    u32 chr;

    ssrc = str;
    sdst = str;
    do {
        chr = LbStringNextChar(&ssrc, NULL);
        if (chr <= 255)
            chr = toupper(chr);
        LbStringStoreChar(&sdst, NULL, chr);
    } while (chr != '\0');

    return str;
}

ulong LbStringCharCount(const char *str)
{
    const char *ssrc;
    u32 chr;

    if (str == NULL) return 0;

    ssrc = str;
    do {
        chr = LbStringNextChar(&ssrc, NULL);
    } while (chr != '\0');

    return (ulong)(ssrc - str - 1);
}

ulong LbStringLength(const char *str)
{
    if (str == NULL) return 0;
    return strlen(str);
}
/******************************************************************************/
