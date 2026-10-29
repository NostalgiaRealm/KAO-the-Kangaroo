/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b3e8 FUN_0042b3e8
 * Signature and identifiers may be inferred. Body: 0042b3e8-0042b40e
 * Decompiler message: 
 */

undefined4 FUN_0042b3e8(int param_1)

{
  int iVar1;
  char cVar2;
  
  cVar2 = FUN_00414b80();
  if ((cVar2 != '\0') &&
     (iVar1 = *(int *)(*(int *)(param_1 + 0x18) + 0x108),
     iVar1 == *(int *)(*(int *)(param_1 + 0x10) + 0x30))) {
    return CONCAT31((int3)((uint)iVar1 >> 8),1);
  }
  return 0;
}

