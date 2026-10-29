/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040102d thunk_FUN_00492070
 * Signature and identifiers may be inferred. Body: 0040102d-00401031
 * Decompiler message: 
 */

undefined4 thunk_FUN_00492070(char *param_1)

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
        return (&DAT_0057fe78)[iVar2 * 0x23];
      }
      iVar2 = iVar2 + 1;
      _Str2 = _Str2 + 0x8c;
    } while (iVar2 < DAT_005a95a8);
  }
  thunk_FUN_0042ec60(s_emiter__s_not_found___004de258,param_1);
  return 0;
}

