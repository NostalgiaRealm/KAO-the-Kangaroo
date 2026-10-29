/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017bc thunk_FUN_0045abb0
 * Signature and identifiers may be inferred. Body: 004017bc-004017c0
 * Decompiler message: 
 */

void thunk_FUN_0045abb0(int *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = param_1;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar3 = 0;
    piVar3 = piVar3 + 1;
  }
  *param_1 = param_2;
  param_1[3] = 0x41200000;
  param_1[4] = 0x42c80000;
  param_1[1] = -1;
  param_1[2] = -1;
  param_1[6] = 0;
  param_1[5] = -1;
  param_1[8] = 0;
  if (param_1[7] != 0) {
    thunk_FUN_0049a740(param_1[7],0xb6,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  }
  iVar2 = thunk_FUN_0049a380(*(int *)(*param_1 + 8) << 2,0xb7,
                             s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  param_1[7] = iVar2;
  uVar1 = 0;
  if (*(int *)(*param_1 + 8) != 0) {
    do {
      uVar1 = uVar1 + 1;
      *(undefined4 *)(param_1[7] + -4 + uVar1 * 4) = 0xffffffff;
    } while (uVar1 < *(uint *)(*param_1 + 8));
  }
  return;
}

