/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007591 FUN_10007591
 * Signature and identifiers may be inferred. Body: 10007591-1000764b
 * Decompiler message: 
 */

void __cdecl FUN_10007591(undefined4 param_1)

{
  undefined *puVar1;
  
  puVar1 = FUN_10007052();
  puVar1[3] = 8;
  *(undefined4 *)(puVar1 + 0xc) = 0xc;
  puVar1[0x30] = 0x15;
  puVar1[0x31] = DAT_10017df2 << 5;
  puVar1[0x34] = 0xc;
  DAT_100183f0 = 0;
  DAT_100183f1 = 0;
  DAT_100183f2 = 0;
  DAT_100183f3 = 8;
  DAT_100183f4 = 0;
  DAT_100183f5 = 0;
  DAT_100183f6 = 0;
  DAT_100183f7 = 0;
  DAT_100183f8 = 0;
  DAT_100183f9 = 0;
  DAT_100183fa = (undefined1)((uint)param_1 >> 8);
  DAT_100183fb = (undefined1)param_1;
  FUN_100065e5((int)puVar1);
  FUN_10006993((int)puVar1,5);
  return;
}

