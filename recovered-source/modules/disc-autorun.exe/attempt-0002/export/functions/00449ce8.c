/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00449ce8 FUN_00449ce8
 * Signature and identifiers may be inferred. Body: 00449ce8-00449d03
 * Decompiler message: 
 */

void FUN_00449ce8(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0041da9c(*(int *)(param_1 + 0x88));
  if (iVar1 == 0) {
    LoadIconA((HINSTANCE)0x0,&DAT_00007f00);
  }
  return;
}

