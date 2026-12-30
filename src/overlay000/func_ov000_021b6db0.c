typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Entry;

typedef struct {
    char pad0[0x18];
    u32 unk18_0 : 13;
    u32 unk18_13 : 4;
    u32 unk18_17 : 4;
    u32 unk18_21 : 4;
    u32 unk18_25 : 4;
    u32 unk18_29 : 3;
    char pad1c[4];
    u32 unk20;
    char pad24[8];
    Entry unk2c;
    Entry unk34[8];
} Ov000Unk;

extern const short gSinCosTable[];
extern u16 *Layer_GetMap(int layer);
extern int func_ov000_021b7684(Ov000Unk *obj, int x, int y, Entry *cur);

void func_ov000_021b6db0(Ov000Unk *obj, Entry rect, int step) {
    u16 *map;
    u16 tile;
    int i;
    int j;
    Entry cur;

    map = Layer_GetMap(obj->unk18_13);
    map += rect.unk2 * 32;
    cur.unk0 = rect.unk0;
    cur.unk2 = rect.unk2;
    cur.unk4 = rect.unk0 + ((gSinCosTable[((step << 6) >> 4) * 2] * (rect.unk4 - rect.unk0)) >> 12);
    cur.unk6 = rect.unk2 + ((gSinCosTable[((step << 6) >> 4) * 2] * (rect.unk6 - rect.unk2)) >> 12);
    map += rect.unk0;
    if (cur.unk4 < cur.unk0 + 3) {
        cur.unk4 = cur.unk0 + 3;
    }
    if (cur.unk6 < cur.unk2 + 3) {
        cur.unk6 = cur.unk2 + 3;
    }

    tile = func_ov000_021b7684(obj, cur.unk0, cur.unk2, &cur);
    if (tile != 0) {
        map[-32] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + tile);
        *map = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 9);
    } else {
        *map = (obj->unk18_21 << 12) | (obj->unk20 >> 5);
    }

    for (i = 0; i < cur.unk4 - cur.unk0 - 2; i++) {
        tile = func_ov000_021b7684(obj, cur.unk0 + 1 + i, cur.unk2, &cur);
        if (tile != 0) {
            map[i + 1 - 32] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + tile);
            if (tile == 0x10) {
                map[i + 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 12);
            } else if (tile == 0xf) {
                map[i + 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 11);
            } else {
                map[i + 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 8);
            }
        } else {
            map[i + 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 1);
        }
    }

    tile = func_ov000_021b7684(obj, cur.unk4 - 1, cur.unk2, &cur);
    if (tile != 0) {
        map[cur.unk4 - cur.unk0 - 1 - 32] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + tile);
        map[cur.unk4 - cur.unk0 - 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 10);
    } else {
        map[cur.unk4 - cur.unk0 - 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 2);
    }

    map += 32;
    for (j = 0; j < cur.unk6 - cur.unk2 - 2; j++) {
        *map = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 3);
        for (i = 0; i < cur.unk4 - cur.unk0 - 2; i++) {
            map[i + 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 8);
        }
        map[cur.unk4 - cur.unk0 - 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 7);
        map += 32;
    }

    *map = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 4);
    for (i = 0; i < cur.unk4 - cur.unk0 - 2; i++) {
        map[i + 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 5);
    }
    map[cur.unk4 - cur.unk0 - 1] = (obj->unk18_21 << 12) | ((obj->unk20 >> 5) + 6);
}
