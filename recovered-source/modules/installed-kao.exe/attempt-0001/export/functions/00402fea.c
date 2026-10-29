/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402fea thunk_FUN_00477190
 * Signature and identifiers may be inferred. Body: 00402fea-00402fee
 * Decompiler message: 
 */

void thunk_FUN_00477190(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int in_stack_00000070;
  
  if (in_stack_00000070 != 0) {
    thunk_FUN_004382c0(param_1,&stack0x00000008);
  }
  if ((&DAT_0058d5c0)[param_1 * 0x38] == 0) {
    thunk_FUN_0042ebd0(s_chuj____i_004ddfb4,param_1);
  }
  uVar1 = (&DAT_0058d610)[param_1 * 0x38];
  puVar3 = (undefined4 *)&stack0x00000008;
  puVar4 = (undefined4 *)(&DAT_0058d5c4 + param_1 * 0xe0);
  for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  (&DAT_0058d610)[param_1 * 0x38] = uVar1;
  return;
}

