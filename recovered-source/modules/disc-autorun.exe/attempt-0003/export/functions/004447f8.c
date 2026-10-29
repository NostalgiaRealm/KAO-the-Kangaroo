/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004447f8 reviewed_launcher_004447f8
 * Signature and identifiers may be inferred. Body: 004447f8-00444832
 * Decompiler message: 
 */

void reviewed_launcher_004447f8(int *param_1,undefined4 param_2,int *param_3)

{
  FUN_00442bd0(param_1,param_2,param_3);
  if ((HWND)param_1[0x8f] != (HWND)0x0) {
    SetWindowPos((HWND)param_1[0x8f],(HWND)0x1,*param_3,param_3[1],param_3[2] - *param_3,
                 param_3[3] - param_3[1],0x14);
  }
  return;
}

