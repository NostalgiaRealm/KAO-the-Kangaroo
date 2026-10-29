/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e73 thunk_FUN_004a3190
 * Signature and identifiers may be inferred. Body: 00402e73-00402e77
 * Decompiler message: 
 */

void thunk_FUN_004a3190(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  if ((DAT_0055b1c4 != 3) && (DAT_0055b1c4 != 4)) {
    (*DAT_005ccd88)(DAT_00628c74,DAT_0055ad18,DAT_0055ad1c);
    return;
  }
  uVar1 = DAT_0057d774 + 0x2000U & 0xffff;
  if (uVar1 < 0x8001) {
    if (0x4000 < uVar1) {
      uVar1 = 0x4000;
    }
  }
  else {
    uVar1 = 0;
  }
  uVar2 = __ftol(DAT_0055ad18,DAT_0055ad1c,uVar1,DAT_00628c74,0);
  (*DAT_005ccd88)(uVar2);
  return;
}

