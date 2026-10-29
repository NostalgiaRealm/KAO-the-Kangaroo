/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a364 FUN_0042a364
 * Signature and identifiers may be inferred. Body: 0042a364-0042a3f6
 * Decompiler message: 
 */

undefined4 FUN_0042a364(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  piVar1 = *(int **)(DAT_0047d75c + 4);
  if ((((piVar1 != (int *)0x0) && ((char)piVar1[0x5f] != '\0')) && (piVar1[0x50] != 0)) &&
     (iVar2 = FUN_00430c8c((int)piVar1), iVar2 != 0)) {
    iVar2 = FUN_00430c8c((int)piVar1);
    if ((iVar2 == 1) &&
       (iVar2 = FUN_0040f860((undefined4 *)piVar1[0x50],0), iVar2 == *(int *)(DAT_0047d75c + 0x38)))
    {
      return 0;
    }
    piVar3 = FUN_0042ad20((POINT *)(DAT_0047d75c + 0xc),0);
    while( true ) {
      if (piVar3 == (int *)0x0) {
        return 0;
      }
      if (piVar1 == piVar3) {
        return 0;
      }
      iVar2 = FUN_0040f8bc(piVar1[0x50],(int)piVar3);
      if (iVar2 != -1) break;
      piVar3 = (int *)piVar3[9];
    }
    uVar4 = FUN_00430ca0((int)piVar1,iVar2);
  }
  return uVar4;
}

