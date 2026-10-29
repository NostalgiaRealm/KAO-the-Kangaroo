/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bd0db FUN_004bd0db
 * Signature and identifiers may be inferred. Body: 004bd0db-004bd20c
 * Decompiler message: 
 */

LPSTR FUN_004bd0db(void)

{
  char cVar1;
  WCHAR WVar2;
  WCHAR *pWVar3;
  WCHAR *pWVar4;
  int iVar5;
  size_t _Size;
  LPSTR pCVar6;
  char *pcVar7;
  LPWCH lpWideCharStr;
  char *pcVar9;
  LPSTR local_8;
  char *pcVar8;
  
  lpWideCharStr = (LPWCH)0x0;
  pcVar9 = (char *)0x0;
  if (DAT_00647dc8 == 0) {
    lpWideCharStr = GetEnvironmentStringsW();
    if (lpWideCharStr != (LPWCH)0x0) {
      DAT_00647dc8 = 1;
LAB_004bd132:
      if ((lpWideCharStr == (LPWCH)0x0) &&
         (lpWideCharStr = GetEnvironmentStringsW(), lpWideCharStr == (LPWCH)0x0)) {
        return (LPSTR)0x0;
      }
      WVar2 = *lpWideCharStr;
      pWVar4 = lpWideCharStr;
      while (WVar2 != L'\0') {
        do {
          pWVar3 = pWVar4;
          pWVar4 = pWVar3 + 1;
        } while (*pWVar4 != L'\0');
        pWVar4 = pWVar3 + 2;
        WVar2 = *pWVar4;
      }
      iVar5 = ((int)pWVar4 - (int)lpWideCharStr >> 1) + 1;
      _Size = WideCharToMultiByte(0,0,lpWideCharStr,iVar5,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
      local_8 = (LPSTR)0x0;
      if (((_Size != 0) && (pCVar6 = _malloc(_Size), pCVar6 != (LPSTR)0x0)) &&
         (iVar5 = WideCharToMultiByte(0,0,lpWideCharStr,iVar5,pCVar6,_Size,(LPCSTR)0x0,(LPBOOL)0x0),
         local_8 = pCVar6, iVar5 == 0)) {
        FUN_004b5353(pCVar6);
        local_8 = (LPSTR)0x0;
      }
      CallDLL(lpWideCharStr);
      return local_8;
    }
    pcVar9 = (char *)CallDLL();
    if (pcVar9 == (char *)0x0) {
      return (LPSTR)0x0;
    }
    DAT_00647dc8 = 2;
  }
  else {
    if (DAT_00647dc8 == 1) goto LAB_004bd132;
    if (DAT_00647dc8 != 2) {
      return (LPSTR)0x0;
    }
  }
  if ((pcVar9 == (char *)0x0) && (pcVar9 = (char *)CallDLL(), pcVar9 == (char *)0x0)) {
    return (LPSTR)0x0;
  }
  cVar1 = *pcVar9;
  pcVar7 = pcVar9;
  while (cVar1 != '\0') {
    do {
      pcVar8 = pcVar7;
      pcVar7 = pcVar8 + 1;
    } while (*pcVar7 != '\0');
    pcVar7 = pcVar8 + 2;
    cVar1 = *pcVar7;
  }
  pCVar6 = _malloc((size_t)(pcVar7 + (1 - (int)pcVar9)));
  if (pCVar6 == (LPSTR)0x0) {
    pCVar6 = (LPSTR)0x0;
  }
  else {
    FUN_004b90f0(pCVar6,pcVar9,pcVar7 + (1 - (int)pcVar9));
  }
  CallDLL(pcVar9);
  return pCVar6;
}

