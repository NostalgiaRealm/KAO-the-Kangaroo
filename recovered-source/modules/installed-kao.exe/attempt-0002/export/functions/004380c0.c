/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004380c0 FUN_004380c0
 * Signature and identifiers may be inferred. Body: 004380c0-00438240
 * Decompiler message: 
 */

void FUN_004380c0(undefined1 param_1,undefined2 param_2,undefined4 *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 local_3c [4];
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  if (DAT_005261f8 != 0) {
    local_18 = param_3[0xd];
    local_14 = param_3[0xe];
    local_10 = param_3[0xf];
    local_c = param_3[0x10];
    local_8 = param_3[0x11];
    local_4 = param_3[0x12];
    local_3c[3] = param_3[3];
    local_2c = param_3[4];
    local_28 = param_3[5];
    local_24 = param_3[6];
    local_20 = param_3[7];
    local_3c[0] = *param_3;
    local_1c = param_3[8];
    local_3c[1] = param_3[1];
    DAT_00526204 = DAT_00526204 + 1;
    local_3c[2] = param_3[2];
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x40;
    iVar1 = DAT_005261f4 + 1;
    uVar2 = DAT_005261f4 + 2;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = param_1;
    iVar1 = DAT_005261f4 + 1;
    uVar2 = DAT_005261f4 + 3;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined2 *)(DAT_005261ec + DAT_005261f4) = param_2;
    iVar1 = DAT_005261f4 + 2;
    uVar2 = DAT_005261f4 + 0x3e;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    puVar3 = local_3c;
    puVar4 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    for (iVar1 = 0xf; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    DAT_005261f4 = DAT_005261f4 + 0x3c;
  }
  return;
}

