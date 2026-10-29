/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419c60 FUN_00419c60
 * Signature and identifiers may be inferred. Body: 00419c60-00419cdc
 * Decompiler message: 
 */

int * FUN_00419c60(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',param_3);
  param_1[1] = iVar1;
  iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX_00);
  param_1[2] = iVar1;
  FUN_00419d0c((int)param_1,CONCAT22(extraout_var,3),(int)&PTR_FUN_00415efc);
  FUN_00419d0c((int)param_1,CONCAT22(extraout_var_00,0xe),(int)&PTR_FUN_00415efc);
  FUN_00419d0c((int)param_1,CONCAT22(extraout_var_01,2),(int)&PTR_FUN_00416038);
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

