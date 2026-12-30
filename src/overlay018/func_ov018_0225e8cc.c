typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 unk0;
    char pad4[0x10];
} Ov018Item;

typedef struct {
    char pad0[0x12c];
    Ov018Item unk12c[4];
    char pad17c[0x140];
    s32 unk2bc;
    s32 unk2c0;
    u32 unk2c4_0 : 9;
    u32 unk2c4_9 : 2;
    s32 unk2c4_11 : 10;
    u32 unk2c4_21 : 4;
    u32 unk2c4_25 : 7;
} Struct_ov018_022602c0;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern Struct_ov018_022602c0 data_ov018_022602c0;
extern Unk02094c60 data_02094c60;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int func_ov018_0225e8cc(void)
{
    Struct_ov018_022602c0 *state = &data_ov018_022602c0;
    int index;

    index = state->unk2c4_21;
    if (Touch_IsHeld() || func_02006590()) {
        return 0;
    }
    if (data_02094c60.unk44 & 0x10) {
        state->unk12c[index == 4 ? 0 : (index + 1) % 4].unk0 |= 4;
        state->unk2c4_9 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk44 & 0x20) {
        if (index != 0) {
            index--;
        } else {
            index = 3;
        }
        state->unk12c[index].unk0 |= 4;
        state->unk2c4_9 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk44 & 2) {
        state->unk2c4_21 = 3;
        state->unk12c[state->unk2c4_21].unk0 |= 4;
        state->unk2c4_9 = 0;
    }
    return 0;
}
