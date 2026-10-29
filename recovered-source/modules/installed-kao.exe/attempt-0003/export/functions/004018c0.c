/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018c0 thunk_FUN_0046d4b0
 * Signature and identifiers may be inferred. Body: 004018c0-004018c4
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046d4b0(int param_1,int param_2)

{
  if (param_1 == 0) {
    if (DAT_004daae4 != -1) {
      thunk_FUN_00479300(DAT_004daae4,1,0);
      DAT_004daae4 = -1;
    }
  }
  else if (DAT_004daae4 == -1) {
    _DAT_00578e6c = 0xffffffff;
    _DAT_00578e5c = 0;
    _DAT_00578e60 = 0x14;
    if (param_2 == 0) {
      DAT_004daae4 = thunk_FUN_004764e0(0x2a,&DAT_00578e28,0,1);
      return;
    }
    DAT_004daae4 = thunk_FUN_004764e0(0x12,&DAT_00578e28,0,1);
    return;
  }
  return;
}

