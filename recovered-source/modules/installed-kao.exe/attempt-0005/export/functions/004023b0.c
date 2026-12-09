/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004023b0 thunk_FUN_0043d5a0
 * Signature and identifiers may be inferred. Body: 004023b0-004023b4
 * Decompiler message: 
 */

bool thunk_FUN_0043d5a0(char *param_1)

{
  char *_Str1;
  int iVar1;
  char *_Str2;
  
  _Str1 = _strchr(param_1,0x24);
  if (_Str1 == (char *)0x0) {
    return true;
  }
  _Str2 = &DAT_004d1be8;
  if (DAT_00559c9c == 0) {
    _Str2 = &DAT_004d1be0;
  }
  iVar1 = __strcmpi(_Str1,_Str2);
  return iVar1 == 0;
}

