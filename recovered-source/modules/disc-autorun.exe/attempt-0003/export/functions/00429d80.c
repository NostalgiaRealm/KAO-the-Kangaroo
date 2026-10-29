/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00429d80 FUN_00429d80
 * Signature and identifiers may be inferred. Body: 00429d80-00429dfc
 * Decompiler message: 
 */

void FUN_00429d80(int param_1,undefined4 *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int local_1c [4];
  
  piVar4 = local_1c;
  for (iVar3 = 4; iVar3 != 0; iVar3 = iVar3 + -1) {
    *piVar4 = *param_2;
    param_2 = param_2 + 1;
    piVar4 = piVar4 + 1;
  }
  iVar3 = *(int *)(param_1 + 0xc);
  if ((iVar3 < local_1c[0]) || (local_1c[2] < iVar3)) {
    uVar1 = FUN_00429d5c(local_1c[0] - iVar3,local_1c[2] - iVar3);
  }
  else {
    uVar1 = 0;
  }
  iVar3 = *(int *)(param_1 + 0x10);
  if ((iVar3 < local_1c[1]) || (local_1c[3] < iVar3)) {
    uVar2 = FUN_00429d5c(local_1c[1] - iVar3,local_1c[3] - iVar3);
  }
  else {
    uVar2 = 0;
  }
  if ((uVar1 != 0) || (uVar2 != 0)) {
    OffsetRect((LPRECT)(param_1 + 0x44),-uVar1,-uVar2);
  }
  return;
}

