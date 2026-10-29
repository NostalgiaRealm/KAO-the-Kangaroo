/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040172b thunk_FUN_00430140
 * Signature and identifiers may be inferred. Body: 0040172b-0040172f
 * Decompiler message: 
 */

void thunk_FUN_00430140(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  bool bVar6;
  
  iVar4 = 0;
  if (0 < DAT_005a95a8) {
    piVar5 = &DAT_0057fe78;
    do {
      iVar1 = *piVar5;
      if (iVar1 != *(int *)(DAT_00526218 + iVar4 * 4)) {
        if (iVar1 == 0) {
          bVar6 = DAT_00557d3c != 0;
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x44;
          iVar2 = DAT_005261f4 + 1;
          uVar3 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar2;
          if (0xffeff < uVar3) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(ushort *)(DAT_005261ec + DAT_005261f4) = (ushort)iVar4 & 0xff;
          iVar2 = DAT_005261f4 + 2;
          uVar3 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar2;
          if (0xffeff < uVar3) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(bool *)(DAT_005261ec + DAT_005261f4) = bVar6;
          DAT_005261f4 = DAT_005261f4 + 1;
        }
        else {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x43;
          iVar2 = DAT_005261f4 + 1;
          uVar3 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar2;
          if (0xffeff < uVar3) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(ushort *)(DAT_005261ec + DAT_005261f4) = (ushort)iVar4 & 0xff;
          DAT_005261f4 = DAT_005261f4 + 2;
        }
        *(int *)(DAT_00526218 + iVar4 * 4) = iVar1;
      }
      iVar4 = iVar4 + 1;
      piVar5 = piVar5 + 0x23;
    } while (iVar4 < DAT_005a95a8);
  }
  return;
}

