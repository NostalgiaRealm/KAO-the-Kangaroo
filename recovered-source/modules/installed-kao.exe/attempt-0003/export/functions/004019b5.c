/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004019b5 thunk_FUN_00469e00
 * Signature and identifiers may be inferred. Body: 004019b5-004019b9
 * Decompiler message: 
 */

void thunk_FUN_00469e00(int param_1)

{
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fStack_c = (*(float *)(DAT_00565aac + 4) + *(float *)(DAT_00565aac + 0x10)) * 0.5;
  fStack_8 = (*(float *)(DAT_00565aac + 8) + *(float *)(DAT_00565aac + 0x14)) * 0.5;
  fStack_4 = (*(float *)(DAT_00565aac + 0xc) + *(float *)(DAT_00565aac + 0x18)) * 0.5;
  if (DAT_00578db0 != 0) {
    thunk_FUN_0049ea50(DAT_004daae0,&fStack_c,0x43800000,0x44800000,1);
    return;
  }
  if (param_1 != 0) {
    DAT_004daae0 = thunk_FUN_0049e620(DAT_00578db4,&fStack_c,0x43800000,0x44800000,&DAT_00578db0,1);
  }
  return;
}

