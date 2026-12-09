/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c9d4 reviewed_launcher_0042c9d4
 * Signature and identifiers may be inferred. Body: 0042c9d4-0042ca0d
 * Decompiler message: 
 */

void reviewed_launcher_0042c9d4
               (int param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4,
               undefined1 param_5,undefined4 param_6)

{
  *param_4 = 0;
  if (*(short *)(param_1 + 0xda) != 0) {
    *param_4 = 1;
    (**(code **)(param_1 + 0xd8))
              (*(undefined4 *)(param_1 + 0xdc),param_1,param_2,param_4,param_5,param_6,param_3);
  }
  return;
}

