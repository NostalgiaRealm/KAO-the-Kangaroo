/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412eb8 FUN_00412eb8
 * Signature and identifiers may be inferred. Body: 00412eb8-00412ef9
 * Decompiler message: 
 */

int FUN_00412eb8(int param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  int local_c [2];
  
  cVar1 = FUN_0041246c(param_1,param_2,param_3);
  if (cVar1 == '\x13') {
    FUN_00413c2c(param_1,extraout_EDX,extraout_ECX);
    FUN_00412488(param_1,local_c,8);
  }
  else {
    local_c[0] = FUN_00412e4c(param_1,extraout_EDX,extraout_ECX);
  }
  return local_c[0];
}

