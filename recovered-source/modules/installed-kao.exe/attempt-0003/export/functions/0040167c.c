/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040167c reviewed_ilt_target_00458650
 * Signature and identifiers may be inferred. Body: 0040167c-00401680
 * Decompiler message: 
 */

int reviewed_ilt_target_00458650(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  if (param_2 != 0) {
    iVar2 = param_2 + -1;
    if (-1 < iVar2) {
      piVar1 = (int *)(param_1 + param_2 * 0x34 + -0x10);
      do {
        if ((piVar1[-3] != 0) && (((int *)*piVar1 == (int *)0x0 || (*(int *)*piVar1 == 0)))) {
          thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
          return iVar2;
        }
        piVar1 = piVar1 + -0xd;
        iVar2 = iVar2 + -1;
      } while (-1 < iVar2);
    }
  }
  return param_2;
}

