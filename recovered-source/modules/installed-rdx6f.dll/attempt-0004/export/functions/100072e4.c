/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100072e4 FUN_100072e4
 * Signature and identifiers may be inferred. Body: 100072e4-1000734a;10007354-100073a6;100073b3-100073df
 * Decompiler message: 
 */

void __cdecl FUN_100072e4(uint *param_1)

{
  int *piVar1;
  uint dwBytes;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019900;
  pcStack_10 = explicit_callback_body_1000a174;
  local_14 = ExceptionList;
  if (DAT_100e069c == 3) {
    ExceptionList = &local_14;
    if (param_1 <= DAT_100e0688) {
      ExceptionList = &local_14;
      FUN_10009fed(9);
      local_8 = 0;
      piVar1 = FUN_10008b60(param_1);
      local_8 = 0xffffffff;
      FUN_1000734b();
      if (piVar1 != (int *)0x0) {
        ExceptionList = local_14;
        return;
      }
    }
  }
  else {
    ExceptionList = &local_14;
    if (DAT_100e069c == 2) {
      if (param_1 == (uint *)0x0) {
        dwBytes = 0x10;
      }
      else {
        dwBytes = (int)param_1 + 0xfU & 0xfffffff0;
      }
      ExceptionList = &local_14;
      if (dwBytes <= DAT_10020904) {
        ExceptionList = &local_14;
        FUN_10009fed(9);
        local_8 = 1;
        piVar1 = FUN_10009a25(dwBytes >> 4);
        local_8 = 0xffffffff;
        FUN_100073aa();
        if (piVar1 != (int *)0x0) {
          ExceptionList = local_14;
          return;
        }
      }
      goto LAB_100073c3;
    }
  }
  if (param_1 == (uint *)0x0) {
    param_1 = (uint *)0x1;
  }
  dwBytes = (int)param_1 + 0xfU & 0xfffffff0;
LAB_100073c3:
  HeapAlloc(DAT_100e068c,0,dwBytes);
  ExceptionList = local_14;
  return;
}

