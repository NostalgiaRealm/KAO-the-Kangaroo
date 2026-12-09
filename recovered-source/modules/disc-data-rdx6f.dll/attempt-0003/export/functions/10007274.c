/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10007274 FUN_10007274
 * Signature and identifiers may be inferred. Body: 10007274-100072da;100072e4-10007336;10007343-1000736f
 * Decompiler message: 
 */

void __cdecl FUN_10007274(uint *param_1)

{
  int *piVar1;
  uint dwBytes;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019900;
  pcStack_10 = explicit_callback_body_1000a104;
  local_14 = ExceptionList;
  if (DAT_100e06bc == 3) {
    ExceptionList = &local_14;
    if (param_1 <= DAT_100e06a8) {
      ExceptionList = &local_14;
      FUN_10009f7d(9);
      local_8 = 0;
      piVar1 = FUN_10008af0(param_1);
      local_8 = 0xffffffff;
      FUN_100072db();
      if (piVar1 != (int *)0x0) {
        ExceptionList = local_14;
        return;
      }
    }
  }
  else {
    ExceptionList = &local_14;
    if (DAT_100e06bc == 2) {
      if (param_1 == (uint *)0x0) {
        dwBytes = 0x10;
      }
      else {
        dwBytes = (int)param_1 + 0xfU & 0xfffffff0;
      }
      ExceptionList = &local_14;
      if (dwBytes <= DAT_10020904) {
        ExceptionList = &local_14;
        FUN_10009f7d(9);
        local_8 = 1;
        piVar1 = FUN_100099b5(dwBytes >> 4);
        local_8 = 0xffffffff;
        FUN_1000733a();
        if (piVar1 != (int *)0x0) {
          ExceptionList = local_14;
          return;
        }
      }
      goto LAB_10007353;
    }
  }
  if (param_1 == (uint *)0x0) {
    param_1 = (uint *)0x1;
  }
  dwBytes = (int)param_1 + 0xfU & 0xfffffff0;
LAB_10007353:
  HeapAlloc(DAT_100e06ac,0,dwBytes);
  ExceptionList = local_14;
  return;
}

