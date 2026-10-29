/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402987 thunk_FUN_00438e60
 * Signature and identifiers may be inferred. Body: 00402987-0040298b
 * Decompiler message: 
 */

void thunk_FUN_00438e60(undefined2 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4
                       )

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 auStack_14 [4];
  undefined4 uStack_4;
  
  if (DAT_005261f8 != 0) {
    auStack_14[0] = *param_2;
    auStack_14[3] = param_3;
    auStack_14[1] = param_2[1];
    DAT_00526204 = DAT_00526204 + 1;
    auStack_14[2] = param_2[2];
    uStack_4 = param_4;
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x85;
    iVar1 = DAT_005261f4 + 1;
    uVar2 = DAT_005261f4 + 3;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined2 *)(DAT_005261ec + DAT_005261f4) = param_1;
    iVar1 = DAT_005261f4 + 2;
    uVar2 = DAT_005261f4 + 0x16;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    puVar3 = auStack_14;
    puVar4 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    for (iVar1 = 5; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    DAT_005261f4 = DAT_005261f4 + 0x14;
  }
  return;
}

