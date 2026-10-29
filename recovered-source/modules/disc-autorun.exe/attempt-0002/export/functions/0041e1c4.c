/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041e1c4 FUN_0041e1c4
 * Signature and identifiers may be inferred. Body: 0041e1c4-0041e1f9
 * Decompiler message: 
 */

undefined4 FUN_0041e1c4(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  
  if (DAT_0047d6a8 != 0) {
    uVar1 = FUN_004169e8(param_2);
    iVar2 = FUN_004169e8(param_1);
    iVar2 = FUN_0041df98(DAT_0047d6a8,iVar2,uVar1);
    return *(undefined4 *)(iVar2 + 4);
  }
  return 0;
}

