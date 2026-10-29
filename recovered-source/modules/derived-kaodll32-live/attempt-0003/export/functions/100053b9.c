/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100053b9 FUN_100053b9
 * Signature and identifiers may be inferred. Body: 100053b9-100053ed;100053f3-10005407
 * Decompiler message: 
 */

int __cdecl FUN_100053b9(int *param_1)

{
  ushort uVar1;
  int iVar2;
  undefined4 local_8;
  
  uVar1 = FUN_10004eeb(param_1);
  local_8 = (uint)uVar1;
  if (*param_1 == 0xc) {
    iVar2 = local_8 * 3;
  }
  else {
    iVar2 = local_8 << 2;
  }
  return iVar2;
}

