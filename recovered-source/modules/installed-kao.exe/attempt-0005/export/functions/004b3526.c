/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b3526 FUN_004b3526
 * Signature and identifiers may be inferred. Body: 004b3526-004b358d
 * Decompiler message: 
 */

void FUN_004b3526(undefined4 param_1,undefined4 param_2,int param_3,code *param_4)

{
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_004c9798;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  local_14 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_14;
  while( true ) {
    param_3 = param_3 + -1;
    if (param_3 < 0) break;
    (*param_4)();
  }
  local_8 = 0xffffffff;
  FUN_004b358e();
  ExceptionList = local_14;
  return;
}

