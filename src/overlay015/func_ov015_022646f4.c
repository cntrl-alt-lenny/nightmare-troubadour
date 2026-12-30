typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 12;
    u32 unk1C_12 : 1;
    u8 pad20[4];
} Unk022647a0;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern Unk022647a0 data_ov015_0226b424[];

extern Unk022647a0 *func_ov015_022647a0(Unk022647a0 *entries, int count);
extern int func_ov015_02264838(Unk022647a0 *entry);

int func_ov015_022646f4(void) {
    Unk022647a0 *entry = func_ov015_022647a0(data_ov015_0226b424, data_ov015_0226b4a8.unk490);

    if (entry == 0) {
        return 0;
    }
    return func_ov015_02264838(entry);
}
