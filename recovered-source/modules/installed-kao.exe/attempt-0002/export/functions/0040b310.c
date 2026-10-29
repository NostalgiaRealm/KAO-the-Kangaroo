/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040b310 reviewed_ilt_target_0040b310
 * Signature and identifiers may be inferred. Body: 0040b310-0040b3d3
 * Decompiler message: 
 */

void reviewed_ilt_target_0040b310(int param_1)

{
  undefined4 uVar1;
  
  *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) - 0.05;
  thunk_FUN_0043d170(*(undefined4 *)(param_1 + 4),0);
  if (*(float *)(param_1 + 0x20) <= 0.0) {
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined1 *)(param_1 + 0x60) = 0xff;
    *(uint *)(param_1 + 0x140) = *(uint *)(param_1 + 0x140) & 0xfffffffe;
    *(undefined4 *)(param_1 + 0x144) = 0;
    if (DAT_004d2d48 == 1) {
      uVar1 = __ftol();
      *(undefined4 *)(param_1 + 0x58) = uVar1;
      return;
    }
    if (DAT_004d2d48 == 2) {
      uVar1 = __ftol();
      *(undefined4 *)(param_1 + 0x58) = uVar1;
      return;
    }
    uVar1 = __ftol();
    *(undefined4 *)(param_1 + 0x58) = uVar1;
  }
  return;
}

