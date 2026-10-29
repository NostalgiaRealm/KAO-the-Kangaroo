/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007805 FUN_10007805
 * Signature and identifiers may be inferred. Body: 10007805-100078ca
 * Decompiler message: 
 */

void __cdecl FUN_10007805(int param_1)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined1 local_c;
  undefined1 local_8;
  
  iVar1 = FUN_10007722(param_1 + -1);
  iVar2 = FUN_10007722(param_1);
  puVar3 = FUN_100070bd();
  puVar3[3] = 8;
  *(undefined4 *)(puVar3 + 0xc) = 0;
  puVar3[0x30] = 0x47;
  puVar3[0x31] = DAT_10017df2 << 5;
  puVar3[0x32] = 0;
  puVar3[0x33] = (char)((uint)iVar1 >> 0x10);
  puVar3[0x34] = (char)((uint)iVar1 >> 8);
  local_c = (undefined1)iVar1;
  puVar3[0x35] = local_c;
  puVar3[0x36] = (char)((uint)iVar2 >> 0x10);
  puVar3[0x37] = (char)((uint)iVar2 >> 8);
  local_8 = (undefined1)iVar2;
  puVar3[0x38] = local_8;
  puVar3[0x39] = 0;
  FUN_100065e5((int)puVar3);
  FUN_10006adc((int)puVar3,5);
  return;
}

