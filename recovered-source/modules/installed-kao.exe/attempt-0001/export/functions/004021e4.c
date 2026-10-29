/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021e4 thunk_FUN_0042ec60
 * Signature and identifiers may be inferred. Body: 004021e4-004021e8
 * Decompiler message: 
 */

void thunk_FUN_0042ec60(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  undefined1 auStack_400 [1024];
  
  DAT_00524f70 = DAT_00524f70 + 1;
  if (DAT_00524f68 != 0) {
    if (DAT_00524b60 == 2) {
      DAT_00524f64 = FUN_004b4199(&DAT_00524b64,&DAT_004d056c);
      if (DAT_00524f64 == 0) {
        thunk_FUN_0042ec60(s_error____reopen_failed__004d0594);
      }
    }
    FUN_004b4122(DAT_00524f64,s_Error__004d0588);
    FUN_004b4229(DAT_00524f64,param_1,&stack0x00000008);
    FUN_004b43f7(&DAT_004d0584,DAT_00524f64);
    if (DAT_00647bbc != 0) {
      uVar2 = FUN_004b43cb(DAT_00647bbc);
      FUN_004b4122(DAT_00524f64,s_because__i____s_004d0570,DAT_00647bbc,uVar2);
    }
    if (DAT_00524b60 == 2) {
      FUN_004b40cc(DAT_00524f64);
    }
  }
  FUN_004b437a(auStack_400,param_1,&stack0x00000008);
  thunk_FUN_004a6900(auStack_400);
  if ((DAT_00524f68 != 0) && (DAT_00524f68 = 0, DAT_00524b60 != 2)) {
    FUN_004b40cc(DAT_00524f64);
  }
  if (DAT_00524f70 == 1) {
    thunk_FUN_0044ba10(0);
  }
  FUN_004b4287(1);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

