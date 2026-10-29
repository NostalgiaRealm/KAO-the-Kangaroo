/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006701 FUN_10006701
 * Signature and identifiers may be inferred. Body: 10006701-100067cb
 * Decompiler message: 
 */

undefined * FUN_10006701(void)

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
      lpText = FUN_100026ee((ushort *)&DAT_10016090);
      MessageBoxA((HWND)0x0,(LPCSTR)lpText,lpCaption,uType);
      return &DAT_1001abf0;
    }
    if ((&DAT_1001abf0)[local_8 * 0x60] == '\0') {
      return &DAT_1001abf0 + local_8 * 0x60;
    }
    if ((&DAT_1001abf1)[local_8 * 0x60] != '\0') {
      return &DAT_1001abf0 + local_8 * 0x60;
    }
    if ((&DAT_1001ac30)[local_8 * 0x60] != '\0') break;
    local_8 = local_8 + 1;
  }
  return &DAT_1001abf0 + local_8 * 0x60;
}

