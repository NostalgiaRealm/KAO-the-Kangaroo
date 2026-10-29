/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040256d thunk_FUN_00477610
 * Signature and identifiers may be inferred. Body: 0040256d-00402571
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00477610(void)

{
  code *pcVar1;
  bool bVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  float *pfVar6;
  float10 fVar7;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float afStack_64 [11];
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_20;
  
  if (DAT_00578de0 == 0) {
    _DAT_0057fdf8 = DAT_00578d28;
    thunk_FUN_00428020(&fStack_74,&DAT_0057fdf4,&DAT_00578d24);
    fVar7 = (float10)thunk_FUN_0040b190(&fStack_74);
    _DAT_0057fdf4 = DAT_00578d24;
    _DAT_0057fdf8 = DAT_00578d28;
    _DAT_0057fdfc = DAT_00578d2c;
  }
  else {
    _DAT_0057fdf8 = *(float *)(DAT_00578de0 + 0x17c);
    thunk_FUN_00428020(&fStack_74,&DAT_0057fdf4,DAT_00578de0 + 0x178);
    fVar7 = (float10)thunk_FUN_0040b190(&fStack_74);
    _DAT_0057fdf4 = *(float *)(DAT_00578de0 + 0x178);
    _DAT_0057fdf8 = *(float *)(DAT_00578de0 + 0x17c);
    _DAT_0057fdfc = *(float *)(DAT_00578de0 + 0x180);
  }
  _DAT_005ab284 = (float)fVar7;
  uVar5 = 0;
  puVar4 = &DAT_0058d5b4;
  do {
    pcVar1 = (code *)*puVar4;
    if ((((pcVar1 == thunk_FUN_0047ef60) || (pcVar1 == (code *)&DAT_0040267b)) ||
        (pcVar1 == thunk_FUN_0047f660)) ||
       (((pcVar1 == (code *)&DAT_004021b7 || (pcVar1 == (code *)&DAT_00401375)) ||
        (pcVar1 == (code *)&DAT_00403125)))) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (((puVar4[0x30] == 0) && (puVar4[3] != 0)) &&
       (((DAT_005581d8 == 0 || (bVar2)) &&
        (((puVar4[0x2e] != 0 || ((&DAT_005b4c20)[puVar4[0x17] * 0x14] != 0)) || (puVar4[0x34] != 0))
        )))) {
      (*(code *)puVar4[1])(puVar4 + -3);
    }
    uVar5 = uVar5 + 1;
    puVar4 = puVar4 + 0x38;
  } while (uVar5 <= DAT_005ab27c);
  if (DAT_0055b07c != 0) {
    if (((DAT_00566044 == DAT_00565934) && (DAT_005aaf88 == 0)) && (DAT_00566040 < 8)) {
      uStack_20 = 1;
      uStack_30 = 0x44c;
      FUN_00477a10(0x2d,&fStack_68,0);
      fStack_68 = DAT_00578d24;
      afStack_64[0] = DAT_00578d28;
      afStack_64[1] = DAT_00578d2c;
      uStack_34 = 0x19;
      uStack_30 = 0x50;
      uStack_2c = 400;
      uStack_28 = 0x10;
      uStack_38 = 0;
      FUN_00477a10(0x2e,&fStack_68,0);
    }
    if (((DAT_00566044 == DAT_00566b58) || (DAT_00566044 == DAT_00565aa4)) &&
       ((DAT_005aaf88 == 0 && (DAT_00566040 == 6)))) {
      fStack_74 = 0.0;
      fStack_70 = 0.0;
      fStack_6c = 44.0;
      thunk_FUN_00466840(&fStack_74,&fStack_74,DAT_00578d1c._2_2_);
      fStack_68 = fStack_74 + DAT_00578d24;
      uStack_34 = 0x10;
      uStack_30 = 0x40;
      afStack_64[0] = fStack_70 + DAT_00578d28;
      uStack_2c = 400;
      uStack_28 = 0x20;
      uStack_38 = 0;
      afStack_64[1] = DAT_00578d2c + fStack_6c;
      FUN_00477a10(0x2e,&fStack_68,0);
    }
    if (((DAT_00566044 == DAT_005660a8) && (((byte)DAT_00557d3c & 7) == 0)) && (DAT_005ab2cc < 6)) {
      fStack_68 = 0.0;
      pfVar6 = afStack_64;
      for (iVar3 = 0x19; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar6 = 0.0;
        pfVar6 = pfVar6 + 1;
      }
      FUN_00477a10(0x33,&fStack_68,0);
      DAT_005ab2cc = DAT_005ab2cc + 1;
    }
    if (DAT_00566044 == 2) {
      DAT_005ab2cc = 0;
    }
  }
  return;
}

