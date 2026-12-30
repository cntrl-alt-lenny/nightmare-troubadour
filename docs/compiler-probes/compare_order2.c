/* main 0x0200fef0, TextureVram_FindReusablePalette. The bit field must stand on the left. With OTHER its shift moves
 * into the compare, `cmp r1, r3, lsr #12`, which 2.0 does for both orders. */
typedef unsigned int u32;
typedef struct Block {
    struct Block *next;
    u32 f4;
    void *source;
    u32 f0 : 2, notShared : 1, f3 : 9, address : 20;
} Block;
typedef struct { void *colours; u32 f4, address; } Query;
extern struct { char pad[0x910]; Block *palettes; } data_02184128;

Block *func_0200fef0(Query *query) {
    Block *node;

    for (node = data_02184128.palettes; node != 0; node = node->next) {
        if (node->notShared == 0) {
            if (node->source == query->colours) {
                return node;
            }
            if (node->notShared != 0) {
#ifndef OTHER
                if (node->address == query->address) {
#else
                if (query->address == node->address) {
#endif
                    return node;
                }
            }
        }
    }
    return 0;
}
