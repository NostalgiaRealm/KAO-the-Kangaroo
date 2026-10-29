/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100043c0 FUN_100043c0
 * Signature and identifiers may be inferred. Body: 100043c0-1000440f
 * Decompiler message: 
 */

void __cdecl FUN_100043c0(int param_1,undefined4 param_2)

{
  int iVar1;
  
  DAT_10025d18 = param_2;
  iVar1 = thunk_FUN_100016d0(param_1);
  if (iVar1 == 0) {
    DAT_10025d18 = 1;
    while ((-1 < param_1 && (iVar1 = thunk_FUN_100016d0(param_1), iVar1 == 0))) {
      if (param_1 == 0) {
        (**(code **)(DAT_100de130 + 0xc))(s_Cant_initialize_selected_video_m_1001e3a4);
      }
      param_1 = param_1 + -1;
    }
  }
  return;
}

