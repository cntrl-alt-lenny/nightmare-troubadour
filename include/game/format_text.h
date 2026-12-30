#ifndef GAME_FORMAT_TEXT_H_
#define GAME_FORMAT_TEXT_H_

#include "game/base_ten.h"
#include "game/string_source.h"
#include "game/types.h"
#include "game/wide_print_buffer.h"

extern int Os_FormatText(char *out, const char *format, char *args);
extern int Os_FormatTextToBuffer(char *out, u32 size, const char *format, char *args);
extern int __StringWrite(void *context, const char *src, int size);
extern int __pformatter(int (*write)(void *, const char *, int), void *context, char *formatText,
    char *ap);
extern int sscanf(const char *src, const char *format, ...);
extern int vsnprintf(unsigned char *dst, unsigned int limit, const char *fmt, char *ap);
extern int vsscanf(const char *src, const char *format, char *args);

/* Where the text goes. `cursor` also moves on when there is no `room` left. */
typedef struct TextSink {
    unsigned int room;
    char *cursor;
    char *start;
} TextSink;

typedef struct {
    unsigned char *data;
    unsigned int limit;
    int cursor;
} PrintBuffer;

#endif
