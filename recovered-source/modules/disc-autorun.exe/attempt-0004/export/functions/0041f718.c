/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f718 FUN_0041f718
 * Signature and identifiers may be inferred. Body: 0041f718-0041f74c
 * Decompiler message: 
 */

void FUN_0041f718(int param_1,uint param_2)

{
  *(undefined1 *)(param_1 + 0x1e) = 0;
  if ((param_2 & 1) != 0) {
    *(byte *)(param_1 + 0x1e) = *(byte *)(param_1 + 0x1e) | 2;
  }
  if ((param_2 & 0x100) != 0) {
    *(byte *)(param_1 + 0x1e) = *(byte *)(param_1 + 0x1e) | 1;
  }
  if ((param_2 & 0x8000) != 0) {
    *(byte *)(param_1 + 0x1e) = *(byte *)(param_1 + 0x1e) | 4;
  }
  return;
}

