/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401bbd reviewed_ilt_target_0043b4f0
 * Signature and identifiers may be inferred. Body: 00401bbd-00401bc1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_0043b4f0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  if (param_1 == (undefined4 *)&DAT_00528cc8) {
    _DAT_00528cc8 = _DAT_00528cc8 + -1;
    return;
  }
  puVar6 = (undefined4 *)0x0;
  puVar2 = _DAT_00528cc4;
  do {
    if (puVar2 == (undefined4 *)0x0) {
      puVar6 = param_1 + -4;
      iVar3 = CallDLL(puVar6,param_1[-4]);
      if (iVar3 == 0) {
        thunk_FUN_0042ec60(s_VirtualUnlock_failed__004d0a0c);
      }
      uVar8 = 0x8000;
      uVar7 = 0;
      iVar3 = CallDLL(puVar6,0,0x8000);
joined_r0x0043b55a:
      if (iVar3 == 0) {
        uVar7 = CallDLL(puVar6,uVar7,uVar8);
        thunk_FUN_0042ec60(s_VirtualFree_failed___i__004d09f0,uVar7);
      }
      return;
    }
    if ((puVar2 <= param_1) && (param_1 < puVar2 + 0x20000)) {
      iVar3 = param_1[-3];
      iVar1 = param_1[-2];
      *(int *)(iVar3 + 8) = iVar1;
      *(int *)(iVar1 + 4) = iVar3;
      if ((undefined4 *)puVar2[6] != puVar2 + 0x1fffc) {
        return;
      }
      if (puVar6 == (undefined4 *)0x0) {
        _DAT_00528cc4 = (undefined4 *)*puVar2;
      }
      else {
        *puVar6 = *puVar2;
      }
      *puVar2 = _DAT_00528cc4;
      _DAT_00528cc4 = puVar2;
      puVar6 = (undefined4 *)*puVar2;
      puVar5 = puVar2;
      if ((undefined4 *)*puVar2 == (undefined4 *)0x0) {
        return;
      }
      while (puVar4 = puVar6, (undefined4 *)puVar4[6] != puVar4 + 0x1fffc) {
        puVar6 = (undefined4 *)*puVar4;
        puVar5 = puVar4;
        if ((undefined4 *)*puVar4 == (undefined4 *)0x0) {
          return;
        }
      }
      puVar6 = puVar4 + -4;
      *puVar5 = *puVar4;
      iVar3 = CallDLL(puVar6,*puVar6);
      if (iVar3 == 0) {
        thunk_FUN_0042ec60(s_VirtualUnlock_failed__004d0a0c);
      }
      uVar8 = 0x8000;
      uVar7 = 0;
      iVar3 = CallDLL(puVar6,0,0x8000);
      goto joined_r0x0043b55a;
    }
    puVar6 = puVar2;
    puVar2 = (undefined4 *)*puVar2;
  } while( true );
}

