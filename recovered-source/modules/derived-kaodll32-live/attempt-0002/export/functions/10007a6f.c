/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007a6f FUN_10007a6f
 * Signature and identifiers may be inferred. Body: 10007a6f-10007b17
 * Decompiler message: 
 */

void __cdecl FUN_10007a6f(int param_1)

{
  undefined *puVar1;
  
  puVar1 = FUN_100070bd();
  puVar1[3] = 8;
  *(undefined4 *)(puVar1 + 0xc) = 4000;
  puVar1[0x30] = 0x34;
  puVar1[0x31] = DAT_10017df2 << 5 | 2;
  puVar1[0x32] = (char)((uint)param_1 >> 0x18);
  puVar1[0x33] = (char)((uint)param_1 >> 0x10);
  puVar1[0x34] = (char)((uint)param_1 >> 8);
  puVar1[0x35] = (undefined1)param_1;
  puVar1[0x38] = 0;
  if (param_1 != 0) {
    puVar1[0x38] = 1;
  }
  FUN_100065e5((int)puVar1);
  FUN_10006adc((int)puVar1,5);
  return;
}

