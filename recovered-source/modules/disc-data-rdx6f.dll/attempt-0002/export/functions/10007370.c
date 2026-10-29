/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10007370 FUN_10007370
 * Signature and identifiers may be inferred. Body: 10007370-100073d9;100073e3-10007431;1000743b-10007458
 * Decompiler message: 
 */

void __cdecl FUN_10007370(undefined *param_1)

{
  uint *puVar1;
  int local_2c;
  uint *local_28;
  uint local_24;
  uint *local_20;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019918;
  pcStack_10 = explicit_callback_body_1000a104;
  local_14 = ExceptionList;
  if (param_1 == (undefined *)0x0) {
    return;
  }
  if (DAT_100e06bc == 3) {
    ExceptionList = &local_14;
    FUN_10009f7d(9);
    local_8 = 0;
    local_20 = (uint *)FUN_1000879c((int)param_1);
    if (local_20 != (uint *)0x0) {
      FUN_100087c7(local_20,(int)param_1);
    }
    local_8 = 0xffffffff;
    FUN_100073da();
    puVar1 = local_20;
  }
  else {
    ExceptionList = &local_14;
    if (DAT_100e06bc != 2) goto LAB_1000743c;
    ExceptionList = &local_14;
    FUN_10009f7d(9);
    local_8 = 1;
    local_28 = (uint *)FUN_10009919(param_1,&local_2c,&local_24);
    if (local_28 != (uint *)0x0) {
      FUN_10009970(local_2c,local_24,(byte *)local_28);
    }
    local_8 = 0xffffffff;
    FUN_10007432();
    puVar1 = local_28;
  }
  if (puVar1 != (uint *)0x0) {
    ExceptionList = local_14;
    return;
  }
LAB_1000743c:
  HeapFree(DAT_100e06ac,0,param_1);
  ExceptionList = local_14;
  return;
}

