/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004503b0 FUN_004503b0
 * Signature and identifiers may be inferred. Body: 004503b0-00450440
 * Decompiler message: 
 */

int * FUN_004503b0(int *param_1,char param_2,undefined4 param_3)

{
  byte bVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_00402e14(param_1,'\0',param_3);
  piVar2 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_00);
  param_1[1] = (int)piVar2;
  piVar2[3] = (int)param_1;
  piVar2[2] = (int)FUN_004504e8;
  param_1[7] = 0x8080;
  *(undefined1 *)(param_1 + 8) = 1;
  bVar1 = 0;
  do {
    param_1[bVar1 + 3] = -1;
    bVar1 = bVar1 + 1;
  } while (bVar1 != 4);
  if (DAT_0047bb9c == (int *)0x0) {
    DAT_0047bb9c = FUN_004502b0((int *)&DAT_00450134,'\x01',extraout_ECX_01);
  }
  if (cVar3 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

