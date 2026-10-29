/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468b98 FUN_00468b98
 * Signature and identifiers may be inferred. Body: 00468b98-00468be0
 * Decompiler message: 
 */

void FUN_00468b98(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x14d);
  if (*(int *)(param_1 + 0xe9) < 2) {
    if (*(uint *)(iVar1 + 8) < *(int *)(param_1 + 0xe5) - 1U) {
      *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0xed) + 0xc);
    }
    else {
      *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0xed) + 0x48);
    }
  }
  else {
    *(undefined4 *)(iVar1 + 0x14) = 1;
  }
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return;
}

