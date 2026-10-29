/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10002562 reviewed_captured_CallDLL_trampoline
 * Signature and identifiers may be inferred. Body: 10002562-100025c0
 * Decompiler message: 
 */

/* WARNING: Unable to track spacebase fully for stack */

undefined8 reviewed_captured_CallDLL_trampoline(void)

{
  int iVar1;
  int unaff_retaddr;
  
  FUN_10001dad(unaff_retaddr);
  iVar1 = CONCAT22((short)((uint)&stack0xffffffe0 >> 0x10),(short)&stack0xffffffe0 + 4);
  if (DAT_10017a18 != '\x01') {
    return CONCAT44(*(undefined4 *)(iVar1 + 8),*(undefined4 *)(iVar1 + 0x14));
  }
  return CONCAT44(*(undefined4 *)(iVar1 + 8),*(undefined4 *)(iVar1 + 0x14));
}

