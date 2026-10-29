/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000e200 __cropzeros
 * Signature and identifiers may be inferred. Body: 1000e200-1000e258
 * Decompiler message: 
 */

/* Library Function - Single Match
    __cropzeros
   
   Library: Visual Studio 1998 Release */

void __cdecl __cropzeros(char *_Buf)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  cVar1 = *_Buf;
  while ((cVar1 != '\0' && (*_Buf != DAT_10016b58))) {
    _Buf = _Buf + 1;
    cVar1 = *_Buf;
  }
  pcVar2 = _Buf + 1;
  if (*_Buf != '\0') {
    cVar1 = *pcVar2;
    while (((cVar1 != '\0' && (*pcVar2 != 'e')) && (*pcVar2 != 'E'))) {
      pcVar2 = pcVar2 + 1;
      cVar1 = *pcVar2;
    }
    pcVar3 = pcVar2 + -1;
    cVar1 = *pcVar3;
    while (cVar1 == '0') {
      pcVar3 = pcVar3 + -1;
      cVar1 = *pcVar3;
    }
    if (*pcVar3 == DAT_10016b58) {
      pcVar3 = pcVar3 + -1;
    }
    do {
      cVar1 = *pcVar2;
      pcVar3 = pcVar3 + 1;
      pcVar2 = pcVar2 + 1;
      *pcVar3 = cVar1;
    } while (cVar1 != '\0');
  }
  return;
}

