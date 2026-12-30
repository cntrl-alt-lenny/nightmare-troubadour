#ifndef GAME_BACKGROUND_LOAD_H_
#define GAME_BACKGROUND_LOAD_H_

/* A request to load backgrounds, sprites and palettes. */
typedef struct GraphicsLoadRequest {
    void *file;
    char unk04[0x8];
    int tileOffset;                 /* in the memory of the layer */
    short paletteOffset;            /* -1: no palette */
    unsigned short unk12;
    struct {
        unsigned short layer : 4;
        unsigned short useExtendedPalette : 1;
        unsigned short : 2, : 2;
        unsigned short : 1, : 2, : 4;
    };
    unsigned short : 7, : 7;
    unsigned short : 1;
    unsigned short : 1;
    union {
        int unk18;
        struct {
            unsigned int : 7, : 7;
            unsigned int : 3;
            unsigned int : 7, : 2, : 1, : 5;
        };
    };
    unsigned int : 8;
    unsigned int : 8;
    unsigned int : 16;
    int unk20;
    unsigned short : 8;
    unsigned short : 8;
    unsigned short : 8;
    unsigned short : 8;
} GraphicsLoadRequest;                   /* 0x28 bytes */

extern int func_0201bafc(GraphicsLoadRequest *load);             /* clears a request */
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);

#endif
