/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a68 thunk_FUN_00441960
 * Signature and identifiers may be inferred. Body: 00402a68-00402a6c
 * Decompiler message: 
 */

int thunk_FUN_00441960(int param_1,undefined4 *param_2)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  
  piVar3 = &DAT_004d0c84;
  do {
    iVar1 = FUN_004c0fb0(piVar3[-1],param_1,*piVar3);
    if (iVar1 == 0) {
      if (piVar3[2] != 0) {
LAB_004419ab:
        pcVar2 = (char *)thunk_FUN_0042ef00(*piVar3 + param_1);
        if (piVar3[2] != 0) {
          if (*pcVar2 != '\0') {
            thunk_FUN_0043ffd0(s_Token_not_expected_after___s___004d2540,piVar3[-1]);
          }
          *param_2 = 0;
          return piVar3[1];
        }
        if (*pcVar2 == '\0') {
          thunk_FUN_0043ffd0(s_Token_expected_after___s___004d2520,piVar3[-1]);
        }
        *param_2 = pcVar2;
        return piVar3[1];
      }
      iVar1 = FUN_004b3395(*(undefined1 *)(*piVar3 + param_1));
      if (iVar1 != 0) goto LAB_004419ab;
    }
    piVar3 = piVar3 + 4;
    if ((int *)0x4d0d43 < piVar3) {
      return -1;
    }
  } while( true );
}

