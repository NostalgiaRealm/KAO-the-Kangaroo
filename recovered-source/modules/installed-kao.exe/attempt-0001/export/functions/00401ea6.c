/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ea6 thunk_FUN_0040b1f0
 * Signature and identifiers may be inferred. Body: 00401ea6-00401eaa
 * Decompiler message: 
 */

void thunk_FUN_0040b1f0(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x2ac) != 0) {
    *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + 1;
  }
  if (*(int *)(param_1 + 0x58) == 0) {
    uVar1 = thunk_FUN_0049e5c0(s_engine_appear_004cd680,1,param_1 + 8,0x44000000,0x44800000,0,0);
    thunk_FUN_0049e620(uVar1);
  }
  if ((*(uint *)(param_1 + 0x58) < 100) && (*(float *)(param_1 + 0x20) < 1.0)) {
    *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) + 0.01;
  }
  if (*(uint *)(param_1 + 0x58) == 0) {
    *(uint *)(param_1 + 0x140) = *(uint *)(param_1 + 0x140) | 1;
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x58) = 100;
    *(undefined4 *)(param_1 + 0x44) = 0;
    *(undefined4 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x2c0) = 1;
    *(undefined4 *)(param_1 + 0x20) = 0x3f800000;
    thunk_FUN_00409560(8,param_1);
    if (*(int *)(param_1 + 0x174) != -1) {
      thunk_FUN_0043cac0(*(undefined4 *)(param_1 + 4));
    }
    thunk_FUN_0043d170(*(undefined4 *)(param_1 + 4),1);
  }
  return;
}

