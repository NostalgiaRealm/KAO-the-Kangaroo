/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b8af6 gap_routine_004b8af6
 * Signature and identifiers may be inferred. Body: 004b8af6-004b8b0d
 * Decompiler message: 
 */

/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */

undefined4 gap_routine_004b8af6(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + -0x18);
  *(undefined4 *)(unaff_EBP + -0x2c) = 0;
  *(undefined4 *)(iVar1 + -4) = 0xffffffff;
  *(int *)(iVar1 + -8) = unaff_EBP + -0x10;
  *(undefined4 *)(iVar1 + -0xc) = 0x4b8b08;
  __local_unwind2();
  ExceptionList = *(void **)(unaff_EBP + -0x10);
  return 0;
}

