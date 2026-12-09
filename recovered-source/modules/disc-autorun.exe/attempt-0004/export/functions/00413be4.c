/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413be4 FUN_00413be4
 * Signature and identifiers may be inferred. Body: 00413be4-00413c29
 * Decompiler message: 
 */

void FUN_00413be4(int param_1,int *param_2,uint param_3)

{
  uint uVar1;
  UINT local_c;
  
  local_c = 0;
  uVar1 = FUN_00413c2c(param_1,param_2,param_3);
  if ((char)uVar1 != '\x12') {
    FUN_0041201c();
  }
  FUN_00412488(param_1,&local_c,4);
  FUN_004042e8(param_2,local_c);
  FUN_00412488(param_1,(undefined4 *)*param_2,local_c * 2);
  return;
}

