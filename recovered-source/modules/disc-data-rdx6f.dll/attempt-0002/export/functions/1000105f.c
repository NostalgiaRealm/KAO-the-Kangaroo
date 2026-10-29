/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000105f thunk_FUN_10002e20
 * Signature and identifiers may be inferred. Body: 1000105f-10001063
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10002e20(int param_1)

{
  int iVar1;
  
  *(undefined4 *)(param_1 + 0x2fa4) = 0;
  iVar1 = (**(code **)(*DAT_100bed38 + 0xc))(DAT_100bed38,thunk_FUN_10002c70,param_1);
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_EnumDevices_failed_1001cdb4);
  }
  return;
}

