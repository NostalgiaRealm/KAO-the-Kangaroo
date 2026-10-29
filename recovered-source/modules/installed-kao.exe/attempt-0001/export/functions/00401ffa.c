/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ffa thunk_FUN_0049dcd0
 * Signature and identifiers may be inferred. Body: 00401ffa-00401ffe
 * Decompiler message: 
 */

void thunk_FUN_0049dcd0(int param_1)

{
  int iVar1;
  
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*(int *)(&DAT_005ccf98)[param_1 * 9] + 0x48))
                      ((int *)(&DAT_005ccf98)[param_1 * 9]);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_stop_sbuffer___004df1d8);
    }
    if (DAT_005e3564 == 0) {
      iVar1 = (**(code **)(*(int *)(&DAT_005ccf98)[param_1 * 9] + 8))
                        ((int *)(&DAT_005ccf98)[param_1 * 9]);
      if (iVar1 != 0) {
        thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
      }
    }
    (&DAT_005ccfa0)[param_1 * 9] = 0;
    (&DAT_005ccf9c)[param_1 * 9] = 0;
    (&DAT_005ccfb8)[param_1 * 9] = 0;
    *(undefined4 *)(&DAT_005ccfb4)[param_1 * 9] = 0;
  }
  return;
}

