/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be2c4 FUN_004be2c4
 * Signature and identifiers may be inferred. Body: 004be2c4-004be31a
 * Decompiler message: 
 */

undefined4 FUN_004be2c4(uint param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = DAT_00647bc0;
  if ((param_1 < DAT_006495dc) &&
     ((*(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 8) & 1) != 0)) {
    uVar1 = FUN_004be4a1(param_1);
    iVar2 = CallDLL(uVar1);
    if (iVar2 == 0) {
      iVar2 = CallDLL(uVar1);
    }
    else {
      iVar2 = 0;
    }
    if (iVar2 == 0) {
      return 0;
    }
  }
  DAT_00647bc0 = iVar2;
  DAT_00647bbc = 9;
  return 0xffffffff;
}

