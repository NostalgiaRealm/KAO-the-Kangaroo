/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ff14 FUN_0041ff14
 * Signature and identifiers may be inferred. Body: 0041ff14-0041ff3b
 * Decompiler message: 
 */

int FUN_0041ff14(void)

{
  byte bVar1;
  int iVar2;
  
  if (DAT_0047d72c != (code *)0x0) {
    iVar2 = (*DAT_0047d72c)();
    if (iVar2 != 0) {
      bVar1 = 1;
      goto LAB_0041ff34;
    }
  }
  bVar1 = 0;
LAB_0041ff34:
  return -(uint)bVar1;
}

