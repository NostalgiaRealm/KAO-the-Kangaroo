/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00450288 FUN_00450288
 * Signature and identifiers may be inferred. Body: 00450288-004502ad
 * Decompiler message: 
 */

void FUN_00450288(int param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = FUN_0040fdb4(*(int *)(param_1 + 0x78),param_2);
  if ((char)uVar1 != '\0') {
    *(int *)(param_1 + 0x7c) = *(int *)(param_1 + 0x7c) + -1;
    FUN_0040fd88(*(int *)(param_1 + 0x78),param_2,'\0');
  }
  return;
}

