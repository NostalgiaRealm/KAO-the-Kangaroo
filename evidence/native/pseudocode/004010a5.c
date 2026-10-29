// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004010a5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00421900(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  float *pfVar5;
  undefined4 *puVar6;
  float *pfVar7;
  bool bVar8;
  float afStack_3c0 [19];
  undefined4 uStack_374;
  char *pcStack_370;
  undefined4 uStack_36c;
  float *pfStack_368;
  undefined4 uStack_364;
  float *pfStack_360;
  undefined4 *puStack_35c;
  undefined *puStack_358;
  float afStack_348 [17];
  undefined4 uStack_304;
  undefined4 auStack_2e0 [94];
  float fStack_168;
  float fStack_164;
  undefined4 uStack_160;
  
  param_1[0x46] = 0;
  if (DAT_0052389c == 0) {
    if (param_1[0x84] == 7) {
      if (param_1[0xd] == 0) {
        param_1[3] = 0x42000000;
      }
      if (param_1[0xd] != 0x46) goto LAB_00421982;
    }
    else if ((uint)param_1[0xd] < 0x31) goto LAB_00421982;
    puStack_358 = (undefined *)0x421956;
    thunk_FUN_0046d8d0();
    puStack_358 = (undefined *)0x0;
    puStack_35c = (undefined4 *)0x0;
    pfStack_360 = (float *)0x0;
    uStack_364 = 0;
    pfStack_368 = (float *)0x0;
    uStack_36c = 1;
    pcStack_370 = s_engine_enter_004cf5d4;
    DAT_0052389c = 1;
    uStack_374 = 0x421976;
    uStack_36c = thunk_FUN_0049e5c0();
    pcStack_370 = (char *)0x42197f;
    thunk_FUN_0049e620();
  }
LAB_00421982:
  if ((param_1[0x84] == 7) && (0xa9 < (uint)param_1[0xd])) {
    if (param_1[0xd] == 0xaa) {
      puStack_358 = &DAT_004cf254;
      puStack_35c = (undefined4 *)0x4219a5;
      thunk_FUN_0044cd20();
      return;
    }
  }
  else {
    if (param_1[0xe] - 2 <= (uint)param_1[0xd]) {
      puStack_358 = &DAT_004cf254;
      *(undefined1 *)(param_1 + 0x18) = 8;
      puStack_35c = (undefined4 *)0x4219cd;
      thunk_FUN_0044cd20();
    }
    uVar1 = param_1[0xd];
    bVar8 = false;
    if (uVar1 == 10) {
      if ((param_1[0x84] == 4) && (param_1[0x97] == -1)) {
        puStack_358 = (undefined *)0x0;
        puVar4 = param_1;
        puVar6 = auStack_2e0;
        for (iVar3 = 0xb8; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar6 = *puVar4;
          puVar4 = puVar4 + 1;
          puVar6 = puVar6 + 1;
        }
        puStack_35c = auStack_2e0;
        pfStack_360 = (float *)0x421a05;
        thunk_FUN_00408660();
        afStack_348[1] = fStack_164 - _DAT_004c75c4;
        afStack_348[0] = fStack_168;
        pfStack_360 = (float *)0x1;
        pfStack_368 = afStack_348;
        uStack_364 = 0;
        uStack_36c = 0x34;
        afStack_348[2] = (float)uStack_160;
        uStack_304 = 0xff5050;
        pcStack_370 = (char *)0x421a4f;
        uVar2 = thunk_FUN_004764e0();
        param_1[0x97] = uVar2;
      }
      uVar1 = param_1[0xd];
      bVar8 = uVar1 == 10;
    }
    if (((9 < uVar1 && !bVar8) && (param_1[0x84] == 4)) && (param_1[0x97] != -1)) {
      puStack_358 = (undefined *)0x0;
      puStack_35c = param_1;
      pfStack_360 = (float *)0x421a7c;
      thunk_FUN_00408660();
      uStack_364 = param_1[0x97];
      pfStack_360 = afStack_348;
      pfStack_368 = (float *)0x421a8d;
      thunk_FUN_00477220();
      uStack_304 = 0xff5050;
      puStack_358 = (undefined *)0x0;
      afStack_348[0] = (float)param_1[2];
      uVar2 = param_1[0x97];
      afStack_348[1] = (float)param_1[0x5f] - _DAT_004c75c4;
      afStack_348[2] = (float)param_1[4];
      pfVar5 = afStack_348;
      pfVar7 = afStack_3c0;
      for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar7 = *pfVar5;
        pfVar5 = pfVar5 + 1;
        pfVar7 = pfVar7 + 1;
      }
      thunk_FUN_00477190(uVar2);
    }
  }
  return;
}


