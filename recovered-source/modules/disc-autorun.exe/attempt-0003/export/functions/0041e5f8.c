/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041e5f8 FUN_0041e5f8
 * Signature and identifiers may be inferred. Body: 0041e5f8-0041e628
 * Decompiler message: 
 */

int FUN_0041e5f8(void)

{
  byte bVar1;
  int iVar2;
  
  if (DAT_0047d6b4 == 0) {
    FUN_0041e598();
  }
  if (DAT_0047d6b8 != (code *)0x0) {
    iVar2 = (*DAT_0047d6b8)();
    if (iVar2 != 0) {
      bVar1 = 1;
      goto LAB_0041e623;
    }
  }
  bVar1 = 0;
LAB_0041e623:
  return -(uint)bVar1;
}

