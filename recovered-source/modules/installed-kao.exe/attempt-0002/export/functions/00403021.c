/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403021 reviewed_ilt_target_0042f910
 * Signature and identifiers may be inferred. Body: 00403021-00403025
 * Decompiler message: 
 */

void reviewed_ilt_target_0042f910(undefined1 param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  
  DAT_00526204 = DAT_00526204 + 1;
  if (0xffeff < DAT_005261f4 + 1U) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  *(undefined1 *)(DAT_005261ec + DAT_005261f4) = param_1;
  DAT_005261f4 = DAT_005261f4 + 1;
  if (0xffeff < DAT_005261f4 + param_3) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  puVar2 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
  for (uVar1 = param_3 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
    puVar2 = puVar2 + 1;
  }
  for (uVar1 = param_3 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(undefined1 *)puVar2 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    puVar2 = (undefined4 *)((int)puVar2 + 1);
  }
  DAT_005261f4 = DAT_005261f4 + param_3;
  return;
}

