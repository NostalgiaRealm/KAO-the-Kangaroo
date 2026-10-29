// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0043c8a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043c8a0(undefined4 param_1,int param_2,undefined4 param_3,int param_4,float param_5,
                 undefined4 param_6)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  float *pfVar5;
  float local_48 [9];
  float local_24 [9];
  
  uVar1 = param_4;
  uVar2 = __ftol();
  param_5 = param_5 - (float)uVar2;
  if (param_5 == _DAT_004c7084) {
    thunk_FUN_00416440(param_1,param_2,param_3,3,param_4,uVar2,param_6);
    return;
  }
  iVar3 = thunk_FUN_00413dd0(param_1,param_4);
  if (uVar2 == iVar3 - 1U) {
    param_4 = 0;
  }
  else {
    param_4 = uVar2 + 1;
  }
  thunk_FUN_00416440(param_1,local_48,param_3,3,uVar1,uVar2,param_6);
  thunk_FUN_00416440(param_1,local_24,param_3,3,uVar1,param_4,param_6);
  iVar3 = 0;
  pfVar5 = (float *)(param_2 + 8);
  do {
    iVar4 = iVar3 + 0xc;
    *(float *)(iVar3 + param_2) =
         (*(float *)((int)local_24 + iVar3) - *(float *)((int)local_48 + iVar3)) * param_5 +
         *(float *)((int)local_48 + iVar3);
    pfVar5[-1] = (*(float *)((int)local_24 + iVar3 + 4) - *(float *)((int)local_48 + iVar3 + 4)) *
                 param_5 + *(float *)((int)local_48 + iVar3 + 4);
    *pfVar5 = (*(float *)((int)local_24 + iVar3 + 8) - *(float *)((int)local_48 + iVar3 + 8)) *
              param_5 + *(float *)((int)local_48 + iVar3 + 8);
    iVar3 = iVar4;
    pfVar5 = pfVar5 + 3;
  } while (iVar4 < 0x24);
  return;
}


