/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b712a FUN_004b712a
 * Signature and identifiers may be inferred. Body: 004b712a-004b7166;004b716e-004b717f
 * Decompiler message: 
 */

void FUN_004b712a(void)

{
  void *pvStack_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_004c98b8;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  pvStack_14 = ExceptionList;
  ExceptionList = &pvStack_14;
  if (PTR_FUN_004e0b14 != (undefined *)0x0) {
    local_8 = 1;
    ExceptionList = &pvStack_14;
    (*(code *)PTR_FUN_004e0b14)();
  }
  local_8 = 0xffffffff;
  FUN_004b70c4();
  return;
}

