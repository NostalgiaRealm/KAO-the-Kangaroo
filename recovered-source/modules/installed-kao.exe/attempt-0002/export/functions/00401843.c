/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401843 thunk_FUN_00448b80
 * Signature and identifiers may be inferred. Body: 00401843-00401847
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00448b80(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = DAT_00557d3c & 3;
  DAT_004d2d54 = 0;
  DAT_005581d8 = 0;
  thunk_FUN_00494c00();
  if (uVar2 == 0) {
    thunk_FUN_00477610();
    _DAT_005efba8 = _DAT_005efba8 + 0.07;
  }
  else {
    thunk_FUN_00478f30();
  }
  thunk_FUN_00429330();
  iVar1 = thunk_FUN_00437c00();
  thunk_FUN_0046a650();
  if (iVar1 == 0x7d) {
    if (DAT_0055a0c8 != 0) {
      thunk_FUN_00457b10(0x7d,0);
    }
  }
  else if (iVar1 == 2) {
    DAT_005581a8 = 0;
    thunk_FUN_00437fe0();
    if (DAT_005581c4 != 0) {
      thunk_FUN_004a79b0();
    }
    DAT_00557d38 = 6;
  }
  thunk_FUN_0043cb50(uVar2);
  if (uVar2 == 0) {
    thunk_FUN_00419840();
    return;
  }
  return;
}

