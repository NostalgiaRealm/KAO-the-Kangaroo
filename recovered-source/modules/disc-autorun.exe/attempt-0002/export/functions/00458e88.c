/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458e88 FUN_00458e88
 * Signature and identifiers may be inferred. Body: 00458e88-00458eb5
 * Decompiler message: 
 */

uint FUN_00458e88(int param_1,undefined4 param_2,uint param_3)

{
  uint local_8;
  
  local_8 = param_3 & 0xffffff00;
  if (*(short *)(param_1 + 0x252) != 0) {
    param_1 = (**(code **)(param_1 + 0x250))
                        (*(undefined4 *)(param_1 + 0x254),param_1,param_2,&local_8,param_3);
  }
  return CONCAT31((int3)((uint)param_1 >> 8),(undefined1)local_8);
}

