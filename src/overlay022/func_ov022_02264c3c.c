typedef struct {
    char pad0[0x204];
    int unk204;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x108];
    int unk108;
} UnkOv022_02268e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern UnkOv022_02268e44 data_ov022_02268e44;

int func_ov022_02264c3c(void) {
    return data_ov022_02267e44.unk204 + 2 + data_ov022_02268e44.unk108;
}
