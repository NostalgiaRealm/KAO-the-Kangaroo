/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043740c reviewed_launcher_0043740c
 * Signature and identifiers may be inferred. Body: 0043740c-00437428
 * Decompiler message: 
 */

uint reviewed_launcher_0043740c(int param_1,undefined4 param_2,uint param_3)

{
  uint uStack_8;
  
  uStack_8 = param_3 & 0xffffff00;
  if (*(short *)(param_1 + 0x42) != 0) {
    (**(code **)(param_1 + 0x40))(*(undefined4 *)(param_1 + 0x44),param_2,&uStack_8);
  }
  return uStack_8 & 0xff;
}

