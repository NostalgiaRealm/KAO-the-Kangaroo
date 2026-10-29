/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402491 thunk_FUN_0049e1d0
 * Signature and identifiers may be inferred. Body: 00402491-00402495
 * Decompiler message: 
 */

void thunk_FUN_0049e1d0(void)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = &DAT_005ccf9c;
  do {
    if ((piVar2[1] == 0) || (*piVar2 == 0)) {
      piVar2[7] = 0;
    }
    else {
      if (DAT_005e3564 == 0) {
        iVar1 = (**(code **)(*(int *)piVar2[-1] + 0x48))((int *)piVar2[-1]);
        if (iVar1 != 0) {
          thunk_FUN_0042ec60(s_Cant_stop_sbuffer___004df1d8);
        }
      }
      piVar2[7] = 1;
    }
    piVar2 = piVar2 + 9;
  } while ((int)piVar2 < 0x5cd41c);
  return;
}

