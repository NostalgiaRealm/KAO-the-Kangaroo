/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004028f6 thunk_FUN_00475b10
 * Signature and identifiers may be inferred. Body: 004028f6-004028fa
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00475b10(void)

{
  undefined4 *puVar1;
  
  _DAT_0057e5a8 = 0;
  _DAT_0057e5b4 = 0;
  _DAT_0057e5ac = 0;
  _DAT_0057e5b8 = 0;
  _DAT_0057e5b0 = 0;
  _DAT_0057e5bc = 0;
  puVar1 = &DAT_0058d5a8;
  do {
    if (puVar1[6] != 0) {
      thunk_FUN_004790a0(puVar1,1);
    }
    puVar1 = puVar1 + 0x38;
  } while ((int)puVar1 < 0x5a95a8);
  DAT_005ab27c = 0;
  if (DAT_004dc850 != -1) {
    thunk_FUN_0049e950(DAT_004dc850,0);
    DAT_004dc850 = -1;
  }
  if (DAT_004dc854 != -1) {
    thunk_FUN_0049e950(DAT_004dc854,0);
    DAT_004dc854 = -1;
  }
  return;
}

