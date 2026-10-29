// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00489c40

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00489c40(undefined4 param_1,float *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,int param_6)

{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  int *piVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  uint *puVar11;
  int *piVar12;
  float *pfVar13;
  int *piVar14;
  uint *puVar15;
  float local_6ec;
  float local_6e8;
  float local_6e4;
  float local_6e0;
  float local_6dc;
  float local_6d8;
  float local_6d4;
  float local_6d0;
  float local_6cc;
  float local_6c8;
  int local_6c4;
  int local_6c0;
  float local_6bc;
  float local_6b8;
  float local_6b4;
  float local_6ac;
  float local_6a8;
  float local_6a4;
  float local_69c;
  float local_698;
  float local_694;
  float local_68c;
  float local_688;
  float local_684;
  undefined1 local_67c [28];
  uint auStack_660 [408];
  
  DAT_005ab2c8 = DAT_005ab2c8 + 1 & 0x80000001;
  if ((int)DAT_005ab2c8 < 0) {
    DAT_005ab2c8 = (DAT_005ab2c8 - 1 | 0xfffffffe) + 1;
  }
  if (DAT_005ab2c8 == 0) {
    piVar5 = &DAT_005aa7dc;
    iVar10 = 0x85e;
    do {
      piVar12 = piVar5 + -0x13;
      piVar14 = piVar5 + -9;
      for (iVar8 = 10; iVar8 != 0; iVar8 = iVar8 + -1) {
        *piVar14 = *piVar12;
        piVar12 = piVar12 + 1;
        piVar14 = piVar14 + 1;
      }
      if ((-1 < *piVar5) && (*piVar5 = iVar10, 0xff < iVar10)) {
        *piVar5 = 0xff;
      }
      iVar10 = iVar10 + -0x2a;
      piVar5 = piVar5 + -10;
    } while (0x29 < iVar10);
  }
  local_6d0 = *param_2;
  local_6cc = param_2[1];
  local_6ec = DAT_005aa000;
  local_6e0 = local_6d0 - DAT_005aa000;
  local_6c8 = param_2[2];
  local_6e8 = DAT_005aa004;
  local_6dc = local_6cc - DAT_005aa004;
  local_6e4 = DAT_005aa008;
  DAT_005a9fd8 = *param_2;
  local_6d8 = local_6c8 - DAT_005aa008;
  DAT_005a9fdc = param_2[1];
  DAT_005a9fe0 = param_2[2];
  local_6d4 = local_6e0 * local_6e0 + local_6d8 * local_6d8;
  if (SQRT(local_6dc * local_6dc + local_6d4) <= (float)_DAT_004c7020) {
    pfVar13 = (float *)&DAT_005a9fc0;
    do {
      *pfVar13 = *param_2;
      pfVar13[1] = param_2[1];
      pfVar13[2] = param_2[2];
      local_6ec = *param_2;
      local_6e8 = param_2[1] + _DAT_004c7114;
      local_6e4 = param_2[2];
      iVar10 = thunk_FUN_00444d60(&local_6ec,local_67c,0,0);
      if (iVar10 != 0) {
        local_6e8 = local_6e8 + (float)_DAT_004c7070;
        *pfVar13 = local_6ec;
        pfVar13[1] = local_6e8;
        pfVar13[2] = local_6e4;
      }
      pfVar13 = pfVar13 + 3;
    } while ((int)pfVar13 < 0x5a9fd8);
    DAT_005a9fe4 = -1;
  }
  else {
    thunk_FUN_0042cad0(&local_6bc);
    thunk_FUN_0042ce10(&local_6bc,param_5);
    fpatan((float10)local_6dc,SQRT((float10)local_6d4));
    uVar6 = __ftol();
    thunk_FUN_0042d0c0(&local_6bc,uVar6);
    fpatan((float10)local_6e0,(float10)local_6d8);
    uVar6 = __ftol();
    thunk_FUN_0042d230(&local_6bc,uVar6);
    thunk_FUN_0042cef0(&local_6bc,&local_6d0);
    DAT_005a9fe4 = -(uint)(DAT_005ab2a0 != 0);
    iVar10 = 0;
    do {
      fVar1 = *(float *)((int)&DAT_004dd638 + iVar10);
      fVar2 = *(float *)((int)&DAT_004dd63c + iVar10);
      fVar3 = *(float *)((int)&DAT_004dd640 + iVar10);
      pfVar13 = (float *)((int)&DAT_005a9fc0 + iVar10);
      *pfVar13 = local_6bc * fVar1 + local_6ac * fVar2 + local_69c * fVar3 + local_68c;
      *(float *)((int)&DAT_005a9fc4 + iVar10) =
           local_6b8 * fVar1 + local_6a8 * fVar2 + local_698 * fVar3 + local_688;
      *(float *)((int)&DAT_005a9fc8 + iVar10) =
           local_6b4 * fVar1 + local_6a4 * fVar2 + local_694 * fVar3 + local_684;
      local_6ec = *pfVar13;
      local_6e4 = *(float *)((int)&DAT_005a9fc8 + iVar10);
      local_6e8 = *(float *)((int)&DAT_005a9fc4 + iVar10) + _DAT_004c7114;
      iVar8 = thunk_FUN_00444d60(&local_6ec,local_67c,1,0);
      if (iVar8 == 0) {
        DAT_005a9fe4 = -1;
      }
      else {
        local_6e8 = local_6e8 + (float)_DAT_004c74b0;
        *pfVar13 = local_6ec;
        *(float *)((int)&DAT_005a9fc4 + iVar10) = local_6e8;
        *(float *)((int)&DAT_005a9fc8 + iVar10) = local_6e4;
      }
      iVar10 = iVar10 + 0xc;
    } while (iVar10 < 0x18);
  }
  if (param_6 == 0) {
    DAT_005a9fe4 = -1;
  }
  (*DAT_005ccdd0)(&local_6c4,&local_6c0);
  puVar9 = auStack_660 + 4;
  puVar11 = &DAT_005a9fc0;
  do {
    uVar7 = puVar11[9];
    if ((((int)uVar7 < 0) && (local_6c4 == 0x1002)) &&
       ((local_6c0 == 0x4742 ||
        (((local_6c0 == 0x4744 || (local_6c0 == 0x4749)) || (local_6c0 == 0x4750)))))) {
      puVar9[-4] = *puVar11;
      puVar9[-3] = puVar11[1];
      puVar9[-2] = puVar11[2];
      puVar15 = puVar11;
    }
    else {
      puVar9[-4] = *puVar11;
      puVar9[-3] = puVar11[1];
      puVar9[-2] = puVar11[2];
      puVar15 = puVar11 + 3;
    }
    *puVar9 = *puVar15;
    uVar4 = puVar15[2];
    puVar9[1] = puVar15[1];
    puVar9[2] = uVar4;
    if ((int)uVar7 < 0) {
      uVar7 = 0;
    }
    uVar7 = uVar7 << 0x18 | 0x3c3c3c;
    puVar11 = puVar11 + 10;
    puVar9[-1] = uVar7;
    puVar9[3] = uVar7;
    puVar9 = puVar9 + 8;
  } while ((int)puVar11 < 0x5aa7b8);
  thunk_FUN_00496940(param_1,auStack_660);
  return;
}


