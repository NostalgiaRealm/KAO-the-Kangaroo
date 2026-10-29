// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d84

/* WARNING: Removing unreachable block (ram,0x0049457b) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00494500(int param_1)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  float *pfVar6;
  float10 fVar7;
  int iStack_4;
  
  iStack_4 = 0;
  if (0 < *(int *)(param_1 + 4)) {
    pfVar6 = (float *)(param_1 + 0x3154);
    do {
      iVar1 = *(int *)(param_1 + 0x18);
      if (iVar1 == 0) {
        iVar5 = 0;
      }
      else {
        iVar5 = FUN_004b5335();
        iVar5 = iVar5 % iVar1;
      }
      iVar5 = *(int *)(param_1 + 0x14) + iVar5;
      fVar7 = (float10)FUN_004b314a();
      *pfVar6 = (float)fVar7;
      fVar7 = (float10)FUN_004b314a();
      pfVar6[1] = (float)fVar7;
      if (0xff < iVar5) {
        iVar5 = 0xff;
      }
      uVar2 = *(short *)((int)pfVar6 + 0x12) + 1;
      *(ushort *)((int)pfVar6 + 0x12) = uVar2 & 0x3ff;
      if (*(int *)(param_1 + 0x38) == 0) {
        if (*(int *)(param_1 + 0x20) != 0) {
          FUN_004b5335();
        }
        uVar3 = __ftol();
        if (*(int *)(param_1 + 0x24) != 0) {
          FUN_004b5335();
        }
        uVar4 = __ftol();
      }
      else {
        fcos((float10)(uVar2 & 0x3ff) * (float10)_DAT_004c79d8);
        uVar3 = __ftol();
        uVar4 = __ftol();
      }
      pfVar6 = pfVar6 + 5;
      *(char *)((*(int *)(param_1 + 0x2040) - 1U & uVar4) * *(int *)(param_1 + 0x203c) +
                (*(int *)(param_1 + 0x203c) - 1U & uVar3) + *(int *)(param_1 + 0x2048)) =
           (char)iVar5;
      iStack_4 = iStack_4 + 1;
    } while (iStack_4 < *(int *)(param_1 + 4));
  }
  return;
}


