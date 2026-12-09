/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000ca80 _strncnt
 * Signature and identifiers may be inferred. Body: 1000ca80-1000caab
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strncnt
   
   Library: Visual Studio 1998 Release */

size_t __cdecl _strncnt(char *_String,size_t _Cnt)

{
  size_t sVar1;
  char *pcVar2;
  
  pcVar2 = _String;
  sVar1 = _Cnt;
  while (sVar1 != 0) {
    sVar1 = sVar1 - 1;
    if (*pcVar2 == '\0') goto LAB_1000caa5;
    pcVar2 = pcVar2 + 1;
  }
  if (*pcVar2 == '\0') {
LAB_1000caa5:
    _Cnt = (int)pcVar2 - (int)_String;
  }
  return _Cnt;
}

