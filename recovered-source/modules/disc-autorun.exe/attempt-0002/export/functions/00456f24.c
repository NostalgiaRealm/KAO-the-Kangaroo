/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456f24 FUN_00456f24
 * Signature and identifiers may be inferred. Body: 00456f24-00456f6d
 * Decompiler message: 
 */

byte FUN_00456f24(int param_1)

{
  byte bVar1;
  undefined4 auStack_44 [2];
  uint local_3c;
  
  FUN_00456d68(param_1,auStack_44);
  bVar1 = (local_3c & 1) != 0;
  if ((local_3c & 2) != 0) {
    bVar1 = bVar1 | 2;
  }
  if ((local_3c & 4) != 0) {
    bVar1 = bVar1 | 4;
  }
  if ((local_3c & 8) != 0) {
    bVar1 = bVar1 | 8;
  }
  return bVar1;
}

