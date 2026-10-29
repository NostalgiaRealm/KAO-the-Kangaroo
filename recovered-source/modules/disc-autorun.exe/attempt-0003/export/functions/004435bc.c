/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004435bc FUN_004435bc
 * Signature and identifiers may be inferred. Body: 004435bc-00443713
 * Decompiler message: 
 */

int * FUN_004435bc(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  char extraout_DL;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar4 = extraout_DL;
  }
  FUN_00442af0(param_1,'\0',param_3);
  param_1[0x10] = 0xab;
  FUN_0042badc(param_1,0);
  FUN_0042bafc(param_1,0);
  FUN_0042bb20(param_1,0x140);
  FUN_0042bb40(param_1,0xf0);
  FUN_004441c0(param_1,0,extraout_ECX_00);
  FUN_0042c46c((int)param_1,'\0');
  FUN_0042c3e0((int)param_1,'\0');
  FUN_004324d4((int)param_1,'\x01');
  *(undefined1 *)(param_1 + 0x84) = 7;
  *(undefined1 *)((int)param_1 + 0x211) = 2;
  *(undefined1 *)((int)param_1 + 0x213) = 0;
  *(undefined1 *)((int)param_1 + 0x219) = 3;
  piVar1 = FUN_0041d960((int *)&PTR_FUN_00416178,'\x01',extraout_ECX_01);
  param_1[0x8a] = (int)piVar1;
  uVar5 = 0x31;
  uVar2 = (**(code **)PTR_DAT_0047cb48)();
  (**(code **)(*piVar1 + 0x40))(piVar1,uVar2,*piVar1,uVar5);
  uVar2 = (**(code **)PTR_DAT_0047cb48)();
  (**(code **)(*(int *)param_1[0x8a] + 0x34))((int *)param_1[0x8a],uVar2);
  iVar3 = param_1[0x8a];
  *(int **)(iVar3 + 0xc) = param_1;
  *(code **)(iVar3 + 8) = FUN_00443e5c;
  *(undefined1 *)(param_1 + 0x8b) = 0;
  piVar1 = FUN_004177c8((int *)&PTR_FUN_0042789c,'\x01',extraout_ECX_02);
  param_1[0x88] = (int)piVar1;
  FUN_0042b050(piVar1,(int)param_1);
  param_1[0x91] = *(int *)(DAT_0047d7d4 + 0x34);
  *(undefined1 *)((int)param_1 + 0x21d) = 1;
  iVar3 = FUN_00402d8c(param_1);
  param_1[0x29] = iVar3;
  FUN_00448278(DAT_0047d7d4,param_1);
  if (cVar4 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = 0x32;
  }
  return param_1;
}

