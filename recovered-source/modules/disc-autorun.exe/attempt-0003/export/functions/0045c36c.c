/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c36c FUN_0045c36c
 * Signature and identifiers may be inferred. Body: 0045c36c-0045c3fa
 * Decompiler message: 
 */

undefined4 FUN_0045c36c(int param_1)

{
  int iVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0x48) != 0) || (*(int *)(param_1 + 0x122) != 0)) {
    return 0;
  }
  if ((*(int *)(param_1 + 0x24) == 3) &&
     (((*(int *)(param_1 + 0x20) == 3 && (*(int *)(param_1 + 0x28) == 2)) &&
      (*(int *)(param_1 + 0x74) == 3)))) {
    iVar1 = *(int *)(param_1 + 0xd4);
    if (((((*(int *)(iVar1 + 8) == 2) && (*(int *)(iVar1 + 0x5c) == 1)) &&
         (*(int *)(iVar1 + 0xb0) == 1)) &&
        ((*(int *)(iVar1 + 0xc) < 3 && (*(int *)(iVar1 + 0x60) == 1)))) &&
       (*(int *)(iVar1 + 0xb4) == 1)) {
      iVar1 = *(int *)(param_1 + 0xd4);
      iVar2 = *(int *)(param_1 + 0x12e);
      if (((*(int *)(iVar1 + 0x24) == iVar2) && (iVar2 == *(int *)(iVar1 + 0x78))) &&
         (iVar2 == *(int *)(iVar1 + 0xcc))) {
        return 1;
      }
      return 0;
    }
    return 0;
  }
  return 0;
}

