/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466468 FUN_00466468
 * Signature and identifiers may be inferred. Body: 00466468-004664b7
 * Decompiler message: 
 */

void FUN_00466468(int param_1,int *param_2)

{
  int iVar1;
  
  if (*param_2 == 0) {
    iVar1 = FUN_00466224(param_1);
    *param_2 = iVar1;
  }
  FUN_00459304();
  FUN_00459304();
  *(undefined4 *)(*param_2 + 0x111) = 0;
  return;
}

