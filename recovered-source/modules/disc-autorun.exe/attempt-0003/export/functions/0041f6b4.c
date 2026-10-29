/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f6b4 FUN_0041f6b4
 * Signature and identifiers may be inferred. Body: 0041f6b4-0041f6e6
 * Decompiler message: 
 */

void FUN_0041f6b4(int param_1)

{
  FUN_0041f5bc(param_1,'\x01');
  EndPage(*(HDC *)(param_1 + 0x20));
  if (*(char *)(param_1 + 0x1d) == '\0') {
    EndDoc(*(HDC *)(param_1 + 0x20));
  }
  *(undefined1 *)(param_1 + 0x1c) = 0;
  *(undefined1 *)(param_1 + 0x1d) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

