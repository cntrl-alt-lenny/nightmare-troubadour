typedef unsigned char u8;

typedef struct {
    char pad0[0x40];
    u8 unk40[0x10];
} UnkStruct_02060f9c;

typedef struct UnkStruct_02019a88 UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02018ce0(void);
extern int func_02012ff4(void);

extern UnkStruct_02060f9c data_02060f9c[];

int func_02018598(void) {
    UnkStruct_02060f9c *entry;

    func_02019a88();
    entry = &data_02060f9c[func_02018ce0()];
    return entry->unk40[func_02012ff4()];
}
