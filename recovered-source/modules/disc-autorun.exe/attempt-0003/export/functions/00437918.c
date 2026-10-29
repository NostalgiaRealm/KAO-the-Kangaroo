/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437918 reviewed_launcher_00437918
 * Signature and identifiers may be inferred. Body: 00437918-00437934
 * Decompiler message: 
 */

uint reviewed_launcher_00437918(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uStack_8;
  
  uStack_8 = CONCAT31((int3)((uint)param_3 >> 8),1);
  if (*(short *)(param_1 + 0x72) != 0) {
    (**(code **)(param_1 + 0x70))(*(undefined4 *)(param_1 + 0x74),param_2,&uStack_8);
  }
  return uStack_8 & 0xff;
}

