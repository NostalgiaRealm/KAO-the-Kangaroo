/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b8a50 FUN_004b8a50
 * Signature and identifiers may be inferred. Body: 004b8a50-004b8aeb
 * Decompiler message: 
 */

undefined4
FUN_004b8a50(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_004c9958;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  local_14 = ExceptionList;
  DAT_00647c64 = param_1;
  DAT_00647c68 = param_3;
  local_8 = 1;
  ExceptionList = &local_14;
  uVar1 = FUN_004b3788(param_2,param_4,param_5,param_6,param_7);
  local_8 = 0xffffffff;
  FUN_004b8b16();
  ExceptionList = local_14;
  return uVar1;
}

