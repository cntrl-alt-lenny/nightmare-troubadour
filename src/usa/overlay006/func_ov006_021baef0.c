#include "../game/save.h"
#include "../game/ov006_shared.h"
#include "../game/main_shared.h"

typedef signed short s16;

extern int data_ov006_021bd044[3];
extern Ov006_021bf234 data_ov006_021bd0b4[3];
extern Ov006_021bf234 data_ov006_021bd084[3];
extern Ov006_021bf234 data_ov006_021bd374[36];
extern Ov006_021bf234 data_ov006_021bd134[3][12];
extern Ov006_021bf234 data_ov006_021bd5b4[192];
extern Main_020974a8 data_02095be8;

extern int func_02018b20(void);
extern int func_02027320(int cardId);

int func_ov006_021baef0(Ov006_021bb7dc *self) {
    Ov006_021bd748 *added;
    Ov006_021bd748 *node;
    int ok;
    Ov006_021bf234 *item;
    int i;
    int j;

    if (self->unk50 == 0) {
        self->unk54 = func_ov006_021bae90(self);
        self->unk54->id = -1;
        self->unk54->unk10 = 0;
        self->unk54->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            node = func_ov006_021bae90(self);
            node->id = -1;
            node->unk10 = &data_ov006_021bd084[i];
            func_ov006_021bae04(self, self->unk54, node, 0);
            for (j = 0; j < data_ov006_021bd044[i]; j++) {
                added = func_ov006_021bae90(self);
                added->id = -1;
                added->unk10 = &data_ov006_021bd134[i][j];
                func_ov006_021bae04(self, node, added, 0);
            }
        }
        self->unk5C = 0;
        for (i = 0; i < sizeof(data_ov006_021bd5b4) / sizeof(data_ov006_021bd5b4[0]); i++) {
            item = &data_ov006_021bd5b4[i];
            ok = 1;
            switch (item->unk4) {
            case 0:
                break;
            case 1:
                ok = func_02018b20() > 2 ? ok : 0;
                break;
            case 2:
                ok = func_02018b20() > 7 ? ok : 0;
                break;
            case 3:
                ok = func_02018b20() == 10 ? ok : 0;
                break;
            case 4: {
                s16 index = item->unk6 - 0x1386;
                if ((u16)index <= 2) {
                    ok = func_02027320(0x1386) || func_02027320(0x1387) || func_02027320(0x1388);
                } else {
                    ok = func_02027320(item->unk6);
                }
                break;
            }
            }
            if (ok) {
                added = func_ov006_021bae90(self);
                added->id = i;
                added->unk10 = item;
                node = self->unk54->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                node = node->child;
                for (j = 0; j < item->unk2; j++) {
                    node = node->next;
                }
                func_ov006_021bae04(self, node, added, 0);
                if (((1u << (i % 32)) & gSave.unkc64[i / 32]) == 0) {
                    self->unk5C = 1;
                }
            }
        }
    } else {
        self->unk58 = func_ov006_021bae90(self);
        self->unk58->id = -1;
        self->unk58->unk10 = 0;
        self->unk58->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            added = func_ov006_021bae90(self);
            added->id = -1;
            added->unk10 = &data_ov006_021bd0b4[i];
            func_ov006_021bae04(self, self->unk58, added, 0);
        }
        self->unk60 = 0;
        for (i = 0; i < sizeof(data_ov006_021bd374) / sizeof(data_ov006_021bd374[0]); i++) {
            item = &data_ov006_021bd374[i];
            ok = 1;
            if (item->unk4 == 5) {
                if (data_02095be8.unkf4 < item->unk6) {
                    ok = 0;
                }
            }
            if (ok) {
                added = func_ov006_021bae90(self);
                added->id = i;
                added->unk10 = item;
                node = self->unk58->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                func_ov006_021bae04(self, node, added, 0);
                if (((1u << (i % 32)) & gSave.unkc84[i / 32]) == 0) {
                    self->unk60 = 1;
                }
            }
        }
    }
    return 1;
}
