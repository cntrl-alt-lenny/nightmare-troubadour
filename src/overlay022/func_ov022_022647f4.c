typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    char unk1[0x17];
    u32 unk18;
    int unk1c;
    char pad20[0xe0];
} UnkOv022Entry;

typedef struct {
    char pad0[0x204];
    int unk204;
    UnkOv022Entry unk208[15];
    int unk1108;
    int unk110c[30];
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern int func_02007cc0(int index);
extern int func_02007b34(int index, UnkOv022Entry *entry);
extern int func_02007cd0(int index, int bit);

void func_ov022_022647f4(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int mask;
    int i;

    scene->unk204 = 0;
    mask = func_02007cc0(0);
    for (i = 0; i < 15; i++) {
        if ((mask & (1 << i)) && func_02007b34(i, &scene->unk208[scene->unk204])) {
            if (scene->unk208[scene->unk204].unk18 >= 0x28) {
                scene->unk204++;
            }
        }
    }
    scene->unk1108 = 0;
    for (i = 0; i < 30; i++) {
        if (func_02007cd0(1, i)) {
            scene->unk110c[scene->unk1108++] = i;
        }
    }
}
