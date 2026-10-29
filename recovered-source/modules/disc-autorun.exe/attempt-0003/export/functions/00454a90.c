/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454a90 reviewed_launcher_00454a90
 * Signature and identifiers may be inferred. Body: 00454a90-00454ab7
 * Decompiler message: 
 */

uint reviewed_launcher_00454a90(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uStack_8;
  
  uStack_8 = CONCAT31((int3)((uint)param_3 >> 8),1);
  if (*(short *)(param_1 + 0x22a) != 0) {
    (**(code **)(param_1 + 0x228))(*(undefined4 *)(param_1 + 0x22c),param_1,&uStack_8);
  }
  return uStack_8 & 0xff;
}

