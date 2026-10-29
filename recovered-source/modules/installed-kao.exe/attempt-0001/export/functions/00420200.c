/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00420200 FUN_00420200
 * Signature and identifiers may be inferred. Body: 00420200-0042029b
 * Decompiler message: 
 */

void FUN_00420200(int param_1)

{
  float local_c;
  float local_8;
  float local_4;
  
  if (*(int *)(param_1 + 0x38) - 1U <= *(uint *)(param_1 + 0x34)) {
    if (*(int *)(param_1 + 0x228) != 3) {
      local_c = 0.0;
      local_8 = 0.0;
      local_4 = -64.0;
      thunk_FUN_00466840(&local_c,&local_c,
                         CONCAT22((short)(*(uint *)(param_1 + 0x34) >> 0x10),
                                  *(short *)(param_1 + 0x18) + 0x1000) << 3);
      *(float *)(param_1 + 8) = local_c + *(float *)(param_1 + 8);
      *(float *)(param_1 + 0xc) = local_8 + *(float *)(param_1 + 0xc);
      *(float *)(param_1 + 0x10) = local_4 + *(float *)(param_1 + 0x10);
    }
    *(undefined1 *)(param_1 + 0x60) = 0x29;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x94);
    *(undefined4 *)(param_1 + 0x228) = 4;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x24c) = 0;
  }
  return;
}

