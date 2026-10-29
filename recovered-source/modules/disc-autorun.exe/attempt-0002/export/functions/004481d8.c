/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004481d8 FUN_004481d8
 * Signature and identifiers may be inferred. Body: 004481d8-004481f0
 * Decompiler message: 
 */

int FUN_004481d8(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x4c) + 8);
  if (iVar1 == 0) {
    iVar1 = (**(code **)PTR_DAT_0047cb48)();
    return iVar1;
  }
  return iVar1;
}

