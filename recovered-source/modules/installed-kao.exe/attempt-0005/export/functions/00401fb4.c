/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401fb4 reviewed_ilt_target_0044e390
 * Signature and identifiers may be inferred. Body: 00401fb4-00401fb8
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0044e390(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((DAT_0055a7dc != (int *)0x0) && (DAT_0063551c != 0)) {
    do {
      iVar1 = (**(code **)(*DAT_0055a7dc + 0x24))(DAT_0055a7dc,0x100,param_1);
      if (iVar1 != -0x7ff8ffe2) break;
      iVar1 = (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
      if (iVar1 < 0) {
        uVar2 = thunk_FUN_0044ecc0(iVar1);
        thunk_FUN_0042ec60(s_bActive__i___DInput_keyboard_upd_004d3768,DAT_0063551c,iVar1,uVar2);
        return 0;
      }
    } while (iVar1 == -0x7ff8ffe2);
    if (iVar1 < 0) {
      uVar2 = thunk_FUN_0044ecc0(iVar1);
      thunk_FUN_0042ec60(s_bActive__i___DInput_keyboard_upd_004d37e4,DAT_0063551c,iVar1,uVar2);
      return 0;
    }
  }
  return 1;
}

