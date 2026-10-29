/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041fee0 FUN_0041fee0
 * Signature and identifiers may be inferred. Body: 0041fee0-0041ff13
 * Decompiler message: 
 */

int FUN_0041fee0(void)

{
  byte bVar1;
  int iVar2;
  
  if (DAT_0047d728 != (code *)0x0) {
    iVar2 = (*DAT_0047d728)();
    if (iVar2 != 0) {
      bVar1 = 1;
      goto LAB_0041ff0c;
    }
  }
  bVar1 = 0;
LAB_0041ff0c:
  return -(uint)bVar1;
}

