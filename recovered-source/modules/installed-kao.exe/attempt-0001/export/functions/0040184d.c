/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040184d thunk_FUN_00438470
 * Signature and identifiers may be inferred. Body: 0040184d-00401851
 * Decompiler message: 
 */

void thunk_FUN_00438470(byte param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_005261f8 != 0) {
    DAT_00526204 = DAT_00526204 + 1;
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x42;
    iVar1 = DAT_005261f4 + 1;
    uVar2 = DAT_005261f4 + 3;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(ushort *)(DAT_005261ec + DAT_005261f4) = (ushort)param_1;
    iVar1 = DAT_005261f4 + 2;
    uVar2 = DAT_005261f4 + 3;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(bool *)(DAT_005261ec + DAT_005261f4) = param_2 != 0;
    DAT_005261f4 = DAT_005261f4 + 1;
  }
  return;
}

