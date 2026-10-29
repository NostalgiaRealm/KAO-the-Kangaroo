/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100067cc FUN_100067cc
 * Signature and identifiers may be inferred. Body: 100067cc-10006896
 * Decompiler message: 
 */

undefined * FUN_100067cc(void)

{
  ushort *lpText;
  LPCSTR lpCaption;
  UINT uType;
  int local_8;
  
  local_8 = 0;
  while( true ) {
    if (0x31 < local_8) {
      uType = 0;
      lpCaption = (LPCSTR)0x0;
      lpText = FUN_100026ee((ushort *)&DAT_100160b0);
      MessageBoxA((HWND)0x0,(LPCSTR)lpText,lpCaption,uType);
      return &DAT_100198d0;
    }
    if ((&DAT_100198d0)[local_8 * 0x60] == '\0') {
      return &DAT_100198d0 + local_8 * 0x60;
    }
    if ((&DAT_100198d1)[local_8 * 0x60] != '\0') {
      return &DAT_100198d0 + local_8 * 0x60;
    }
    if ((&DAT_10019910)[local_8 * 0x60] != '\0') break;
    local_8 = local_8 + 1;
  }
  return &DAT_100198d0 + local_8 * 0x60;
}

