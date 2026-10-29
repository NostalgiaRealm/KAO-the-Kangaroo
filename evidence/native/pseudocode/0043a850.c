// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0043a850

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043a850(int param_1,int param_2,int param_3,int param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  byte bVar4;
  int iVar5;
  byte bVar6;
  float *pfVar7;
  float *pfVar8;
  undefined4 uVar9;
  float local_40 [4];
  float local_30;
  float local_2c;
  undefined1 local_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  undefined1 uStack_25;
  float local_20 [4];
  float local_10;
  float local_c;
  
  bVar4 = *(byte *)(param_2 + param_3);
  bVar6 = *(byte *)(param_2 + param_4);
  if ((bVar4 & bVar6) != 0) {
    return;
  }
  pfVar7 = (float *)(param_3 * 0x20 + param_1);
  pfVar8 = local_40;
  for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
    *pfVar8 = *pfVar7;
    pfVar7 = pfVar7 + 1;
    pfVar8 = pfVar8 + 1;
  }
  pfVar7 = (float *)(param_4 * 0x20 + param_1);
  pfVar8 = local_20;
  for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
    *pfVar8 = *pfVar7;
    pfVar7 = pfVar7 + 1;
    pfVar8 = pfVar8 + 1;
  }
LAB_0043a8a1:
  do {
    if ((bVar4 == 0) && (bVar6 == 0)) {
      (*DAT_005ccda4)(local_40,2);
      return;
    }
    if ((bVar4 & bVar6) != 0) {
      return;
    }
    if ((bVar4 & 1) == 0) {
      if ((bVar4 & 2) != 0) {
        fVar2 = (local_40[0] - DAT_00528630) / (local_40[0] - local_20[0]);
        local_40[0] = DAT_00528630;
        fVar3 = local_40[3] * local_30;
        fVar1 = local_2c * local_40[3];
        local_40[1] = (local_20[1] - local_40[1]) * fVar2 + local_40[1];
        local_40[3] = (local_20[3] - local_40[3]) * fVar2 + local_40[3];
        local_40[2] = _DAT_004c707c / local_40[3];
        local_30 = ((local_20[3] * local_10 - fVar3) * fVar2 + fVar3) * local_40[2];
        local_2c = ((local_c * local_20[3] - fVar1) * fVar2 + fVar1) * local_40[2];
        uStack_26 = __ftol();
        uStack_27 = __ftol();
        local_28 = __ftol();
        uStack_25 = __ftol();
        bVar4 = 4;
        if (DAT_00528634 <= local_40[1]) goto LAB_0043ac46;
        goto LAB_0043ac4a;
      }
      if ((bVar4 & 4) == 0) {
        if ((bVar4 & 8) != 0) {
          thunk_FUN_00439e10(local_40,local_40,local_20,
                             (local_40[1] - DAT_005265e8) / (local_40[1] - local_20[1]),8);
          bVar4 = local_40[0] < DAT_00528638;
          if (DAT_00528630 < local_40[0]) goto LAB_0043aea5;
        }
      }
      else {
        fVar2 = (DAT_00528634 - local_40[1]) / (local_20[1] - local_40[1]);
        local_40[1] = DAT_00528634;
        fVar3 = local_40[3] * local_30;
        fVar1 = local_2c * local_40[3];
        local_40[0] = (local_20[0] - local_40[0]) * fVar2 + local_40[0];
        local_40[3] = (local_20[3] - local_40[3]) * fVar2 + local_40[3];
        local_40[2] = _DAT_004c707c / local_40[3];
        local_30 = ((local_20[3] * local_10 - fVar3) * fVar2 + fVar3) * local_40[2];
        local_2c = ((local_c * local_20[3] - fVar1) * fVar2 + fVar1) * local_40[2];
        uStack_26 = __ftol();
        uStack_27 = __ftol();
        local_28 = __ftol();
        uStack_25 = __ftol();
        bVar4 = local_40[0] < DAT_00528638;
        if (DAT_00528630 < local_40[0]) {
LAB_0043aea5:
          bVar4 = bVar4 | 2;
        }
      }
    }
    else {
      fVar2 = (DAT_00528638 - local_40[0]) / (local_20[0] - local_40[0]);
      local_40[0] = DAT_00528638;
      fVar3 = local_40[3] * local_30;
      fVar1 = local_2c * local_40[3];
      local_40[1] = (local_20[1] - local_40[1]) * fVar2 + local_40[1];
      local_40[3] = (local_20[3] - local_40[3]) * fVar2 + local_40[3];
      local_40[2] = _DAT_004c707c / local_40[3];
      local_30 = ((local_20[3] * local_10 - fVar3) * fVar2 + fVar3) * local_40[2];
      local_2c = ((local_c * local_20[3] - fVar1) * fVar2 + fVar1) * local_40[2];
      uStack_26 = __ftol();
      uStack_27 = __ftol();
      local_28 = __ftol();
      uStack_25 = __ftol();
      bVar4 = 4;
      if (DAT_00528634 <= local_40[1]) {
LAB_0043ac46:
        bVar4 = 0;
      }
LAB_0043ac4a:
      if (DAT_005265e8 < local_40[1]) {
        bVar4 = bVar4 | 8;
      }
    }
    if ((bVar4 & bVar6) != 0) {
      return;
    }
    if ((bVar6 & 1) == 0) {
      if ((bVar6 & 2) != 0) {
        fVar1 = local_20[0] - DAT_00528630;
        fVar2 = local_20[0] - local_40[0];
        uVar9 = 2;
        goto LAB_0043aeef;
      }
      if ((bVar6 & 4) == 0) break;
      fVar1 = DAT_00528634 - local_20[1];
      fVar2 = local_40[1] - local_20[1];
      uVar9 = 4;
      goto LAB_0043af5b;
    }
    fVar1 = DAT_00528638 - local_20[0];
    fVar2 = local_40[0] - local_20[0];
    uVar9 = 1;
LAB_0043aeef:
    thunk_FUN_00439e10(local_20,local_20,local_40,fVar1 / fVar2,uVar9);
    if (DAT_00528634 <= local_20[1]) {
      bVar6 = 0;
    }
    else {
      bVar6 = 4;
    }
    if (DAT_005265e8 < local_20[1]) {
      bVar6 = bVar6 | 8;
    }
  } while( true );
  if ((bVar6 & 8) != 0) {
    fVar1 = local_20[1] - DAT_005265e8;
    fVar2 = local_20[1] - local_40[1];
    uVar9 = 8;
LAB_0043af5b:
    thunk_FUN_00439e10(local_20,local_20,local_40,fVar1 / fVar2,uVar9);
    bVar6 = local_20[0] < DAT_00528638;
    if (DAT_00528630 < local_20[0]) {
      bVar6 = bVar6 | 2;
    }
  }
  goto LAB_0043a8a1;
}


