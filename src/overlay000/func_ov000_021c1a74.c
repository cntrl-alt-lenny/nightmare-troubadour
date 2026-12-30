typedef unsigned int u32;

typedef struct Portrait {
    char pad0[0x98];
    u32 unk98_0 : 8;
    u32 expression : 4;
    u32 unk98_12 : 16;
    u32 animated : 1;
    u32 unk98_29 : 3;
    u32 unk9c;
} Portrait; /* 0xa0 bytes */

extern void func_ov000_021c1ec8(int person, char **paths);
extern void func_ov000_021c197c(Portrait *portrait, char **paths, int paletteSize);

void func_ov000_021c1a74(Portrait *portrait, int person, int paletteSize) {
    char *paths[4];
    char buffers[4][64];
    int i;
    char *p = buffers[0];

    for (i = 0; i < 4; i++) {
        paths[i] = p;
        p += 64;
    }
    func_ov000_021c1ec8(person, paths);
    func_ov000_021c197c(portrait, paths, paletteSize);
    portrait->animated = 1;
}
