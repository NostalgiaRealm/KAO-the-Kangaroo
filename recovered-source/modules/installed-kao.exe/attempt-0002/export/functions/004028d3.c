/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004028d3 thunk_FUN_0043faf0
 * Signature and identifiers may be inferred. Body: 004028d3-004028d7
 * Decompiler message: 
 */

bool thunk_FUN_0043faf0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 * 0x200 + DAT_00635754;
  if (*(int *)(iVar2 + 0xf8) == 0) {
    return false;
  }
  if (param_2 < 0) {
    iVar1 = thunk_FUN_00413dd0(*(undefined4 *)(iVar2 + 0x18c),*(undefined4 *)(iVar2 + 0x104));
    param_2 = param_2 + iVar1;
  }
  return *(int *)(iVar2 + 0x100) == param_2;
}

