/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403201 thunk_FUN_0049b0f0
 * Signature and identifiers may be inferred. Body: 00403201-00403205
 * Decompiler message: 
 */

int thunk_FUN_0049b0f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  if (DAT_005cce4c == 0) {
    iVar2 = FUN_004b44c6(param_1);
    if (iVar2 != -1) {
      iVar3 = FUN_004b443a(param_1,0,2);
      if (iVar3 == 0) {
        iVar3 = FUN_004b44c6(param_1);
        if (iVar3 != -1) {
          iVar2 = FUN_004b443a(param_1,iVar2,0);
          if (iVar2 == 0) {
            return iVar3;
          }
        }
      }
    }
  }
  else {
    uVar1 = 0;
    if (DAT_005ccf30 != 0) {
      piVar4 = (int *)(DAT_005cce50 + 0x54);
      do {
        if (*piVar4 == param_1) {
          return *(int *)(DAT_005cce50 + 0x5c + uVar1 * 100);
        }
        uVar1 = uVar1 + 1;
        piVar4 = piVar4 + 0x19;
      } while (uVar1 < DAT_005ccf30);
    }
  }
  thunk_FUN_0042ec60(s__s__i___File_get_size_error__004deec4,param_3,param_2);
  return 0;
}

