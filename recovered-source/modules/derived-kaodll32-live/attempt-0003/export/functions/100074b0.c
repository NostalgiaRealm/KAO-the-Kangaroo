/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100074b0 FUN_100074b0
 * Signature and identifiers may be inferred. Body: 100074b0-10007590
 * Decompiler message: 
 */

uint __cdecl FUN_100074b0(undefined4 param_1)

{
  uint uVar1;
  undefined *puVar2;
  int local_c;
  
  local_c = 0;
  while ((local_c < 1 && (uVar1 = FUN_100071e4(), (uVar1 & 0xffff) != 0))) {
    FUN_1000728f();
    local_c = local_c + 1;
  }
  puVar2 = FUN_100070bd();
  puVar2[3] = 8;
  *(undefined4 *)(puVar2 + 0xc) = 0x1194;
  puVar2[0x30] = 0x3e;
  puVar2[0x31] = DAT_10017df2 << 5 | 2;
  puVar2[0x32] = (char)((uint)param_1 >> 0x18);
  puVar2[0x33] = (char)((uint)param_1 >> 0x10);
  puVar2[0x34] = (char)((uint)param_1 >> 8);
  puVar2[0x35] = (undefined1)param_1;
  puVar2[0x38] = 1;
  FUN_10003483((uint *)s__ASRdl_10016208);
  FUN_100065e5((int)puVar2);
  uVar1 = FUN_10006adc((int)puVar2,5);
  return uVar1;
}

