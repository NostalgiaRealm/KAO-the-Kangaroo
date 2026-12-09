/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024af thunk_FUN_00440610
 * Signature and identifiers may be inferred. Body: 004024af-004024b3
 * Decompiler message: 
 */

uint thunk_FUN_00440610(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_00635784 != 0) {
    iVar2 = 0;
    do {
      iVar1 = __strcmpi(param_1,(char *)(iVar2 + 0x58 + DAT_00635788));
      if (iVar1 == 0) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x8c;
    } while (uVar3 < DAT_00635784);
  }
  thunk_FUN_0043ffd0(s_moving_billboard___s__not_found__004d2364,param_1);
  return 0xffffffff;
}

