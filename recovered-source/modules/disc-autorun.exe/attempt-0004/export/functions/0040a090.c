/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a090 FUN_0040a090
 * Signature and identifiers may be inferred. Body: 0040a090-0040a0c6
 * Decompiler message: 
 */

undefined4 FUN_0040a090(int param_1,int *param_2,char param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  FUN_00409f4c(param_1,param_2);
  iVar1 = FUN_00403d68(param_1);
  if ((*param_2 <= iVar1) && (*(char *)(param_1 + -1 + *param_2) == param_3)) {
    *param_2 = *param_2 + 1;
    uVar2 = 1;
  }
  return uVar2;
}

