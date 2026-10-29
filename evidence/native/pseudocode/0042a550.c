// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0042a550

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0042a550(int *param_1)

{
  float fVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  float *pfVar6;
  int iVar7;
  float *pfVar8;
  float afStack_128 [19];
  undefined4 uStack_dc;
  int iStack_d8;
  float *pfStack_d4;
  undefined2 *puStack_d0;
  int iStack_cc;
  float *pfStack_c8;
  int iStack_c4;
  int iStack_c0;
  uint local_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  float local_8c;
  float local_88;
  int local_84;
  undefined2 local_80;
  undefined2 local_7e;
  undefined2 local_7c;
  int local_78;
  float local_74;
  float local_70;
  float local_68 [4];
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  
  iVar4 = *param_1;
  local_ac = *(uint *)(param_1[0xba] + 0xc);
  if (8 < local_ac) {
    local_ac = 8;
  }
  local_84 = 0;
  if (0 < (int)local_ac) {
    piVar5 = param_1 + 0x127;
    local_78 = iVar4;
    do {
      iVar7 = local_84;
      if (((param_1[0x12f] == 0) || (-1 < *(int *)(iVar4 + 0x6c))) || (*(int *)(iVar4 + 0x60) == 0))
      {
        pfStack_c8 = (float *)*piVar5;
        if (pfStack_c8 != (float *)0xffffffff) {
          iStack_c0 = 1;
          iStack_c4 = 1;
          iStack_cc = 0x42a849;
          thunk_FUN_00479300();
          *piVar5 = -1;
        }
      }
      else {
        iStack_d8 = param_1[0xba];
        puVar2 = (undefined2 *)
                 ((*(int *)(iStack_d8 + 8) + local_84) * 0x10 + *(int *)(iStack_d8 + 0x1c));
        local_80 = *puVar2;
        local_7e = puVar2[2];
        local_7c = puVar2[4];
        iStack_c4 = param_1[0xbc];
        iStack_c0 = iVar4 + 0x144;
        pfStack_c8 = (float *)param_1[(param_1[0xbb] + 1) * 6];
        puStack_d0 = &local_80;
        iStack_cc = 3;
        pfStack_d4 = &local_a8;
        uStack_dc = 0x42a618;
        thunk_FUN_00416440();
        local_74 = local_90 - local_a8;
        local_70 = local_8c - local_a4;
        local_44 = local_70 * (local_94 - local_a0) - (local_88 - local_a0) * (local_98 - local_a4);
        local_40 = (local_88 - local_a0) * (local_9c - local_a8) - (local_94 - local_a0) * local_74;
        local_3c = (local_98 - local_a4) * local_74 - local_70 * (local_9c - local_a8);
        fVar1 = SQRT(local_44 * local_44 + local_40 * local_40 + local_3c * local_3c);
        if (_DAT_004c7084 < fVar1) {
          fVar1 = _DAT_004c707c / fVar1;
          local_44 = local_44 * fVar1;
          local_40 = local_40 * fVar1;
          local_3c = local_3c * fVar1;
        }
        local_2c = param_1[0x11e];
        iVar3 = *piVar5;
        local_34 = param_1[0x11c];
        local_30 = param_1[0x11d];
        local_28 = param_1[0x11f];
        local_24 = param_1[0x120];
        local_a8 = local_90 + local_9c + local_a8;
        iStack_c0 = 1;
        local_a4 = local_8c + local_98 + local_a4;
        local_a0 = local_88 + local_94 + local_a0;
        local_68[0] = local_a8 * _DAT_004c7138;
        local_68[1] = local_a4 * _DAT_004c7138;
        local_68[2] = local_a0 * _DAT_004c7138;
        local_68[3] = local_68[0] + (float)param_1[0x121];
        local_58 = local_68[1] + (float)param_1[0x122];
        local_54 = local_68[2] + (float)param_1[0x123];
        local_50 = local_68[0] + (float)param_1[0x124];
        local_4c = local_68[1] + (float)param_1[0x125];
        local_48 = local_68[2] + (float)param_1[0x126];
        if (iVar3 == -1) {
          iStack_cc = param_1[0x11b];
          pfStack_c8 = local_68;
          iStack_c4 = 0;
          puStack_d0 = (undefined2 *)0x42a803;
          iVar3 = thunk_FUN_004764e0();
          *piVar5 = iVar3;
        }
        else {
          pfVar6 = local_68;
          pfVar8 = afStack_128;
          for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
            *pfVar8 = *pfVar6;
            pfVar6 = pfVar6 + 1;
            pfVar8 = pfVar8 + 1;
          }
          thunk_FUN_00477190(iVar3);
          iVar7 = local_84;
          iVar4 = local_78;
        }
      }
      local_84 = iVar7 + 1;
      piVar5 = piVar5 + 1;
    } while (local_84 < (int)local_ac);
  }
  return;
}


