/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000167f FUN_1000167f
 * Signature and identifiers may be inferred. Body: 1000167f-100016db
 * Decompiler message: 
 */

char __cdecl FUN_1000167f(byte *param_1)

{
  char cVar1;
  int iVar2;
  
  if ((param_1[1] == 0x3a) && (param_1[2] == 0x5c)) {
    iVar2 = _toupper((uint)*param_1);
    cVar1 = (char)iVar2 + -0x40;
  }
  else {
    cVar1 = '\0';
  }
  return cVar1;
}

