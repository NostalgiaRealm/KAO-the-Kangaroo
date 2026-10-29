/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005971 FUN_10005971
 * Signature and identifiers may be inferred. Body: 10005971-100059be
 * Decompiler message: 
 */

void __cdecl FUN_10005971(int *param_1,int *param_2)

{
  HDC hdc;
  int iVar1;
  
  hdc = CreateDCA(s_DISPLAY_10015f9c,(LPCSTR)0x0,(LPCSTR)0x0,(DEVMODEA *)0x0);
  iVar1 = GetDeviceCaps(hdc,8);
  *param_1 = iVar1;
  iVar1 = GetDeviceCaps(hdc,10);
  *param_2 = iVar1;
  DeleteDC(hdc);
  return;
}

