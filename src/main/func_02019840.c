typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 6;
    u32 unk0_8 : 24;
} UnkFlags_02019a88;

typedef struct {
    u8 pad0[0x3dc];
    UnkFlags_02019a88 unk3DC[44];
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02019840(int a, u32 b) {
    UnkStruct_02019a88 *state = func_02019a88();
    int count = 0;
    int i;

    if (b == state->unk3DC[a - 1].unk0_0) {
        return;
    }
    if (b != 0) {
        for (i = 0; i < 37; i++) {
            if (state->unk3DC[i].unk0_0) {
                count++;
            }
        }
    }
    state->unk3DC[a - 1].unk0_0 = b;
    state->unk3DC[a - 1].unk0_2 = count;
}
