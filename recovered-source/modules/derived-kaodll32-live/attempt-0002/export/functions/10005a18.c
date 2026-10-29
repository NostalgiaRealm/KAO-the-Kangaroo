/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005a18 FUN_10005a18
 * Signature and identifiers may be inferred. Body: 10005a18-10005a8e
 * Decompiler message: 
 */

void __cdecl
FUN_10005a18(LPCSTR param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  HPALETTE pHVar1;
  HBITMAP pHVar2;
  int iVar3;
  ushort uVar4;
  undefined1 local_20 [4];
  undefined4 local_1c;
  undefined4 local_18;
  HGLOBAL local_8;
  
  local_8 = (HGLOBAL)0x0;
  local_8 = FUN_100059bf(param_1);
  uVar4 = 0;
  pHVar1 = FUN_1000569d(local_8);
  pHVar2 = FUN_100056e4(local_8,pHVar1,uVar4);
  *param_2 = pHVar2;
  iVar3 = GetObjectA((HANDLE)*param_2,0x18,local_20);
  if (iVar3 == 0) {
    *param_2 = 0;
  }
  *param_3 = local_1c;
  *param_4 = local_18;
  return;
}

