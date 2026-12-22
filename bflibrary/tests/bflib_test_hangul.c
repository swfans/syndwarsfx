/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <assert.h>
#include "bffont.h"
#include "bfsprite.h"
#include "bftext.h"

int main(void)
{
    struct TbSprite font[225] = {{0}};
    const char *mixed = "\xb0\xa1\xb3\xaa" "A";
    int i, j;

    lbFontPtr = font;
    for (i = 0; i < 225; i++)
        font[i].SWidth = 4;
    assert(LbTextStringWidth(mixed) == 20);
    lbKoreanFont = true;
    assert(LbTextStringWidth(mixed) == 24);
    assert(LbTextWordWidth(mixed) == 24);
    assert(LbTextStringWidth("\xb0") == 4);
    for (i = 0xb0; i <= 0xc8; i++) {
        for (j = 0xa1; j <= 0xfe; j++) {
            const struct TbSprite *spr = LbFontCharSprite(font, 256*i + j);
            const signed char *p;
            int y;
            assert(spr && spr->SWidth == 10 && spr->SHeight == 9);
            p = (const signed char *)spr->Data;
            for (y = 0; y < 9; y++) {
                int width = 0;
                while (*p) {
                    int run = *p++;
                    if (run > 0)
                        p += run;
                    width += run > 0 ? run : -run;
                }
                assert(width == 9);
                p++;
            }
        }
    }
    return 0;
}
