/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e91 thunk_FUN_0041c0e0
 * Signature and identifiers may be inferred. Body: 00402e91-00402e95
 * Decompiler message: 
 */

void thunk_FUN_0041c0e0(int param_1)

{
  if (*(int *)(param_1 + 0x38) - 1U <= *(uint *)(param_1 + 0x34)) {
    if (*(int *)(param_1 + 0x228) == 4) {
      *(undefined4 *)(param_1 + 0x58) = 300;
    }
    else {
      *(undefined4 *)(param_1 + 0x58) = *(undefined4 *)(param_1 + 0x110);
    }
    DAT_005238ac = 0;
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
    *(undefined4 *)(param_1 + 0x228) = 0;
    *(undefined4 *)(param_1 + 0x34) = 0;
    if ((DAT_004d2d48 != 1) && (DAT_004d2d48 != 2)) {
      if (DAT_004d2d48 != 4) {
        *(undefined4 *)(param_1 + 0x2dc) = 0x42a00000;
        *(undefined4 *)(param_1 + 0x118) = 100;
        return;
      }
      *(undefined4 *)(param_1 + 0x2dc) = 0x42a00000;
      *(undefined4 *)(param_1 + 0x118) = 0x19;
      return;
    }
    *(undefined4 *)(param_1 + 0x2dc) = 0x42a00000;
    *(undefined4 *)(param_1 + 0x118) = 0x14;
  }
  return;
}

