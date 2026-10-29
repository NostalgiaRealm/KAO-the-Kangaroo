/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004013e4 FUN_004013e4
 * Signature and identifiers may be inferred. Body: 004013e4-00401432
 * Decompiler message: 
 */

int * FUN_004013e4(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  
  if (DAT_0047d450 == (int *)0x0) {
    puVar1 = LocalAlloc(0,0x644);
    if (puVar1 == (undefined4 *)0x0) {
      return (int *)0x0;
    }
    *puVar1 = DAT_0047d44c;
    iVar3 = 0;
    DAT_0047d44c = puVar1;
    do {
      piVar2 = puVar1 + iVar3 * 4 + 1;
      *piVar2 = (int)DAT_0047d450;
      iVar3 = iVar3 + 1;
      DAT_0047d450 = piVar2;
    } while (iVar3 != 100);
  }
  piVar2 = DAT_0047d450;
  DAT_0047d450 = (int *)*DAT_0047d450;
  return piVar2;
}

