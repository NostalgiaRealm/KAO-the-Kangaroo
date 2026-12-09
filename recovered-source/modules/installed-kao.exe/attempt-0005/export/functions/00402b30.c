/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b30 thunk_FUN_00420200
 * Signature and identifiers may be inferred. Body: 00402b30-00402b34
 * Decompiler message: 
 */

void thunk_FUN_00420200(int param_1)

{
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if (*(int *)(param_1 + 0x38) - 1U <= *(uint *)(param_1 + 0x34)) {
    if (*(int *)(param_1 + 0x228) != 3) {
      fStack_c = 0.0;
      fStack_8 = 0.0;
      fStack_4 = -64.0;
      thunk_FUN_00466840(&fStack_c,&fStack_c,
                         CONCAT22((short)(*(uint *)(param_1 + 0x34) >> 0x10),
                                  *(short *)(param_1 + 0x18) + 0x1000) << 3);
      *(float *)(param_1 + 8) = fStack_c + *(float *)(param_1 + 8);
      *(float *)(param_1 + 0xc) = fStack_8 + *(float *)(param_1 + 0xc);
      *(float *)(param_1 + 0x10) = fStack_4 + *(float *)(param_1 + 0x10);
    }
    *(undefined1 *)(param_1 + 0x60) = 0x29;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x94);
    *(undefined4 *)(param_1 + 0x228) = 4;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x24c) = 0;
  }
  return;
}

