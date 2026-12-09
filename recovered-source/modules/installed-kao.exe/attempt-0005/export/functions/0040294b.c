/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040294b thunk_FUN_00430410
 * Signature and identifiers may be inferred. Body: 0040294b-0040294f
 * Decompiler message: 
 */

void thunk_FUN_00430410(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined2 uStack_4;
  
  uVar5 = 0;
  if (DAT_0063578c != 0) {
    iVar6 = 0;
    iVar2 = DAT_00635790;
    do {
      uVar4 = (uint)(*(char *)(iVar6 + 0x29 + iVar2) != '\0');
      if (uVar4 != *(uint *)(DAT_0052621c + uVar5 * 4)) {
        uStack_4 = (undefined2)uVar5;
        if (uVar4 == 0) {
          if (DAT_00557d3c == 0) {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x50;
            iVar2 = DAT_005261f4 + 1;
            uVar3 = DAT_005261f4 + 3;
            DAT_005261f4 = iVar2;
            if (0xffeff < uVar3) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_4;
            goto LAB_00430688;
          }
          if (*(int *)(iVar6 + 0x10 + iVar2) != 8) {
            DAT_00526204 = DAT_00526204 + 1;
            if (0xffeff < DAT_005261f4 + 1U) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x52;
            iVar2 = DAT_005261f4 + 1;
            uVar3 = DAT_005261f4 + 3;
            DAT_005261f4 = iVar2;
            if (0xffeff < uVar3) {
              thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
            }
            *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_4;
            goto LAB_00430688;
          }
          uVar1 = *(undefined1 *)(iVar6 + 0x2c + iVar2);
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x52;
          iVar2 = DAT_005261f4 + 1;
          uVar3 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar2;
          if (0xffeff < uVar3) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_4;
          iVar2 = DAT_005261f4 + 2;
          uVar3 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar2;
          if (0xffeff < uVar3) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = uVar1;
          DAT_005261f4 = DAT_005261f4 + 1;
        }
        else {
          DAT_00526204 = DAT_00526204 + 1;
          if (0xffeff < DAT_005261f4 + 1U) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x51;
          iVar2 = DAT_005261f4 + 1;
          uVar3 = DAT_005261f4 + 3;
          DAT_005261f4 = iVar2;
          if (0xffeff < uVar3) {
            thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
          }
          *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_4;
LAB_00430688:
          DAT_005261f4 = DAT_005261f4 + 2;
        }
        *(uint *)(DAT_0052621c + uVar5 * 4) = uVar4;
        iVar2 = DAT_00635790;
      }
      uVar5 = uVar5 + 1;
      iVar6 = iVar6 + 0x30;
    } while (uVar5 < DAT_0063578c);
  }
  return;
}

