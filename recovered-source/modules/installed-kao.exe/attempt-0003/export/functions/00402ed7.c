/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ed7 thunk_FUN_0049ffc0
 * Signature and identifiers may be inferred. Body: 00402ed7-00402edb
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0049ffc0(void)

{
  uint *puVar1;
  float fVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  float10 fVar8;
  float10 extraout_ST0;
  int iStack_24;
  int iStack_20;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  DAT_005ef388 = DAT_0055ad34;
  DAT_005ef38c = 1;
  if (DAT_0055ad34 != 0) {
    fStack_18 = _DAT_0055b1a8 - _DAT_0055b19c;
    fStack_14 = _DAT_0055b1ac - _DAT_0055b1a0;
    DAT_005ef378 = 0x10;
    fStack_10 = _DAT_0055b1b0 - _DAT_0055b1a4;
    DAT_005ef374 = 0x10;
    fVar2 = SQRT(fStack_18 * fStack_18 + fStack_14 * fStack_14 + fStack_10 * fStack_10);
    if (1.0 <= fVar2) {
      fVar2 = 1024.0 / fVar2;
      fStack_18 = fStack_18 * fVar2;
      fStack_14 = fStack_14 * fVar2;
      fStack_10 = fStack_10 * fVar2;
      iVar4 = __ftol();
      DAT_005ef374 = ((int)(iVar4 + (iVar4 >> 0x1f & 0x3ffU)) >> 10) + 0x10;
    }
    else {
      fStack_18 = 1.0;
      fStack_14 = 0.0;
      fStack_10 = 0.0;
    }
    thunk_FUN_00466840(&fStack_c,&fStack_18,0x4000);
    DAT_005ef37c = (DAT_005ef374 + 1) * (DAT_005ef378 + 1);
    DAT_005ef380 = thunk_FUN_0049a540(DAT_005ef37c * 0x10,0x42,
                                      s_C__Tate_Tatuator_denis_asrc_sea__004df618);
    DAT_005ef384 = thunk_FUN_0049a540(DAT_005ef37c << 5,0x43,
                                      s_C__Tate_Tatuator_denis_asrc_sea__004df618);
    iStack_20 = 0;
    iStack_24 = -8;
    iVar4 = DAT_005ef374;
    do {
      iVar6 = 0;
      if (-1 < iVar4) {
        fVar8 = (float10)iStack_24;
        iVar5 = iStack_20 << 5;
        iVar7 = iStack_20 << 4;
        do {
          pfVar3 = (float *)(DAT_005ef380 + iVar7);
          iStack_20 = iStack_20 + 1;
          fVar2 = (float)(iVar6 + -8);
          puVar1 = (uint *)(iVar5 + 0x1c + DAT_005ef384);
          iVar7 = iVar7 + 0x10;
          iVar5 = iVar5 + 0x20;
          *pfVar3 = fStack_18 * fVar2 + _DAT_0055b19c;
          pfVar3[1] = fStack_14 * fVar2 + _DAT_0055b1a0;
          pfVar3[2] = fStack_10 * fVar2 + _DAT_0055b1a4;
          *pfVar3 = (float)((float10)fStack_c * fVar8 + (float10)*pfVar3);
          pfVar3[1] = (float)((float10)fStack_8 * fVar8 + (float10)pfVar3[1]);
          pfVar3[2] = (float)((float10)fStack_4 * fVar8 + (float10)pfVar3[2]);
          iVar4 = __ftol();
          if (iVar4 < 0) {
            iVar4 = 0;
          }
          else if (0xff < iVar4) {
            iVar4 = 0xff;
          }
          iVar6 = iVar6 + 1;
          *puVar1 = iVar4 << 0x18 | DAT_0055b088 & 0xffffff;
          iVar4 = DAT_005ef374;
          fVar8 = extraout_ST0;
        } while (iVar6 <= DAT_005ef374);
      }
      iStack_24 = iStack_24 + 1;
    } while (iStack_24 < 9);
    DAT_004df614 = thunk_FUN_00494050(&DAT_0055af68);
    DAT_005ef370 = thunk_FUN_00494020(DAT_004df614);
  }
  return;
}

