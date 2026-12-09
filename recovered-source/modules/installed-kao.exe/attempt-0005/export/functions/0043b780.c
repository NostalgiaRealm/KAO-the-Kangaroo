/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043b780 reviewed_ilt_target_0043b780
 * Signature and identifiers may be inferred. Body: 0043b780-0043b7fb
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_0043b780(void)

{
  int *piVar1;
  int *piVar2;
  BOOL BVar3;
  undefined4 uVar4;
  
  piVar2 = _DAT_00528cc4;
  if (_DAT_00528cc4 == (int *)0x0) {
    _DAT_00528cc4 = (int *)0x0;
    _DAT_00528cc8 = 0;
    return;
  }
  do {
    piVar1 = (int *)*piVar2;
    BVar3 = VirtualUnlock(piVar2 + -4,piVar2[-4]);
    if (BVar3 == 0) {
      thunk_FUN_0042ec60(s_VirtualUnlock_failed__004d0a0c);
    }
    BVar3 = VirtualFree(piVar2 + -4,0,0x8000);
    if (BVar3 == 0) {
      uVar4 = CallDLL();
      thunk_FUN_0042ec60(s_VirtualFree_failed___i__004d09f0,uVar4);
    }
    piVar2 = piVar1;
  } while (piVar1 != (int *)0x0);
  _DAT_00528cc4 = piVar1;
  _DAT_00528cc8 = (int)piVar1;
  return;
}

