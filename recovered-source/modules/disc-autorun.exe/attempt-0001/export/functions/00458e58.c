/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458e58 FUN_00458e58
 * Signature and identifiers may be inferred. Body: 00458e58-00458e85
 * Decompiler message: 
 */

uint FUN_00458e58(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)param_3 >> 8),1);
  if (*(short *)(param_1 + 0x25a) != 0) {
    param_1 = (**(code **)(param_1 + 600))
                        (*(undefined4 *)(param_1 + 0x25c),param_1,param_2,&local_8,param_3);
  }
  return CONCAT31((int3)((uint)param_1 >> 8),local_8);
}

