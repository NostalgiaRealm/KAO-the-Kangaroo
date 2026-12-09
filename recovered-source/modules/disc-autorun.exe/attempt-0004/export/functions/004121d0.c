/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004121d0 reviewed_launcher_004121d0
 * Signature and identifiers may be inferred. Body: 004121d0-004121ef
 * Decompiler message: 
 */

uint reviewed_launcher_004121d0(int param_1,undefined4 param_2,uint param_3)

{
  uint uStack_8;
  
  uStack_8 = param_3 & 0xffffff00;
  if (*(short *)(param_1 + 0x5a) != 0) {
    (**(code **)(param_1 + 0x58))(*(undefined4 *)(param_1 + 0x5c),param_1,param_2,&uStack_8);
  }
  return uStack_8 & 0xff;
}

