typedef struct {
    int unk0;
} Item;

void func_ov000_021bdd6c(Item *items, int count) {
    int i;

    for (i = 0; i < count; i++) {
        items[i] = items[i + 1];
    }
}
