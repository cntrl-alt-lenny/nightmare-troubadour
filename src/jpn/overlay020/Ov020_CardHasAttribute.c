typedef unsigned int u32;

extern u32 Card_GetAttribute(int id);

int Ov020_CardHasAttribute(int id, int attribute) {
    if (attribute == Card_GetAttribute(id)) {
        return 1;
    }
    if (id == 0x18c7) {
        switch (attribute) {
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        }
    }
    return 0;
}
