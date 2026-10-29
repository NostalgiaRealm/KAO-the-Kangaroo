/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005d93 FUN_10005d93
 * Signature and identifiers may be inferred. Body: 10005d93-10005df4
 * Decompiler message: 
 */

void __cdecl FUN_10005d93(int param_1,int param_2,int param_3,int param_4)

{
  FUN_10005d30();
  DAT_10015938 = CreateWindowExA(0,s_LLLoad_10015fb0,&DAT_10015fac,0x80000000,param_1,param_2,
                                 param_3,param_4,(HWND)0x0,(HMENU)0x0,DAT_100198c8,(LPVOID)0x0);
  ShowWindow(DAT_10015938,8);
  UpdateWindow(DAT_10015938);
  return;
}

