typedef struct {
    unsigned int unk0_0 : 19;
    unsigned int unk0_19 : 8;
    unsigned int unk0_27 : 5;
} Unk_021bc80c;

extern Unk_021bc80c *func_ov000_021bc80c(int id, int card);

int func_ov000_021bc7e0(int id, int card) {
    Unk_021bc80c *entry = func_ov000_021bc80c(id, card);

    if (entry != 0) {
        return entry->unk0_19;
    }
    return 0;
}
