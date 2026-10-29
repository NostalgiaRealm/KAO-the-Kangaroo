/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401965 thunk_FUN_004aa890
 * Signature and identifiers may be inferred. Body: 00401965-00401969
 * Decompiler message: 
 */

void thunk_FUN_004aa890(int param_1)

{
  short *psVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  
  if (*(int *)(param_1 + 0x19c) != 0) {
    thunk_FUN_0042c610(*(int *)(param_1 + 0x19c));
    return;
  }
  if (*(int *)(param_1 + 0x24) != 0) {
    if ((((*(uint *)(param_1 + 0x34) & 0x100000) != 0) && (((byte)DAT_00557d3c & 3) != 0)) &&
       (*(int *)(param_1 + 0x10c) == 0)) {
      iVar4 = thunk_FUN_00413dd0(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x104));
      uVar3 = *(uint *)(param_1 + 0x100);
      if (*(int *)(param_1 + 0x8c) == 0) {
        if (uVar3 == iVar4 - 1U) {
          uVar5 = ~-(uint)((*(uint *)(param_1 + 0x34) & 0x200000) != 0) & uVar3;
        }
        else {
          uVar5 = uVar3 + 1;
        }
      }
      else if (uVar3 == 0) {
        if ((*(uint *)(param_1 + 0x34) & 0x200000) == 0) {
          uVar5 = 0;
        }
        else {
          uVar5 = iVar4 - 1;
        }
      }
      else {
        uVar5 = uVar3 - 1;
      }
      iVar4 = *(int *)(*(int *)(param_1 + 0x24) + *(int *)(param_1 + 0x104) * 4);
      sVar8 = *(short *)(iVar4 + 4 + uVar3 * 0xc);
      psVar1 = (short *)(iVar4 + uVar3 * 0xc);
      psVar2 = (short *)(iVar4 + uVar5 * 0xc);
      if (psVar2[2] <= sVar8) {
        sVar8 = psVar2[2];
      }
      sVar6 = psVar1[1];
      if (psVar2[1] <= psVar1[1]) {
        sVar6 = psVar2[1];
      }
      sVar7 = *psVar1;
      if (*psVar2 <= *psVar1) {
        sVar7 = *psVar2;
      }
      *(float *)(param_1 + 4) = (float)(int)sVar7;
      *(float *)(param_1 + 8) = (float)(int)sVar6;
      *(float *)(param_1 + 0xc) = (float)(int)sVar8;
      sVar8 = psVar2[5];
      if (psVar2[5] < psVar1[5]) {
        sVar8 = psVar1[5];
      }
      sVar6 = psVar1[4];
      if (psVar1[4] <= psVar2[4]) {
        sVar6 = psVar2[4];
      }
      sVar7 = psVar2[3];
      if (psVar2[3] < psVar1[3]) {
        sVar7 = psVar1[3];
      }
      *(float *)(param_1 + 0x10) = (float)(int)sVar7;
      *(float *)(param_1 + 0x14) = (float)(int)sVar6;
      *(float *)(param_1 + 0x18) = (float)(int)sVar8;
      return;
    }
    iVar4 = *(int *)(*(int *)(param_1 + 0x24) + *(int *)(param_1 + 0x104) * 4);
    sVar8 = *(short *)(iVar4 + 4 + *(int *)(param_1 + 0x100) * 0xc);
    psVar1 = (short *)(iVar4 + *(int *)(param_1 + 0x100) * 0xc);
    sVar6 = psVar1[1];
    *(float *)(param_1 + 4) = (float)(int)*psVar1;
    *(float *)(param_1 + 8) = (float)(int)sVar6;
    *(float *)(param_1 + 0xc) = (float)(int)sVar8;
    sVar8 = psVar1[5];
    sVar6 = psVar1[4];
    *(float *)(param_1 + 0x10) = (float)(int)psVar1[3];
    *(float *)(param_1 + 0x14) = (float)(int)sVar6;
    *(float *)(param_1 + 0x18) = (float)(int)sVar8;
  }
  return;
}

