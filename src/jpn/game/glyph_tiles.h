#ifndef GAME_GLYPH_TILES_H_
#define GAME_GLYPH_TILES_H_

#include "game/types.h"

/* A row can extend across several tiles in the same word buffer.
 * Four-bit tiles occupy eight words, eight-bit tiles sixteen. */
extern void Text_BlitOutlineMask(const u8 *src, int x, int y, int size, int tilesPerRow, u32 *dst,
    int rowBytes);

void func_02003564(const char *src, int x, int y, int size, int tilesPerRow, u32 *dst, u32 rowBytes);

void func_02003b30(const void *glyph, int x, int y, int size, int tilesPerRow, u32 *dst, int rowBytes);

void func_0200453c(const char *src, int x, int y, int size, int width, u32 *dst, u32 rowBytes);

void func_02004aa0(const u8 *src, int x, int y, int size, u32 paletteIndex,
                   int tilesPerRow, u32 *dst, u32 rowBytes);

void func_020051d0(const u8 *src, int x, int y, int size, int tilesPerRow,
        u32 *dst, u32 rowBytes);

void func_02005510(const u8 *glyph, int x, int y, int size, int tilesPerRow,
        u32 *dst, u32 rowBytes);

#endif
