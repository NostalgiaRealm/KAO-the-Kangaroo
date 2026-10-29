/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004431fc FUN_004431fc
 * Signature and identifiers may be inferred. Body: 004431fc-0044326d
 * Decompiler message: 
 */

void FUN_004431fc(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  byte bVar5;
  int local_1c [4];
  
  bVar5 = 0;
  piVar4 = local_1c;
  iVar1 = FUN_0042bd64(param_1);
  iVar2 = FUN_0041eef4(iVar1,*(int *)(param_1[0x7d] + 0x10));
  iVar3 = FUN_0042bd20(param_1);
  iVar1 = param_1[0x7c];
  iVar3 = FUN_0041eef4(*(int *)(iVar1 + 0x10),iVar3);
  FUN_0040ee04(-*(int *)(iVar1 + 0xc),-*(int *)(param_1[0x7d] + 0xc),iVar3,piVar4,iVar2);
  piVar4 = local_1c;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_2 = *piVar4;
    piVar4 = piVar4 + (uint)bVar5 * -2 + 1;
    param_2 = param_2 + (uint)bVar5 * -2 + 1;
  }
  FUN_0042e73c();
  return;
}

