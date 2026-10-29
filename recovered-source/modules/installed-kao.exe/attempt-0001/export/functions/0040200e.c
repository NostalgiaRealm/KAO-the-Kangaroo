/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040200e thunk_FUN_004a0470
 * Signature and identifiers may be inferred. Body: 0040200e-00402012
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a0470(void)

{
  float fVar1;
  float *pfVar2;
  uint uVar3;
  int iVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float10 fVar12;
  int iStack_1fc;
  int iStack_1f8;
  float fStack_1f4;
  int iStack_1f0;
  float fStack_1ec;
  float fStack_1e4;
  int iStack_1e0;
  int iStack_1dc;
  int iStack_1d8;
  float afStack_1d4 [12];
  float fStack_1a4;
  float fStack_1a0;
  float fStack_184;
  float fStack_180;
  float fStack_164;
  float fStack_160;
  undefined4 uStack_154;
  float fStack_150;
  undefined4 uStack_14c;
  undefined1 auStack_148 [64];
  float afStack_108 [65];
  
  if ((DAT_005ef388 != 0) && (DAT_005ef38c != 0)) {
    uStack_154 = 0;
    uStack_14c = 0;
    fStack_150 = (float)(&DAT_00628c7c)[DAT_00557d3c * 0x19 & 0x1fff] * 10.0;
    thunk_FUN_0042cad0();
    thunk_FUN_0042cef0(auStack_148,&uStack_154);
    thunk_FUN_0042cbd0(auStack_148,auStack_148,&DAT_0057d728);
    thunk_FUN_00494f00(DAT_005ef384,DAT_005ef380,auStack_148,DAT_005ef37c);
    if (-1 < DAT_004df614) {
      thunk_FUN_00494c90();
    }
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(3,DAT_005ef370);
    (*DAT_005ccda8)(1,0);
    (*DAT_005ccda8)(2,5);
    iStack_1f0 = 0;
    iStack_1fc = 0;
    iVar6 = DAT_005ef384;
    iVar4 = DAT_005ef374;
    if (0 < DAT_005ef378) {
      do {
        iStack_1f8 = 0;
        if (0 < iVar4) {
          iVar7 = iStack_1f0 << 5;
          do {
            iVar10 = (iVar4 + 1 + iStack_1f0) * 0x20;
            iVar8 = (iVar4 + 2 + iStack_1f0) * 0x20;
            iVar11 = iVar10 + iVar6;
            iVar9 = iVar8 + iVar6;
            fStack_1e4 = (float)(iVar6 + iVar7);
            iStack_1e0 = iVar6 + 0x20 + iVar7;
            iStack_1dc = iVar9;
            iStack_1d8 = iVar11;
            if (((*(uint *)((int)fStack_1e4 + 0x18) &
                 *(uint *)(iVar10 + 0x18 + iVar6) & *(uint *)(iVar8 + 0x18 + iVar6) &
                 *(uint *)(iStack_1e0 + 0x18)) == 0) &&
               ((uint)*(byte *)(iVar11 + 0x1f) + (uint)*(byte *)(iVar9 + 0x1f) +
                (uint)*(byte *)(iStack_1e0 + 0x1f) + (uint)*(byte *)((int)fStack_1e4 + 0x1f) != 0))
            {
              pfVar5 = &fStack_1e4;
              iVar6 = 4;
              pfVar2 = afStack_1d4 + 2;
              do {
                fVar1 = *pfVar5;
                pfVar5 = pfVar5 + 1;
                iVar6 = iVar6 + -1;
                pfVar2[-2] = *(float *)((int)fVar1 + 0x10);
                pfVar2[-1] = *(float *)((int)fVar1 + 0x14);
                *pfVar2 = *(float *)((int)fVar1 + 8);
                pfVar2[1] = *(float *)((int)fVar1 + 0xc);
                pfVar2[4] = *(float *)((int)fVar1 + 0x1c);
                pfVar2[5] = fVar1;
                pfVar2 = pfVar2 + 8;
              } while (iVar6 != 0);
              afStack_1d4[4] = (float)iStack_1f8 * _DAT_0055ae5c;
              afStack_1d4[5] = (float)iStack_1fc * _DAT_0055b1b8;
              fStack_1a4 = (float)(iStack_1f8 + 1) * _DAT_0055ae5c;
              fStack_180 = (float)(iStack_1fc + 1) * _DAT_0055b1b8;
              fStack_1f4 = afStack_1d4[4];
              if (fStack_1a4 < afStack_1d4[4]) {
                fStack_1f4 = fStack_1a4;
              }
              fVar1 = fStack_1a4;
              if (afStack_1d4[4] < fStack_1a4) {
                fVar1 = afStack_1d4[4];
              }
              if (fStack_1f4 <= fVar1) {
                fVar1 = fStack_1f4;
              }
              fStack_1a0 = afStack_1d4[5];
              fStack_184 = fStack_1a4;
              fStack_164 = afStack_1d4[4];
              fStack_160 = fStack_180;
              fVar12 = (float10)FUN_004b49eb((double)fVar1);
              afStack_1d4[4] = (float)((float10)afStack_1d4[4] - fVar12);
              fStack_1a4 = (float)((float10)fStack_1a4 - fVar12);
              fStack_184 = (float)((float10)fStack_184 - fVar12);
              fStack_164 = (float)((float10)fStack_164 - fVar12);
              if (fStack_160 <= fStack_180) {
                fStack_1ec = fStack_160;
              }
              else {
                fStack_1ec = fStack_180;
              }
              fVar1 = fStack_1a0;
              if (afStack_1d4[5] < fStack_1a0) {
                fVar1 = afStack_1d4[5];
              }
              if (fStack_1ec <= fVar1) {
                fVar1 = fStack_1ec;
              }
              fVar12 = (float10)FUN_004b49eb((double)fVar1);
              afStack_1d4[5] = (float)((float10)afStack_1d4[5] - fVar12);
              fStack_1a0 = (float)((float10)fStack_1a0 - fVar12);
              fStack_180 = (float)((float10)fStack_180 - fVar12);
              fStack_160 = (float)((float10)fStack_160 - fVar12);
              uVar3 = *(uint *)(iVar11 + 0x18) | *(uint *)(iVar9 + 0x18) |
                      *(uint *)(iStack_1e0 + 0x18) | *(uint *)((int)fStack_1e4 + 0x18);
              if ((uVar3 & 0x10) == 0) {
                if ((uVar3 & 0x20) != 0) {
                  iVar8 = thunk_FUN_00495a20(afStack_108,afStack_1d4,4,1);
                  goto LAB_004a082c;
                }
                pfVar5 = afStack_1d4;
                iVar8 = 4;
              }
              else {
                iVar8 = thunk_FUN_00495520(afStack_108,afStack_1d4,4,1);
LAB_004a082c:
                pfVar5 = afStack_108;
                iVar6 = DAT_005ef384;
                iVar4 = DAT_005ef374;
                if (iVar8 < 3) goto LAB_004a0849;
              }
              thunk_FUN_00439550(pfVar5,iVar8);
              iVar6 = DAT_005ef384;
              iVar4 = DAT_005ef374;
            }
LAB_004a0849:
            iStack_1f0 = iStack_1f0 + 1;
            iVar7 = iVar7 + 0x20;
            iStack_1f8 = iStack_1f8 + 1;
          } while (iStack_1f8 < iVar4);
        }
        iStack_1f0 = iStack_1f0 + 1;
        iStack_1fc = iStack_1fc + 1;
      } while (iStack_1fc < DAT_005ef378);
    }
  }
  return;
}

