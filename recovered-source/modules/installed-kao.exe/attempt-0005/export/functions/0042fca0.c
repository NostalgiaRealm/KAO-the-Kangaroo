/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042fca0 reviewed_ilt_target_0042fca0
 * Signature and identifiers may be inferred. Body: 0042fca0-0042fd82
 * Decompiler message: 
 */

void reviewed_ilt_target_0042fca0
               (undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  int iVar1;
  uint uVar2;
  
  DAT_00526204 = DAT_00526204 + 1;
  if (0xffeff < DAT_005261f4 + 1U) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  *(undefined1 *)(DAT_005261ec + DAT_005261f4) = param_1;
  iVar1 = DAT_005261f4 + 1;
  uVar2 = DAT_005261f4 + 2;
  DAT_005261f4 = iVar1;
  if (0xffeff < uVar2) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  *(undefined1 *)(DAT_005261ec + DAT_005261f4) = param_2;
  iVar1 = DAT_005261f4 + 1;
  uVar2 = DAT_005261f4 + 2;
  DAT_005261f4 = iVar1;
  if (0xffeff < uVar2) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  *(undefined1 *)(DAT_005261ec + DAT_005261f4) = param_3;
  iVar1 = DAT_005261f4 + 1;
  uVar2 = DAT_005261f4 + 2;
  DAT_005261f4 = iVar1;
  if (0xffeff < uVar2) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  *(undefined1 *)(DAT_005261ec + DAT_005261f4) = param_4;
  DAT_005261f4 = DAT_005261f4 + 1;
  return;
}

