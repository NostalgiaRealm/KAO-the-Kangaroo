/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004093d4 FUN_004093d4
 * Signature and identifiers may be inferred. Body: 004093d4-0040941c
 * Decompiler message: 
 */

void FUN_004093d4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  byte local_14 [16];
  
  local_20 = 0;
  local_18 = 0;
  local_24 = param_2;
  local_1c = param_1;
  uVar1 = FUN_004089e0(local_14,(byte *)0x10,&DAT_0047b168,1,&local_24,4);
  FUN_00409370((undefined4 *)local_14,uVar1,extraout_ECX,param_4);
  return;
}

