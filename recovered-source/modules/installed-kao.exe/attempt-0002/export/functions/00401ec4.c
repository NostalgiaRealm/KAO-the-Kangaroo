/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ec4 thunk_FUN_0046d550
 * Signature and identifiers may be inferred. Body: 00401ec4-00401ec8
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046d550(int param_1)

{
  if (param_1 == 0) {
    if (DAT_005660b0 != -1) {
      thunk_FUN_00479300(DAT_005660b0,0,0);
      DAT_005660b0 = -1;
    }
  }
  else if (DAT_005660b0 == -1) {
    _DAT_00578ed4 = 0xffffffff;
    _DAT_00578ec4 = 2;
    _DAT_00578ec8 = 0x14;
    DAT_005660b0 = thunk_FUN_004764e0(0x12,&DAT_00578e90,0,1);
    return;
  }
  return;
}

