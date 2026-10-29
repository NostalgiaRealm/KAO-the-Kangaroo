/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043c8ec FUN_0043c8ec
 * Signature and identifiers may be inferred. Body: 0043c8ec-0043c92c
 * Decompiler message: 
 */

void FUN_0043c8ec(int param_1,byte param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_2 != *(byte *)(param_1 + 0x33)) {
    iVar1 = *(int *)(param_1 + 0x58);
    if (iVar1 != 0) {
      iVar2 = FUN_0043cc64(iVar1,param_1);
      FUN_0043af98(iVar1,iVar2,param_2);
    }
    *(byte *)(param_1 + 0x33) = param_2;
    if ((*(char *)(param_1 + 0x2c) != '\0') && (*(char *)(param_1 + 0x31) != '\0')) {
      FUN_0043c7d8(param_1);
    }
  }
  return;
}

