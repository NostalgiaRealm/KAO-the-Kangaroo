/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040191a thunk_FUN_0042ebd0
 * Signature and identifiers may be inferred. Body: 0040191a-0040191e
 * Decompiler message: 
 */

void thunk_FUN_0042ebd0(undefined4 param_1)

{
  if ((DAT_00524f68 != 0) && (DAT_00524b60 != 3)) {
    if (DAT_00524b60 == 2) {
      DAT_00524f64 = FUN_004b4199(&DAT_00524b64,&DAT_004d056c);
      if (DAT_00524f64 == 0) {
        thunk_FUN_0042ec60(s_dprintf____reopen_failed__004d054c);
      }
    }
    FUN_004b4229(DAT_00524f64,param_1,&stack0x00000008);
    if (DAT_00524b60 == 2) {
      FUN_004b40cc(DAT_00524f64);
    }
  }
  return;
}

