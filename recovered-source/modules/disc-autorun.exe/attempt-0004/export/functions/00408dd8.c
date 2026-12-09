/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00408dd8 FUN_00408dd8
 * Signature and identifiers may be inferred. Body: 00408dd8-00408e0b
 * Decompiler message: 
 */

byte * FUN_00408dd8(byte *param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = FUN_004086c4((char *)param_2);
  iVar1 = FUN_004089e0(param_1,(byte *)0x7fffffff,param_2,param_4,param_3,iVar1);
  param_1[iVar1] = 0;
  return param_1;
}

