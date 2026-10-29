/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043efac FUN_0043efac
 * Signature and identifiers may be inferred. Body: 0043efac-0043eff4
 * Decompiler message: 
 */

uint FUN_0043efac(int param_1)

{
  int *piVar1;
  undefined4 extraout_ECX;
  uint uVar2;
  undefined4 extraout_EDX;
  
  uVar2 = 0;
  if (PTR_DAT_0047cde8[9] != '\0') {
    if (*(char *)(param_1 + 0x35) == '\0') {
      uVar2 = (uint)(*(char *)(param_1 + 0x24) == '\x01');
    }
    else {
      piVar1 = FUN_0043a15c((POINT *)(param_1 + 0x48));
      if (piVar1 == (int *)0x0) {
        uVar2 = FUN_0044955c(*(int *)PTR_DAT_0047cc8c);
      }
      else {
        uVar2 = FUN_00403020(piVar1,extraout_EDX,extraout_ECX);
      }
    }
  }
  return uVar2;
}

