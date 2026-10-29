/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403170 thunk_FUN_004202d0
 * Signature and identifiers may be inferred. Body: 00403170-00403174
 * Decompiler message: 
 */

void thunk_FUN_004202d0(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x24c) + 1;
  *(int *)(param_1 + 0x24c) = iVar1;
  if ((*(float *)(param_1 + 0xc) < 292.0) && (128.0 / *(float *)(param_1 + 0xd4) < (float)iVar1)) {
    *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xd4) * 0.5 + *(float *)(param_1 + 0xc);
  }
  if (292.0 <= *(float *)(param_1 + 0xc)) {
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
    *(undefined4 *)(param_1 + 0x228) = 0;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x24c) = 0;
    if ((DAT_004d2d48 != 1) && (DAT_004d2d48 != 2)) {
      if (DAT_004d2d48 != 4) {
        *(undefined4 *)(param_1 + 0x118) = 100;
        return;
      }
      *(undefined4 *)(param_1 + 0x118) = 0x19;
      return;
    }
    *(undefined4 *)(param_1 + 0x118) = 0x14;
  }
  return;
}

