// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004ad250

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004ad250(int param_1)

{
  undefined2 uVar1;
  undefined4 uVar2;
  uint uVar3;
  float *pfVar4;
  float *pfVar5;
  int iVar6;
  uint local_20;
  uint local_1c;
  int local_18;
  int local_10;
  int iStack_c;
  
  if (*(int *)(param_1 + 0xf8) == 0) {
    *(undefined4 *)(param_1 + 0x104) = 0;
    *(undefined4 *)(param_1 + 0x100) = 0;
    (**(code **)(param_1 + 0x20))(param_1,1);
    thunk_FUN_004a7cf0();
    local_10 = 3;
    pfVar4 = (float *)(param_1 + 0x10);
    do {
      if ((pfVar4[-3] < _DAT_004c7f24) || (_DAT_004c7f20 < *pfVar4)) {
        thunk_FUN_0042ec60(s__s__bndbox_out_of_range____2f____004dfda8,param_1 + 0x98,
                           (double)*(float *)(param_1 + 4),(double)*(float *)(param_1 + 8),
                           (double)*(float *)(param_1 + 0xc),(double)*(float *)(param_1 + 0x10),
                           (double)*(float *)(param_1 + 0x14),(double)*(float *)(param_1 + 0x18));
      }
      pfVar4 = pfVar4 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
    *(undefined4 *)(param_1 + 0x24) = 0;
    return;
  }
  uVar2 = thunk_FUN_0049a540();
  *(undefined4 *)(param_1 + 0x24) = uVar2;
  local_20 = 0;
  if (*(int *)(param_1 + 0xf8) != 0) {
    local_10 = 0;
    do {
      if (*(int *)(param_1 + 0x1c) == 3) {
        uVar3 = thunk_FUN_00413dd0(*(undefined4 *)(param_1 + 0x18c),local_20);
      }
      else {
        uVar3 = *(uint *)(*(int *)(param_1 + 0xfc) + 0x38 + local_10);
      }
      uVar2 = thunk_FUN_0049a540();
      *(undefined4 *)(*(int *)(param_1 + 0x24) + local_20 * 4) = uVar2;
      local_1c = 0;
      if (uVar3 != 0) {
        local_18 = 6;
        do {
          *(uint *)(param_1 + 0x104) = local_20;
          *(uint *)(param_1 + 0x100) = local_1c;
          (**(code **)(param_1 + 0x20))(param_1,0);
          thunk_FUN_004a7cf0();
          pfVar4 = (float *)(param_1 + 0x10);
          iStack_c = 3;
          pfVar5 = pfVar4;
          do {
            if ((pfVar5[-3] < _DAT_004c7f24) || (_DAT_004c7f20 < *pfVar5)) {
              thunk_FUN_0042ec60(s__s__bndbox_out_of_range____2f____004dfda8,param_1 + 0x98,
                                 (double)*(float *)(param_1 + 4),(double)*(float *)(param_1 + 8),
                                 (double)*(float *)(param_1 + 0xc),(double)*pfVar4,
                                 (double)*(float *)(param_1 + 0x14),
                                 (double)*(float *)(param_1 + 0x18));
            }
            pfVar5 = pfVar5 + 1;
            iStack_c = iStack_c + -1;
          } while (iStack_c != 0);
          iStack_c = 3;
          iVar6 = local_18;
          do {
            FUN_004b49eb((double)pfVar4[-3]);
            uVar1 = __ftol();
            *(undefined2 *)(*(int *)(*(int *)(param_1 + 0x24) + local_20 * 4) + -6 + iVar6) = uVar1;
            FUN_004b54a4();
            uVar1 = __ftol();
            pfVar4 = pfVar4 + 1;
            iVar6 = iVar6 + 2;
            *(undefined2 *)(*(int *)(*(int *)(param_1 + 0x24) + local_20 * 4) + -2 + iVar6) = uVar1;
            iStack_c = iStack_c + -1;
          } while (iStack_c != 0);
          local_1c = local_1c + 1;
          local_18 = local_18 + 0xc;
        } while (local_1c < uVar3);
      }
      local_20 = local_20 + 1;
      local_10 = local_10 + 0x7c;
    } while (local_20 < *(uint *)(param_1 + 0xf8));
  }
  return;
}


