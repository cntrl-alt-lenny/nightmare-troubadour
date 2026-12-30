typedef short s16;

typedef struct {
    s16 id;
    s16 unk2;
} Struct_0206af70;

extern Struct_0206af70 data_0206af70[];

Struct_0206af70 *func_ov020_0227654c(int id) {
    Struct_0206af70 *entry;

    for (entry = data_0206af70; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
