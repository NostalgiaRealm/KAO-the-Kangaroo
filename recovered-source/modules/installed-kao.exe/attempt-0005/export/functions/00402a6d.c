/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a6d thunk_FUN_004402d0
 * Signature and identifiers may be inferred. Body: 00402a6d-00402a71
 * Decompiler message: 
 */

uint thunk_FUN_004402d0(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_00635738 != 0) {
    iVar2 = 0;
    do {
      iVar1 = __strcmpi(param_1,(char *)(iVar2 + 0x98 + DAT_0063573c));
      if (iVar1 == 0) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x200;
    } while (uVar3 < DAT_00635738);
  }
  thunk_FUN_0043ffd0(s_static_pushable_Object___s__not_f_004d2244,param_1);
  return 0xffffffff;
}

