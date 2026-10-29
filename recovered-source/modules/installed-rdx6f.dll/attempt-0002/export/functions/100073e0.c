/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100073e0 FUN_100073e0
 * Signature and identifiers may be inferred. Body: 100073e0-10007449;10007453-100074a1;100074ab-100074c8
 * Decompiler message: 
 */

void __cdecl FUN_100073e0(undefined *param_1)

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
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  if (param_1 == (undefined *)0x0) {
    return;
  }
  if (DAT_100e069c == 3) {
    ExceptionList = &local_14;
    FUN_10009fed(9);
    local_8 = 0;
    local_20 = (uint *)FUN_1000880c((int)param_1);
    if (local_20 != (uint *)0x0) {
      FUN_10008837(local_20,(int)param_1);
    }
    local_8 = 0xffffffff;
    FUN_1000744a();
    puVar1 = local_20;
  }
  else {
    ExceptionList = &local_14;
    if (DAT_100e069c != 2) goto LAB_100074ac;
    ExceptionList = &local_14;
    FUN_10009fed(9);
    local_8 = 1;
    local_28 = (uint *)FUN_10009989(param_1,&local_2c,&local_24);
    if (local_28 != (uint *)0x0) {
      FUN_100099e0(local_2c,local_24,(byte *)local_28);
    }
    local_8 = 0xffffffff;
    FUN_100074a2();
    puVar1 = local_28;
  }
  if (puVar1 != (uint *)0x0) {
    ExceptionList = local_14;
    return;
  }
LAB_100074ac:
  HeapFree(DAT_100e068c,0,param_1);
  ExceptionList = local_14;
  return;
}

