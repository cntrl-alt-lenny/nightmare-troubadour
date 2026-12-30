struct G3dTex;

extern void DC_StoreAll(void);
extern void NNS_G3dTexLoad(struct G3dTex *tex, int beginAndEnd);

int func_ov000_021b95fc(struct G3dTex *tex)
{
    DC_StoreAll();
    NNS_G3dTexLoad(tex, 1);
    return 1;
}
