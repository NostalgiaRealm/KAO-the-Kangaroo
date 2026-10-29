/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004373ec reviewed_launcher_004373ec
 * Signature and identifiers may be inferred. Body: 004373ec-00437408
 * Decompiler message: 
 */

uint reviewed_launcher_004373ec(int param_1,undefined4 param_2,uint param_3)

{
  uint uStack_8;
  
  uStack_8 = param_3 & 0xffffff00;
  if (*(short *)(param_1 + 0x3a) != 0) {
    (**(code **)(param_1 + 0x38))(*(undefined4 *)(param_1 + 0x3c),param_2,&uStack_8);
  }
  return uStack_8 & 0xff;
}

