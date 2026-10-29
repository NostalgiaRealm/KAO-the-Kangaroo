/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b13 thunk_FUN_0040eb60
 * Signature and identifiers may be inferred. Body: 00401b13-00401b17
 * Decompiler message: 
 */

int thunk_FUN_0040eb60(char *param_1)

{
  int iVar1;
  int iVar2;
  char *_Str2;
  
  iVar2 = 0;
  if (0 < DAT_00513c30) {
    _Str2 = &DAT_00513d70;
    do {
      iVar1 = __strcmpi(param_1,_Str2);
      if (iVar1 == 0) {
        return iVar2 + 1;
      }
      iVar2 = iVar2 + 1;
      _Str2 = _Str2 + 0x2e0;
    } while (iVar2 < DAT_00513c30);
  }
  return 0;
}

