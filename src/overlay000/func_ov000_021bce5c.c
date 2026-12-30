typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

typedef struct {
    u32 unk0_0 : 4;
    u32 unk0_4 : 28;
    int unk4;
    int unk8;
} Unk_0225ced4;

typedef struct {
    u8 pad0[0x25b8];
    u16 unk25B8[0x60];
    u32 unk2678;
    u8 pad267C[0x54];
    int unk26D0;
    u32 unk26D4;
    u32 unk26D8_0 : 1;
    u32 unk26D8_1 : 1;
    u32 unk26D8_2 : 1;
} Unk_0225a858;

typedef struct {
    u8 pad0[0x678];
    u32 unk678;
    u8 pad67C[0x54];
    int unk6D0;
    u32 unk6D4;
} Ov000State;

extern Ov000State data_ov000_0225c858;
extern Unk_0225a858 data_ov000_0225a858;
extern Entry data_ov000_0225bd80[];

extern Entry *func_ov000_021bc934(int id);
extern int func_ov000_021bc994(int id);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_ov000_021bdd6c(Entry *items, int count);
extern void func_ov000_021bc8dc(int id, int count);
extern void func_ov000_021bd0a8(void);
extern Unk_0225ced4 *func_ov000_021be924(int index);
extern void func_ov000_021be8c4(int index);

/* The callers pass a value that is never read here. */
void func_ov000_021bce5c(u32 value) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    int id = data_ov000_0225c858.unk6D0;
    u32 i;
    u32 j;
    int mode;
    Entry *entries = func_ov000_021bc934(id);

    func_ov000_021bc994(id);
    Copy32(data_ov000_0225bd80, entries, data_ov000_0225c858.unk6D4 * sizeof(Entry));
    i = 0;
    if (i < data_ov000_0225c858.unk678) {
        do {
            for (j = 0; j < state->unk26D4; j++) {
                if (entries[j].unk0 == state->unk25B8[i]) {
                    if (entries[j].unk0_19 > 1) {
                        entries[j].unk0_19--;
                    } else {
                        func_ov000_021bdd6c(&entries[j], state->unk26D4 - j - 1);
                        state->unk26D4--;
                    }
                    break;
                }
            }
            i++;
        } while (i < state->unk2678);
    }
    func_ov000_021bc8dc(id, state->unk26D4);
    state->unk26D8_0 = 0;
    state->unk26D4 = 0;
    state->unk26D0 = 0;
    func_ov000_021bd0a8();
    mode = func_ov000_021be924(id)->unk0_0;
    func_ov000_021be8c4(id);
    func_ov000_021be924(id)->unk0_0 = mode;
}
