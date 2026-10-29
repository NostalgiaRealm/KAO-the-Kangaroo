/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043b2d0 reviewed_ilt_target_0043b2d0
 * Signature and identifiers may be inferred. Body: 0043b2d0-0043b403
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * reviewed_ilt_target_0043b2d0(uint param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  int iVar3;
  uint *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  if (param_1 == 0) {
    _DAT_00528cc8 = _DAT_00528cc8 + 1;
    return (uint *)&DAT_00528cc8;
  }
  if (param_1 < 0x8001) {
    uVar6 = param_1 + 0xf & 0xfffffff0;
    puVar2 = _DAT_00528cc4;
    while( true ) {
      if (puVar2 == (undefined4 *)0x0) {
        puVar2 = (undefined4 *)CallDLL(0,0x81000,0x1000,4);
        iVar3 = CallDLL(puVar2,0x81000);
        if (iVar3 == 0) {
          thunk_FUN_0042ec60(s_VirtualLock_failed__004d09d8);
        }
        *puVar2 = 0x81000;
        puVar5 = puVar2 + 4;
        if (puVar5 == (undefined4 *)0x0) {
          thunk_FUN_0042ec60(s_Pool_create____no_memory__004d09b8);
        }
        puVar2[8] = 0x65746173;
        puVar2[0xb] = 0;
        puVar2[10] = puVar2 + 0x20000;
        puVar2[9] = 0;
        puVar2[0x20000] = 0x65746172;
        puVar2[0x20003] = 0;
        puVar2[0x20001] = puVar2 + 8;
        puVar2[0x20002] = 0;
        *puVar5 = _DAT_00528cc4;
        _DAT_00528cc4 = puVar5;
        puVar1 = (uint *)reviewed_callback_0043b460(puVar5,uVar6);
        return puVar1;
      }
      puVar1 = (uint *)reviewed_callback_0043b460(puVar2,uVar6);
      if (puVar1 != (uint *)0x0) break;
      puVar2 = (undefined4 *)*puVar2;
    }
  }
  else {
    uVar6 = param_1 + 0x100f & 0xfffff000;
    puVar4 = (uint *)CallDLL(0,uVar6,0x1000,4);
    iVar3 = CallDLL(puVar4,uVar6);
    if (iVar3 == 0) {
      thunk_FUN_0042ec60(s_VirtualLock_failed__004d09d8);
    }
    puVar1 = puVar4 + 4;
    *puVar4 = uVar6;
    if (puVar1 == (uint *)0x0) {
      thunk_FUN_0042ec60(s_No_memory_004d09ac);
      puVar1 = (uint *)0x0;
    }
  }
  return puVar1;
}

