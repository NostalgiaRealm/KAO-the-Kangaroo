/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b70c4 FUN_004b70c4
 * Signature and identifiers may be inferred. Body: 004b70c4-004b7100;004b7108-004b7119
 * Decompiler message: 
 */

void FUN_004b70c4(void)

{
  void *pvStack_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_004c98a0;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  pvStack_14 = ExceptionList;
  ExceptionList = &pvStack_14;
  if (DAT_00647c60 != (code *)0x0) {
    local_8 = 1;
    ExceptionList = &pvStack_14;
    (*DAT_00647c60)();
  }
  local_8 = 0xffffffff;
  FUN_004bde5a();
  return;
}

