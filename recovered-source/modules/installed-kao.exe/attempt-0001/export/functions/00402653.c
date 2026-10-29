/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402653 thunk_FUN_004a78f0
 * Signature and identifiers may be inferred. Body: 00402653-00402657
 * Decompiler message: 
 */

int thunk_FUN_004a78f0(code *param_1,undefined4 param_2)

{
  int iVar1;
  MSG MStack_1c;
  
  do {
    do {
      if ((DAT_005581a0 != 0) || (iVar1 = CallDLL(&MStack_1c,0,0,0), iVar1 == 0)) {
        return 1;
      }
      TranslateMessage(&MStack_1c);
      DispatchMessageA(&MStack_1c);
    } while (DAT_0063551c == 0);
    thunk_FUN_0044e140();
    if (DAT_0055a6b0 == 0x58) {
      DAT_005581a0 = 1;
    }
    iVar1 = (*param_1)(param_2);
  } while (iVar1 == 0);
  return iVar1;
}

