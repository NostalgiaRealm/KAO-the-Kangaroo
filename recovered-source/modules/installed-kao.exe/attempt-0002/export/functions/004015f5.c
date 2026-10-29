/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004015f5 thunk_FUN_0049aa80
 * Signature and identifiers may be inferred. Body: 004015f5-004015f9
 * Decompiler message: 
 */

void thunk_FUN_0049aa80(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  
  if (DAT_005cce4c == 0) {
    iVar2 = FUN_004b40cc(param_1);
  }
  else {
    uVar1 = 0;
    if (DAT_005ccf30 != 0) {
      piVar3 = (int *)(DAT_005cce50 + 0x54);
      do {
        if (*piVar3 == param_1) {
          *(undefined4 *)(DAT_005cce50 + 0x54 + uVar1 * 100) = 0;
          break;
        }
        uVar1 = uVar1 + 1;
        piVar3 = piVar3 + 0x19;
      } while (uVar1 < DAT_005ccf30);
    }
    iVar2 = FUN_004b40cc(param_1);
  }
  if (iVar2 != 0) {
    thunk_FUN_0042ec60(s__s__i___File_close_error__004ded40,param_3,param_2);
  }
  return;
}

