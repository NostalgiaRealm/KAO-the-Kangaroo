/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ba4 thunk_FUN_004ab900
 * Signature and identifiers may be inferred. Body: 00401ba4-00401ba8
 * Decompiler message: 
 */

void thunk_FUN_004ab900(int param_1)

{
  undefined4 uVar1;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if ((*(uint *)(param_1 + 0x34) & DAT_004d2d48) != 0) {
    if (*(int *)(param_1 + 0x1a4) < 0) {
      thunk_FUN_0042ec60(s_wo_PlaySound______s___no_sound__004dfd58,param_1 + 0x98);
    }
    if (*(int *)(param_1 + 0x1a8) == 0) {
      fStack_c = (*(float *)(param_1 + 4) + *(float *)(param_1 + 0x10)) * 0.5;
      fStack_8 = (*(float *)(param_1 + 8) + *(float *)(param_1 + 0x14)) * 0.5;
      fStack_4 = (*(float *)(param_1 + 0xc) + *(float *)(param_1 + 0x18)) * 0.5;
      uVar1 = thunk_FUN_0049e620(*(undefined4 *)
                                  (*(int *)(param_1 + 0x1a4) * 0x10 + 0xc + DAT_006357a4),&fStack_c,
                                 *(undefined4 *)(param_1 + 0x1ac),*(undefined4 *)(param_1 + 0x1b0),
                                 param_1 + 0x1a8,0);
      *(undefined4 *)(param_1 + 0x1a0) = uVar1;
    }
  }
  return;
}

