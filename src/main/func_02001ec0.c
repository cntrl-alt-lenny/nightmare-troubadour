#include "game/text.h"

typedef struct {
    u32 cursor : 9;
    u32 : 14;
    u32 oneLine : 1;
    u32 useSpaceWidth : 1;
    u32 : 7;
} TextFlags;

extern char *data_02093dc8[9][2];
extern int data_02093dc0;

void func_02001ec0(TextState *text, const char *string, char *tiles, int baseX, int y,
    int size, DrawGlyph draw) {
    int lineHeight;
    enum { INSTANT, TYPING } mode;
    const char *next;
    int x;
    const char *end;
    int wordWidth;
    const char *glyph;
    int width;
    int c;
    int right;
    int bottom;
    const u8 *font;

    x = text->delay != 255 ? ((TextFlags *)&text->flags)->cursor : 0;
    if (text->delay != 255) {
        mode = TYPING;
    } else {
        mode = INSTANT;
    }
    lineHeight = text->lineHeight;
    if (!lineHeight) {
        lineHeight = size;
    }
    right = text->marginRight;
    bottom = text->marginBottom;

    switch (size) {
    case 8:
        font = (const u8 *)data_02093dc8[0][0];
        break;
    case 10:
        font = (const u8 *)data_02093dc8[1][0];
        break;
    case 12:
        font = (const u8 *)data_02093dc8[2][0];
        break;
    case 14:
        font = (const u8 *)data_02093dc8[3][0];
        break;
    case 16:
        font = (const u8 *)data_02093dc8[4][0];
        break;
    }

    text->rest = 0;
    text->full = 0;
    while ((c = *string) != 0) {
        wordWidth = 0;
        end = string + 1;
        next = 0;
        if (c == '\n') {
            string = end;
            x = 0;
            y += lineHeight;
            if (((TextFlags *)&text->flags)->oneLine) {
                break;
            }
            continue;
        }
        if (c == ' ') {
            x += ((TextFlags *)&text->flags)->useSpaceWidth ? text->space : text->advance ? text->advance : size >> 1;
            if (baseX + x + right > text->width * 8) {
                x = 0;
                y += lineHeight;
                if (((TextFlags *)&text->flags)->oneLine) {
                    break;
                }
                if (string[1] == ' ') {
                    string++;
                }
            }
            string++;
            continue;
        }
        if (c == '@') {
            c = *end;
            string = end;
            if (c >= '0' && c <= '9') {
                data_02093dc0 = (15 - (c - '0')) & 15;
                string = end + 1;
                continue;
            }
        }

        switch (c) {
        case ',':
        case '-':
        case '.':
        case '/':
        case 0x85:
            next = end;
            break;
        }
        while (next == 0) {
            switch (*(const u8 *)end) {
            case ',':
            case '-':
            case '.':
            case '/':
            case 0x85:
                end++;
                next = end;
                break;
            case 0:
            case '\n':
            case ' ':
            case '(':
            case '@':
                next = end;
                break;
            default:
                end++;
                break;
            }
        }

        for (glyph = string; glyph != end; glyph++) {
            if (text->advance) {
                width = text->advance;
            } else {
                int code = (u8)*glyph;
                width = (font[code >> 1] >> ((code & 1) * 4)) & 15;
            }
            wordWidth += width;
        }
        if (baseX + x + wordWidth + right > text->width * 8) {
            if (x > 0) {
                x = 0;
                y += lineHeight;
                if (((TextFlags *)&text->flags)->oneLine) {
                    break;
                }
            }
            if (baseX + x + wordWidth + right > text->width * 8
                && y + lineHeight * 2 + bottom > text->height * 8) {
                text->full = 1;
                break;
            }
        }
        if (y + lineHeight + bottom > text->height * 8) {
            text->full = 1;
            break;
        }

        for (glyph = string; glyph != end; glyph++) {
            width = text->advance ? text->advance
                : (font[(u8)*glyph >> 1] >> (((u8)*glyph & 1) * 4)) & 15;
            if (baseX + x + width + right > text->width * 8) {
                x = 0;
                y += lineHeight;
                if (((TextFlags *)&text->flags)->oneLine) {
                    goto end;
                }
            }
            draw(text, (u8)*glyph, tiles, baseX + x, y, size);
            x += width;
            if (mode != INSTANT) {
                string = glyph + 1;
                break;
            }
        }
        if (mode != INSTANT) {
            break;
        }
        string = next;
    }
end: /* Leave both drawing loops and save the text position once. */
    text->rest = (char *)string;
    text->x = baseX + x;
    text->y = y;
}
