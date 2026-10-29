/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004585d0 reviewed_ilt_target_004585d0
 * Signature and identifiers may be inferred. Body: 004585d0-0045862a
 * Decompiler message: 
 */

int reviewed_ilt_target_004585d0(int param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = param_2 + 1;
  param_1 = param_1 + iVar3 * 0x34;
  if (*(int *)(param_1 + 0xc) != 10) {
    piVar2 = (int *)(param_1 + 0x24);
    do {
      if ((piVar2[-3] != 0) && (((int *)*piVar2 == (int *)0x0 || (*(int *)*piVar2 == 0)))) {
        thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
        return iVar3;
      }
      piVar1 = piVar2 + 7;
      piVar2 = piVar2 + 0xd;
      iVar3 = iVar3 + 1;
    } while (*piVar1 != 10);
  }
  return param_2;
}

