/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012da thunk_FUN_00436590
 * Signature and identifiers may be inferred. Body: 004012da-004012de
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00436590(undefined4 param_1,char param_2)

{
  ushort *puVar1;
  int iVar2;
  
  if (DAT_005261f0 < DAT_005261f4 + 2U) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8,param_1);
  }
  puVar1 = (ushort *)(DAT_005261ec + DAT_005261f4);
  DAT_005261f4 = DAT_005261f4 + 2;
  iVar2 = (uint)*puVar1 * 0x30 + DAT_00635790;
  if (param_2 == 'P') {
    *(undefined1 *)(iVar2 + 0x29) = 0;
    return;
  }
  if (param_2 == 'Q') {
    *(undefined1 *)(iVar2 + 0x29) = 1;
    return;
  }
  if (param_2 != 'R') {
    thunk_FUN_0042ec60(s_Unknown_DW2_BNS_chunk__004d0868);
    return;
  }
  *(undefined1 *)(iVar2 + 0x29) = 0;
  if (*(int *)(iVar2 + 0x10) == 8) {
    if (DAT_005261f0 < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
    }
    DAT_005261f4 = DAT_005261f4 + 1;
  }
  switch(*(undefined4 *)(iVar2 + 0x10)) {
  case 0:
    DAT_00566080 = DAT_00566080 + 1;
    break;
  case 1:
    DAT_004daad0 = DAT_004daad0 + 0x32;
    goto LAB_0043669b;
  case 2:
    goto switchD_0043664b_caseD_2;
  case 3:
    DAT_00566b74 = DAT_00566b74 + 1;
    return;
  case 4:
    DAT_004daad0 = DAT_004daad0 + 0x19;
LAB_0043669b:
    if (DAT_004daad0 < 100) {
      return;
    }
    DAT_004daad0 = 100;
    return;
  case 5:
    DAT_004daad8 = DAT_004daad8 + 1;
    return;
  case 6:
    DAT_00566080 = DAT_00566080 + 10;
    break;
  default:
    goto switchD_0043664b_default;
  }
  iVar2 = thunk_FUN_0041aff0(DAT_00566080,iVar2);
  if (iVar2 != 0) {
switchD_0043664b_caseD_2:
    DAT_0056600c = DAT_0056600c + 1;
    return;
  }
switchD_0043664b_default:
  return;
}

