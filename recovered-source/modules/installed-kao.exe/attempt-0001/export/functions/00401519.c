/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401519 thunk_FUN_00431540
 * Signature and identifiers may be inferred. Body: 00401519-0040151d
 * Decompiler message: 
 */

void thunk_FUN_00431540(undefined4 *param_1,uint param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  
  if (0xffeff < DAT_005261f4 + param_2) {
    thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
  }
  puVar2 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
  for (uVar1 = param_2 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
    *puVar2 = *param_1;
    param_1 = param_1 + 1;
    puVar2 = puVar2 + 1;
  }
  for (uVar1 = param_2 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(undefined1 *)puVar2 = *(undefined1 *)param_1;
    param_1 = (undefined4 *)((int)param_1 + 1);
    puVar2 = (undefined4 *)((int)puVar2 + 1);
  }
  DAT_005261f4 = DAT_005261f4 + param_2;
  return;
}

