typedef struct {
    int unk0 : 20;
    int balance : 4;
    int unk0_24 : 8;
} Unk_02280230;

extern Unk_02280230 data_ov020_02280230;

void Ov020_AdjustLinkMessageBalance(int message, int sending) {
    switch (message) {
    case 2:
    case 3:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        if (sending != 0) {
            data_ov020_02280230.balance++;
        } else {
            data_ov020_02280230.balance--;
        }
        return;
    }
}
