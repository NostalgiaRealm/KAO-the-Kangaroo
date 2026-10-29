/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00436500 FUN_00436500
 * Signature and identifiers may be inferred. Body: 00436500-00436518
 * Decompiler message: 
 */

void FUN_00436500(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)PTR_DAT_0047cb48)();
  *(bool *)(param_1 + 0xc) = iVar1 != 0;
  return;
}

