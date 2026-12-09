/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402275 thunk_FUN_004a5480
 * Signature and identifiers may be inferred. Body: 00402275-00402279
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a5480(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_00628be0;
  for (iVar1 = 0xe; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_00628be0 = 200;
  DAT_00628be4 = 0xd0;
  _DAT_00628be8 = 0xcb;
  _DAT_00628bec = 0xcd;
  _DAT_00628bf0 = 0x2a;
  _DAT_00628bf4 = 0x1c;
  _DAT_00628bf8 = 0x52;
  _DAT_00628bfc = 0x1d;
  _DAT_00628c00 = 0x38;
  _DAT_00628c04 = 0x36;
  _DAT_00628c08 = 0x2c;
  _DAT_00628c0c = 0x2d;
  _DAT_00628c10 = 0x39;
  _DAT_00628c14 = 199;
  DAT_00628c50 = thunk_FUN_004a4fd0();
  _DAT_00628c54 = DAT_004d2d4c;
  _DAT_00628c58 = DAT_004d5da4;
  puVar2 = &DAT_00628be0;
  puVar3 = &DAT_00628c18;
  for (iVar1 = 0xe; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

