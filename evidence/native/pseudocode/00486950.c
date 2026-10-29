// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00486950

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00486950(float param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  float10 fVar4;
  float10 fVar5;
  
  iVar2 = (int)param_1;
  iVar1 = (int)param_1 + 0x1c;
  fVar4 = (float10)(int)*(uint *)((int)param_1 + 0x88);
  fVar5 = (float10)*(uint *)((int)param_1 + 0x5c);
  if (*(int *)((int)param_1 + 100) == 2) {
    fVar4 = (float10)fsin(fVar4 * ((float10)_DAT_004c7bb0 / fVar5));
    fVar4 = (fVar4 + (float10)_DAT_004c7070) * (float10)_DAT_004c7108;
  }
  else {
    if (*(uint *)((int)param_1 + 0x5c) < *(uint *)((int)param_1 + 0x88)) {
      return;
    }
    fVar4 = ((((float10)*(uint *)((int)param_1 + 0x58) - (float10)*(uint *)((int)param_1 + 0x54)) /
             fVar5) * fVar4 + (float10)*(uint *)((int)param_1 + 0x54)) * (float10)_DAT_004c7180;
  }
  param_1 = (float)fVar4;
  thunk_FUN_00499f90(*(undefined4 *)(iVar2 + 0x98),iVar1);
  thunk_FUN_00499f60(*(undefined4 *)(iVar2 + 0x98),(float)*(uint *)(iVar2 + 0x50));
  uVar3 = *(uint *)(iVar2 + 0x60);
  thunk_FUN_00499f20(*(undefined4 *)(iVar2 + 0x98),(float)(uVar3 >> 0x10 & 0xff) * param_1,
                     (float)(uVar3 >> 8 & 0xff) * param_1,(float)(uVar3 & 0xff) * param_1);
  uVar3 = *(int *)(iVar2 + 0x88) + 1;
  *(uint *)(iVar2 + 0x88) = uVar3;
  if ((*(uint *)(iVar2 + 0x5c) <= uVar3) && (*(int *)(iVar2 + 100) == 0)) {
    thunk_FUN_004790a0(iVar2,1);
    return;
  }
  return;
}


