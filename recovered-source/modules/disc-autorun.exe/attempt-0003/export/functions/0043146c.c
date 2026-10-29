/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043146c reviewed_launcher_0043146c
 * Signature and identifiers may be inferred. Body: 0043146c-004314b4
 * Decompiler message: 
 */

undefined1 reviewed_launcher_0043146c(int param_1,undefined1 param_2,undefined4 *param_3)

{
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined1 auStack_10 [4];
  
  uStack_18 = *param_3;
  uStack_14 = param_3[1];
  auStack_10[0] = 0;
  if (*(short *)(param_1 + 0x1da) != 0) {
    (**(code **)(param_1 + 0x1d8))
              (*(undefined4 *)(param_1 + 0x1dc),param_1,param_2,auStack_10,&uStack_18);
  }
  return auStack_10[0];
}

