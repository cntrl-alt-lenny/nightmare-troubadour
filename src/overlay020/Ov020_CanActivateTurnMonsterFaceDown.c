extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateTurnMonsterFaceDown(void) {
    return Ov020_CountActiveCards(0x135d) == 0;
}
