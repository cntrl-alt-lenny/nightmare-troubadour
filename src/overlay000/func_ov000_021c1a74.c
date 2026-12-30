#include "game/ov000_story.h"

typedef unsigned int u32;

extern void func_ov000_021c1ec8(int person, char **paths);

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
