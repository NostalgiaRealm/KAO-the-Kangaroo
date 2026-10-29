/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013d4 thunk_FUN_004794d0
 * Signature and identifiers may be inferred. Body: 004013d4-004013d8
 * Decompiler message: 
 */

void thunk_FUN_004794d0(int *param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int in_stack_0000001c;
  int in_stack_00000020;
  int in_stack_00000024;
  int in_stack_00000028;
  int in_stack_0000002c;
  int in_stack_00000030;
  int in_stack_00000078;
  int in_stack_0000007c;
  undefined4 in_stack_00000080;
  undefined4 in_stack_00000084;
  undefined4 in_stack_00000088;
  undefined4 in_stack_0000008c;
  
  param_1[2] = param_3;
  piVar4 = (int *)&stack0x00000010;
  piVar5 = param_1 + 7;
  for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar5 = *piVar4;
    piVar4 = piVar4 + 1;
    piVar5 = piVar5 + 1;
  }
  param_1[1] = param_2;
  iVar3 = 0;
  param_1[0x22] = 0;
  param_1[0x21] = 0;
  *param_1 = 0;
  param_1[0x1a] = -1;
  param_1[5] = 0;
  iVar2 = thunk_FUN_004969b0(in_stack_00000080,in_stack_00000084,in_stack_00000088,in_stack_0000008c
                            );
  param_1[0x1a] = iVar2;
  iVar2 = thunk_FUN_0049a380(param_1[1] * 0x60,0x3e0,s_C__Tate_Tatuator_denis_jsrc_part_004ddfc4);
  param_1[5] = iVar2;
  param_1[3] = in_stack_0000007c;
  param_1[4] = in_stack_00000078;
  param_1[0x1b] = in_stack_0000001c;
  param_1[0x25] = 0;
  param_1[0x1c] = in_stack_00000020;
  param_1[0x28] = -1;
  param_1[0x26] = -1;
  param_1[0x1d] = in_stack_00000024;
  param_1[0x1e] = in_stack_00000028;
  param_1[0x27] = -1;
  param_1[0x1f] = in_stack_0000002c;
  param_1[0x31] = 0;
  param_1[0x32] = 0;
  param_1[0x20] = in_stack_00000030;
  param_1[0x34] = 0;
  param_1[0x35] = 0;
  param_1[0x36] = 0;
  param_1[0x37] = 0;
  param_1[0x33] = 0;
  piVar4 = param_1 + 0x29;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = -1;
    piVar4 = piVar4 + 1;
  }
  uVar1 = 0;
  if (param_1[1] != 0) {
    iVar2 = 0;
    do {
      uVar1 = uVar1 + 1;
      *(undefined4 *)(iVar2 + 0x54 + param_1[5]) = 0xffffffff;
      iVar2 = iVar2 + 0x60;
    } while (uVar1 < (uint)param_1[1]);
  }
  uVar1 = 0;
  if (param_1[2] != 0) {
    do {
      (*(code *)param_1[3])(iVar3 + param_1[5],param_1 + 7);
      uVar1 = uVar1 + 1;
      iVar3 = iVar3 + 0x60;
      *param_1 = *param_1 + 1;
    } while (uVar1 < (uint)param_1[2]);
  }
  return;
}

