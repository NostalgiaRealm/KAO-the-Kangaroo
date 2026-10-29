/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00492000 FUN_00492000
 * Signature and identifiers may be inferred. Body: 00492000-00492041
 * Decompiler message: 
 */

int FUN_00492000(char *param_1)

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
        return iVar2;
      }
      iVar2 = iVar2 + 1;
      _Str2 = _Str2 + 0x8c;
    } while (iVar2 < DAT_005a95a8);
  }
  return -1;
}

