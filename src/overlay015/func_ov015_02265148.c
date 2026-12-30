typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
} Ov000State;

typedef struct {
    u8 pad0[0x1ac];
    const char *unk1AC;
} UnkEntry;

extern Ov000State data_ov015_0226b4a8;
extern UnkEntry data_ov015_02269924[];
extern void func_ov015_02266344(const char *path);

void func_ov015_02265148(void) {
    UnkEntry *entry = &data_ov015_02269924[data_ov015_0226b4a8.unk494_0];

    func_ov015_02266344(entry->unk1AC);
}
