/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a8e0 FUN_0040a8e0
 * Signature and identifiers may be inferred. Body: 0040a8e0-0040a929
 * Decompiler message: 
 */

void FUN_0040a8e0(LCID param_1,LCTYPE param_2,undefined4 *param_3,int *param_4)

{
  int iVar1;
  CHAR local_104 [256];
  
  iVar1 = GetLocaleInfoA(param_1,param_2,local_104,0x100);
  if (iVar1 < 1) {
    FUN_00403b3c(param_4,param_3);
  }
  else {
    FUN_00403bd0(param_4,(undefined4 *)local_104,iVar1 - 1);
  }
  return;
}

