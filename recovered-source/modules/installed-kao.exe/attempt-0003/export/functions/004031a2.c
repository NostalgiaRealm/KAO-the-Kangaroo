/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031a2 thunk_FUN_00431840
 * Signature and identifiers may be inferred. Body: 004031a2-004031a6
 * Decompiler message: 
 */

void thunk_FUN_00431840(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  undefined2 uStack_8;
  undefined2 uStack_4;
  
  uVar6 = 0;
  if (DAT_006357a0 != 0) {
    piVar5 = (int *)(DAT_0063579c + 0x6c);
    piVar4 = (int *)(DAT_00526214 + 8);
    do {
      iVar1 = piVar5[2];
      uStack_8 = (undefined2)uVar6;
      if (piVar4[1] != iVar1) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x70;
        iVar2 = DAT_005261f4 + 1;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_8;
        iVar2 = DAT_005261f4 + 2;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(char *)(DAT_005261ec + DAT_005261f4) = (char)iVar1;
        DAT_005261f4 = DAT_005261f4 + 1;
      }
      iVar1 = *piVar5;
      if (*piVar4 != iVar1) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x71;
        iVar2 = DAT_005261f4 + 1;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_8;
        iVar2 = DAT_005261f4 + 2;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(char *)(DAT_005261ec + DAT_005261f4) = (char)iVar1;
        DAT_005261f4 = DAT_005261f4 + 1;
      }
      iVar1 = piVar5[-2];
      if (piVar4[-1] != iVar1) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x72;
        iVar2 = DAT_005261f4 + 1;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_8;
        iVar2 = DAT_005261f4 + 2;
        uVar3 = DAT_005261f4 + 4;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        uStack_4 = (undefined2)iVar1;
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_4;
        DAT_005261f4 = DAT_005261f4 + 2;
      }
      iVar1 = piVar5[-0xe];
      if (piVar4[-2] != iVar1) {
        DAT_00526204 = DAT_00526204 + 1;
        if (0xffeff < DAT_005261f4 + 1U) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x73;
        iVar2 = DAT_005261f4 + 1;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(undefined2 *)(DAT_005261ec + DAT_005261f4) = uStack_8;
        iVar2 = DAT_005261f4 + 2;
        uVar3 = DAT_005261f4 + 3;
        DAT_005261f4 = iVar2;
        if (0xffeff < uVar3) {
          thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
        }
        *(char *)(DAT_005261ec + DAT_005261f4) = (char)iVar1;
        DAT_005261f4 = DAT_005261f4 + 1;
      }
      piVar4 = piVar4 + 4;
      piVar5 = piVar5 + 0x28;
      uVar6 = uVar6 + 1;
    } while (uVar6 < DAT_006357a0);
  }
  return;
}

