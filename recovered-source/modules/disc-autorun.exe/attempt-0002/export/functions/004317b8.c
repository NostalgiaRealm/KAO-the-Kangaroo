/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004317b8 FUN_004317b8
 * Signature and identifiers may be inferred. Body: 004317b8-004317ec
 * Decompiler message: 
 */

void FUN_004317b8(int *param_1,int param_2)

{
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar1;
  
  FUN_0042db88(param_1,param_2);
  uVar1 = extraout_var;
  if ((PTR_DAT_0047cde8[9] != '\0') && (*(int *)(param_2 + 4) == 0)) {
    FUN_0042f944((int)param_1);
    uVar1 = extraout_var_00;
  }
  FUN_0042f35c((int)param_1,CONCAT22(uVar1,0xb03d));
  return;
}

