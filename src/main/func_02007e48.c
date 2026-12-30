typedef struct {
    unsigned char pad0[0xe00];
    int unke00;
} Struct_02094160;

typedef struct {
    unsigned char pad0[0x700];
    int unk700;
} Struct_02096fa8;

extern Struct_02094160 gSharedState;
extern Struct_02096fa8 data_02096fa8;

void func_02007e48(void) {
    data_02096fa8.unk700 = gSharedState.unke00;
}
