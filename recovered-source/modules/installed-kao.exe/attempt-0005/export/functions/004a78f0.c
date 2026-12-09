/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a78f0 FUN_004a78f0
 * Signature and identifiers may be inferred. Body: 004a78f0-004a7977
 * Decompiler message: 
 */

int FUN_004a78f0(code *param_1,undefined4 param_2)

{
  int iVar1;
  MSG local_1c;
  
  do {
    do {
      if ((DAT_005581a0 != 0) || (iVar1 = CallDLL(&local_1c,0,0,0), iVar1 == 0)) {
        return 1;
      }
      TranslateMessage(&local_1c);
      DispatchMessageA(&local_1c);
    } while (DAT_0063551c == 0);
    thunk_FUN_0044e140();
    if (DAT_0055a6b0 == 0x58) {
      DAT_005581a0 = 1;
    }
    iVar1 = (*param_1)(param_2);
  } while (iVar1 == 0);
  return iVar1;
}

