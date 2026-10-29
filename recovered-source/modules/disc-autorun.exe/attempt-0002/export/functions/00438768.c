/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438768 FUN_00438768
 * Signature and identifiers may be inferred. Body: 00438768-004387b3
 * Decompiler message: 
 */

void FUN_00438768(int *param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  bool bVar1;
  
  bVar1 = FUN_00437d5c((int)param_1);
  if (bVar1) {
    (**(code **)(*param_1 + 0x30))
              (param_1,param_5,param_2,
               CONCAT31((int3)((*(uint *)(&DAT_0047b818 + (uint)*(byte *)(param_1 + 0xd) * 4) |
                               *(uint *)(&DAT_0047b828 + (uint)*(byte *)((int)param_1 + 0x37) * 4))
                              >> 8),param_4),
               *(uint *)(&DAT_0047b818 + (uint)*(byte *)(param_1 + 0xd) * 4) |
               *(uint *)(&DAT_0047b828 + (uint)*(byte *)((int)param_1 + 0x37) * 4),param_6,param_3);
  }
  return;
}

