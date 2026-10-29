/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013c5 thunk_FUN_0042dc50
 * Signature and identifiers may be inferred. Body: 004013c5-004013c9
 * Decompiler message: 
 */

void thunk_FUN_0042dc50(float *param_1,float *param_2)

{
  short sVar1;
  float fVar2;
  float *pfVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  fVar2 = *param_2;
  if (fVar2 == 9.18341e-41) {
    thunk_FUN_004980a0(param_1,param_2 + 1);
LAB_0042dcbb:
    param_1[0xc] = param_2[0xd];
    param_1[0xd] = param_2[0xe];
    param_1[0xe] = param_2[0xf];
    if (param_2[0x11] == 1.0) {
      return;
    }
    iVar6 = 3;
    do {
      iVar5 = 3;
      pfVar3 = param_1;
      do {
        iVar5 = iVar5 + -1;
        *pfVar3 = param_2[0x11] * *pfVar3;
        pfVar3 = pfVar3 + 1;
      } while (iVar5 != 0);
      param_1 = param_1 + 4;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    return;
  }
  if (fVar2 == 9.18313e-41) {
    thunk_FUN_004988d0(auStack_50,param_2 + 1,param_2[4]);
    thunk_FUN_004980a0(param_1,auStack_50);
    goto LAB_0042dcbb;
  }
  if (fVar2 == 9.18327e-41) {
    pfVar7 = param_1;
    pfVar3 = param_2;
    for (iVar6 = 0xc; pfVar3 = pfVar3 + 1, iVar6 != 0; iVar6 = iVar6 + -1) {
      *pfVar7 = *pfVar3;
      pfVar7 = pfVar7 + 1;
    }
    goto LAB_0042dcbb;
  }
  fVar2 = param_2[0x11];
  param_1[1] = 0.0;
  *param_1 = fVar2;
  param_1[2] = 0.0;
  param_1[4] = 0.0;
  param_1[5] = fVar2;
  param_1[10] = fVar2;
  param_1[6] = 0.0;
  param_1[8] = 0.0;
  param_1[9] = 0.0;
  param_1[0xc] = 0.0;
  param_1[0xd] = 0.0;
  param_1[0xe] = 0.0;
  sVar1 = *(short *)(param_2 + 1);
  uVar4 = (uint)*param_2 & 3;
  if (uVar4 == 0) {
    if (sVar1 != 0) {
      thunk_FUN_0042cf30(auStack_40,sVar1);
      goto LAB_0042dd8e;
    }
  }
  else if (uVar4 == 1) {
    if (sVar1 != 0) {
      thunk_FUN_0042cfb0(auStack_40,sVar1);
      goto LAB_0042dd8e;
    }
  }
  else if ((uVar4 == 2) && (sVar1 != 0)) {
    thunk_FUN_0042d040(auStack_40,sVar1);
LAB_0042dd8e:
    FUN_0042d880(param_1,param_1,auStack_40);
  }
  sVar1 = *(short *)((int)param_2 + 6);
  uVar4 = (int)*param_2 >> 2 & 3;
  if (uVar4 == 0) {
    if (sVar1 != 0) {
      thunk_FUN_0042cf30(auStack_40,sVar1);
LAB_0042dde6:
      FUN_0042d880(param_1,param_1,auStack_40);
    }
  }
  else if (uVar4 == 1) {
    if (sVar1 != 0) {
      thunk_FUN_0042cfb0(auStack_40,sVar1);
      goto LAB_0042dde6;
    }
  }
  else if (uVar4 == 2) {
    thunk_FUN_0042d3b0(param_1,sVar1);
  }
  sVar1 = *(short *)(param_2 + 2);
  uVar4 = (int)*param_2 >> 4 & 3;
  if (uVar4 == 0) {
    if (sVar1 == 0) goto LAB_0042de48;
    thunk_FUN_0042cf30(auStack_40,sVar1);
  }
  else {
    if (uVar4 != 1) {
      if (uVar4 == 2) {
        thunk_FUN_0042d3b0(param_1,sVar1);
      }
      goto LAB_0042de48;
    }
    if (sVar1 == 0) goto LAB_0042de48;
    thunk_FUN_0042cfb0(auStack_40,sVar1);
  }
  FUN_0042d880(param_1,param_1,auStack_40);
LAB_0042de48:
  param_1[0xc] = param_2[0xd];
  param_1[0xd] = param_2[0xe];
  param_1[0xe] = param_2[0xf];
  return;
}

