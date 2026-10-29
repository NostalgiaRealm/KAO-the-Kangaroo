/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00469e00 FUN_00469e00
 * Signature and identifiers may be inferred. Body: 00469e00-00469e99
 * Decompiler message: 
 */

void FUN_00469e00(int param_1)

{
  float local_c;
  float local_8;
  float local_4;
  
  local_c = (*(float *)(DAT_00565aac + 4) + *(float *)(DAT_00565aac + 0x10)) * 0.5;
  local_8 = (*(float *)(DAT_00565aac + 8) + *(float *)(DAT_00565aac + 0x14)) * 0.5;
  local_4 = (*(float *)(DAT_00565aac + 0xc) + *(float *)(DAT_00565aac + 0x18)) * 0.5;
  if (DAT_00578db0 != 0) {
    thunk_FUN_0049ea50(DAT_004daae0,&local_c,0x43800000,0x44800000,1);
    return;
  }
  if (param_1 != 0) {
    DAT_004daae0 = thunk_FUN_0049e620(DAT_00578db4,&local_c,0x43800000,0x44800000,&DAT_00578db0,1);
  }
  return;
}

