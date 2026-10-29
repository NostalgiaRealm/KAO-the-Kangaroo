/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b3604 direct_filter_callee_004b3604
 * Signature and identifiers may be inferred. Body: 004b3604-004b3619
 * Decompiler message: 
 */

undefined4 direct_filter_callee_004b3604(undefined4 *param_1)

{
  undefined4 uVar1;
  void *pvStack_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 uStack_8;
  
  if (*(int *)*param_1 != -0x1f928c9d) {
    return 0;
  }
  puStack_c = &DAT_004c98a0;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  pvStack_14 = ExceptionList;
  ExceptionList = &pvStack_14;
  if (DAT_00647c60 != (code *)0x0) {
    uStack_8 = 1;
    ExceptionList = &pvStack_14;
    (*DAT_00647c60)();
  }
  uStack_8 = 0xffffffff;
  uVar1 = FUN_004bde5a();
  return uVar1;
}

