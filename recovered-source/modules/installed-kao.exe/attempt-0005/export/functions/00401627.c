/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401627 thunk_FUN_00454970
 * Signature and identifiers may be inferred. Body: 00401627-0040162b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00454970(int param_1,int param_2,int param_3)

{
  ushort *puVar1;
  
  if (param_2 != 0) {
    puVar1 = (ushort *)(param_1 + 0x10);
    do {
      if ((puVar1[4] & 0x2000) != 0) {
        DAT_00635730 = 1;
        _DAT_00635734 = *(undefined4 *)((uint)*puVar1 * 0x10 + 4 + param_3);
      }
      puVar1 = puVar1 + 0x10;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

