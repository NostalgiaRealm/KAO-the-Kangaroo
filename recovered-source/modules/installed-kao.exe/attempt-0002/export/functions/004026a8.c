/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026a8 thunk_FUN_004a5590
 * Signature and identifiers may be inferred. Body: 004026a8-004026ac
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a5590(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  bool bVar4;
  
  if (DAT_00628c50 != 0) {
    iVar1 = 0xe;
    bVar4 = true;
    piVar2 = &DAT_00628c18;
    piVar3 = &DAT_00628be0;
    do {
      if (iVar1 == 0) break;
      iVar1 = iVar1 + -1;
      bVar4 = *piVar2 == *piVar3;
      piVar2 = piVar2 + 1;
      piVar3 = piVar3 + 1;
    } while (bVar4);
    if (((bVar4) && (DAT_004d2d4c == _DAT_00628c54)) && (DAT_004d5da4 == _DAT_00628c58)) {
      return;
    }
  }
  thunk_FUN_004a52f0();
  return;
}

