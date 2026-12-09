/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044de68 FUN_0044de68
 * Signature and identifiers may be inferred. Body: 0044de68-0044dedd
 * Decompiler message: 
 */

int * FUN_0044de68(int *param_1,char param_2,int *param_3)

{
  BOOL BVar1;
  HFONT pHVar2;
  int *extraout_ECX;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_fffffe90;
  undefined4 in_stack_fffffe94;
  undefined4 local_158 [70];
  LOGFONTA local_40;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_fffffe90,in_stack_fffffe94);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_004435bc(param_1,'\0',param_3);
  local_158[0] = 0x154;
  BVar1 = SystemParametersInfoA(0x29,0,local_158,0);
  if (BVar1 != 0) {
    pHVar2 = CreateFontIndirectA(&local_40);
    FUN_00417064((int *)param_1[0x16],pHVar2);
  }
  if (cVar3 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_fffffe90;
  }
  return param_1;
}

