/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402888 thunk_FUN_004379e0
 * Signature and identifiers may be inferred. Body: 00402888-0040288c
 * Decompiler message: 
 */

void thunk_FUN_004379e0(undefined4 *param_1,uint param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  
  if (DAT_005261f0 < DAT_005261f4 + param_2) {
    thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
  }
  puVar2 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
  for (uVar1 = param_2 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
    *param_1 = *puVar2;
    puVar2 = puVar2 + 1;
    param_1 = param_1 + 1;
  }
  for (uVar1 = param_2 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(undefined1 *)param_1 = *(undefined1 *)puVar2;
    puVar2 = (undefined4 *)((int)puVar2 + 1);
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  DAT_005261f4 = DAT_005261f4 + param_2;
  return;
}

