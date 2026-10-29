/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100078cb FUN_100078cb
 * Signature and identifiers may be inferred. Body: 100078cb-1000794f
 * Decompiler message: 
 */

void FUN_100078cb(void)

{
  undefined *puVar1;
  
  puVar1 = FUN_100070bd();
  puVar1[3] = 8;
  *(undefined4 *)(puVar1 + 0xc) = 0x32;
  puVar1[0x30] = 0x42;
  puVar1[0x31] = DAT_10017df2 << 5 | 2;
  puVar1[0x32] = 0x40;
  puVar1[0x33] = 1;
  puVar1[0x36] = 0;
  puVar1[0x38] = 0x32;
  FUN_10003483((uint *)s__ASRSQ_10016210);
  FUN_100065e5((int)puVar1);
  FUN_10006adc((int)puVar1,5);
  return;
}

