/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e41 thunk_FUN_004aba30
 * Signature and identifiers may be inferred. Body: 00402e41-00402e45
 * Decompiler message: 
 */

void thunk_FUN_004aba30(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x38) < 0) {
    thunk_FUN_0042ec60(s_ez_PlaySound______s___no_sound__004dfd10,param_1);
  }
  if (*(int *)(param_1 + 0x44) == 0) {
    uVar1 = thunk_FUN_0049e790(*(undefined4 *)(*(int *)(param_1 + 0x38) * 0x10 + 0xc + DAT_006357a4)
                               ,param_1 + 0x20,param_1 + 0x2c,param_1 + 0x44,0);
    *(undefined4 *)(param_1 + 0x3c) = uVar1;
  }
  return;
}

