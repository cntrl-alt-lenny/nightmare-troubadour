typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[6];
    u16 entriesOffset;
} Dict;

typedef struct {
    char pad0[0xc];
    Dict dict;
} Resource;

typedef struct {
    u16 unk0;
    u16 unk2;
} Key;

typedef struct {
    u16 numKeys;
    u16 unk2;
    short unk4;
    u16 keysOffset;
} KeyTrack;

extern void *func_0203b120(Resource *res, u32 index);

Key *func_0203b13c(Resource *res, u32 index, u32 frame) {
    KeyTrack *track = func_0203b120(res, index);
    Key *keys = (Key *)((u8 *)res + track->keysOffset);
    u32 i = (track->unk4 * frame) >> 12;

    while (i != 0 && keys[i].unk0 >= frame) {
        i--;
    }
    while (i + 1 < track->numKeys && (keys + i + 1)->unk0 <= frame) {
        i++;
    }
    return &keys[i];
}
