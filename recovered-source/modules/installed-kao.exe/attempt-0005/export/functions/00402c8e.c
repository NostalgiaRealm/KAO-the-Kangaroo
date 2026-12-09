/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c8e thunk_FUN_0049a740
 * Signature and identifiers may be inferred. Body: 00402c8e-00402c92
 * Decompiler message: 
 */

void thunk_FUN_0049a740(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  
  if (param_1 == 0) {
    thunk_FUN_0042ec60(s__s__i___cannot_free_null_pointer_004dec08,param_3,param_2);
  }
  if (DAT_005cce40 != 0) {
    uVar3 = 0;
    if (DAT_005ccf38 != 0) {
      piVar2 = &DAT_005ccf20;
      do {
        if (*piVar2 == param_1) break;
        uVar3 = uVar3 + 1;
        piVar2 = piVar2 + 4;
      } while (uVar3 < DAT_005ccf38);
    }
    uVar1 = DAT_005ccf38;
    if (uVar3 == DAT_005ccf38) {
      thunk_FUN_0042ec60(s__s__i___cannot_free_memory__not_i_004debc8,param_3,param_2);
      uVar1 = DAT_005ccf38;
    }
    DAT_005cce44 = DAT_005cce44 - (&DAT_005ccf24)[uVar3 * 4];
    DAT_005ccf38 = uVar1 - 1;
    (&DAT_005ccf20)[uVar3 * 4] = *(undefined4 *)(&DAT_005ccf10 + uVar1 * 0x10);
    (&DAT_005ccf24)[uVar3 * 4] = *(undefined4 *)(&DAT_005ccf14 + uVar1 * 0x10);
    (&DAT_005ccf28)[uVar3 * 4] = (&DAT_005ccf18)[uVar1 * 4];
    (&DAT_005ccf2c)[uVar3 * 4] = (&DAT_005ccf1c)[uVar1 * 4];
  }
  FUN_004b5353(param_1);
  return;
}

