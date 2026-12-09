/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00438d00 FUN_00438d00
 * Signature and identifiers may be inferred. Body: 00438d00-00438e0b
 * Decompiler message: 
 */

void FUN_00438d00(undefined2 param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 local_18 [4];
  undefined4 local_8;
  undefined4 local_4;
  
  if (DAT_005261f8 != 0) {
    local_18[0] = *param_2;
    local_18[1] = param_2[1];
    local_18[3] = *param_3;
    local_18[2] = param_2[2];
    local_8 = param_3[1];
    DAT_00526204 = DAT_00526204 + 1;
    local_4 = param_3[2];
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x86;
    iVar1 = DAT_005261f4 + 1;
    uVar2 = DAT_005261f4 + 3;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined2 *)(DAT_005261ec + DAT_005261f4) = param_1;
    iVar1 = DAT_005261f4 + 2;
    uVar2 = DAT_005261f4 + 0x1a;
    DAT_005261f4 = iVar1;
    if (0xffeff < uVar2) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    puVar3 = local_18;
    puVar4 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    DAT_005261f4 = DAT_005261f4 + 0x18;
  }
  return;
}

