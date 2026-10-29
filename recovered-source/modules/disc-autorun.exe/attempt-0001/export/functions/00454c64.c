/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454c64 FUN_00454c64
 * Signature and identifiers may be inferred. Body: 00454c64-00454c9c
 * Decompiler message: 
 */

void FUN_00454c64(int param_1,undefined4 param_2,RECT *param_3,undefined1 param_4)

{
  if (*(short *)(param_1 + 0x232) == 0) {
    FUN_00417a1c(*(int **)(param_1 + 0x1f0),param_3);
  }
  else {
    (**(code **)(param_1 + 0x230))(*(undefined4 *)(param_1 + 0x234),param_1,param_2,param_4,param_3)
    ;
  }
  return;
}

