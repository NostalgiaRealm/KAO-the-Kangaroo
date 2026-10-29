/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043daac FUN_0043daac
 * Signature and identifiers may be inferred. Body: 0043daac-0043dad7
 * Decompiler message: 
 */

undefined1 FUN_0043daac(int param_1)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = (uint)*(byte *)(param_1 + 0x30);
  if ((*(byte *)(param_1 + 0x30) == 2) && (*(int *)(param_1 + 0x58) != 0)) {
    bVar1 = FUN_0043daac(*(int *)(param_1 + 0x58));
    uVar2 = (uint)(byte)(&DAT_0047b83c)[bVar1 & 0x7f];
  }
  return (&DAT_0047b840)[uVar2 & 0x7f];
}

