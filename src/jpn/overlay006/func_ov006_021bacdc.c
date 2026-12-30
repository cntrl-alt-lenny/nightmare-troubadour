#include "../game/save.h"
#include "../game/ov006_shared.h"
#include "../game/main_shared.h"

typedef signed short s16;

extern int data_ov006_021bce44[3];
extern Ov006_021bf234 data_ov006_021bceb4[3];
extern Ov006_021bf234 data_ov006_021bce84[3];
extern Ov006_021bf234 data_ov006_021bd174[36];
extern Ov006_021bf234 data_ov006_021bcf34[3][12];
extern Ov006_021bf234 data_ov006_021bd3b4[192];
extern Main_020974a8 data_02095b88;

extern int func_02018ad8(void);
extern int func_020272d8(int cardId);

int func_ov006_021bacdc(Ov006_021bb7dc *self) {
    Ov006_021bd748 *added;
    Ov006_021bd748 *node;
    int ok;
    Ov006_021bf234 *item;
    int i;
    int j;

    if (self->unk50 == 0) {
        self->unk54 = func_ov006_021bac7c(self);
        self->unk54->id = -1;
        self->unk54->unk10 = 0;
        self->unk54->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            node = func_ov006_021bac7c(self);
            node->id = -1;
            node->unk10 = &data_ov006_021bce84[i];
            func_ov006_021babf0(self, self->unk54, node, 0);
            for (j = 0; j < data_ov006_021bce44[i]; j++) {
                added = func_ov006_021bac7c(self);
                added->id = -1;
                added->unk10 = &data_ov006_021bcf34[i][j];
                func_ov006_021babf0(self, node, added, 0);
            }
        }
        self->unk5C = 0;
        for (i = 0; i < sizeof(data_ov006_021bd3b4) / sizeof(data_ov006_021bd3b4[0]); i++) {
            item = &data_ov006_021bd3b4[i];
            ok = 1;
            switch (item->unk4) {
            case 0:
                break;
            case 1:
                ok = func_02018ad8() > 2 ? ok : 0;
                break;
            case 2:
                ok = func_02018ad8() > 7 ? ok : 0;
                break;
            case 3:
                ok = func_02018ad8() == 10 ? ok : 0;
                break;
            case 4: {
                s16 index = item->unk6 - 0x1386;
                if ((u16)index <= 2) {
                    ok = func_020272d8(0x1386) || func_020272d8(0x1387) || func_020272d8(0x1388);
                } else {
                    ok = func_020272d8(item->unk6);
                }
                break;
            }
            }
            if (ok) {
                added = func_ov006_021bac7c(self);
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
                func_ov006_021babf0(self, node, added, 0);
                if (((1u << (i % 32)) & gSave.unkc64[i / 32]) == 0) {
                    self->unk5C = 1;
                }
            }
        }
    } else {
        self->unk58 = func_ov006_021bac7c(self);
        self->unk58->id = -1;
        self->unk58->unk10 = 0;
        self->unk58->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            added = func_ov006_021bac7c(self);
            added->id = -1;
            added->unk10 = &data_ov006_021bceb4[i];
            func_ov006_021babf0(self, self->unk58, added, 0);
        }
        self->unk60 = 0;
        for (i = 0; i < sizeof(data_ov006_021bd174) / sizeof(data_ov006_021bd174[0]); i++) {
            item = &data_ov006_021bd174[i];
            ok = 1;
            if (item->unk4 == 5) {
                if (data_02095b88.unkf4 < item->unk6) {
                    ok = 0;
                }
            }
            if (ok) {
                added = func_ov006_021bac7c(self);
                added->id = i;
                added->unk10 = item;
                node = self->unk58->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                func_ov006_021babf0(self, node, added, 0);
                if (((1u << (i % 32)) & gSave.unkc84[i / 32]) == 0) {
                    self->unk60 = 1;
                }
            }
        }
    }
    return 1;
}
