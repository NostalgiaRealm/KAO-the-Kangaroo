/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020db thunk_FUN_0049ff10
 * Signature and identifiers may be inferred. Body: 004020db-004020df
 * Decompiler message: 
 */

int thunk_FUN_0049ff10(char *param_1)

{
  int iVar1;
  char *_Str1;
  int iVar2;
  
  iVar2 = 0;
  _Str1 = &DAT_005cd424;
  do {
    iVar1 = __strcmpi(_Str1,param_1);
    if (iVar1 == 0) {
      return iVar2;
    }
    _Str1 = _Str1 + 0x58;
    iVar2 = iVar2 + 1;
  } while ((int)_Str1 < 0x5e3424);
  thunk_FUN_0042ec60(s_Sample__s_not_ofund___004df5f8,param_1);
  return 0;
}

