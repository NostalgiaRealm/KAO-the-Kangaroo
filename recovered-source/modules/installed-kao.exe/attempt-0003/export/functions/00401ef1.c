/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ef1 thunk_FUN_00491f80
 * Signature and identifiers may be inferred. Body: 00401ef1-00401ef5
 * Decompiler message: 
 */

undefined4 thunk_FUN_00491f80(char *param_1)

{
  int iVar1;
  int iVar2;
  char *_Str2;
  
  iVar2 = 0;
  if (0 < DAT_005a95a8) {
    _Str2 = (char *)&DAT_0057fe00;
    do {
      iVar1 = __strcmpi(param_1,_Str2);
      if (iVar1 == 0) {
        if ((&DAT_0057fe78)[iVar2 * 0x23] == 0) {
          return 0xffffffff;
        }
        return (&DAT_0057fe7c)[iVar2 * 0x23];
      }
      iVar2 = iVar2 + 1;
      _Str2 = _Str2 + 0x8c;
    } while (iVar2 < DAT_005a95a8);
  }
  return 0xffffffff;
}

