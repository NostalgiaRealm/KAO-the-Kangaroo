/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004180c0 FUN_004180c0
 * Signature and identifiers may be inferred. Body: 004180c0-004180ef
 * Decompiler message: 
 */

void FUN_004180c0(int param_1)

{
  HGDIOBJ h;
  
  h = (HGDIOBJ)FUN_004173bc(*(int *)(param_1 + 0x10));
  SelectObject(*(HDC *)(param_1 + 4),h);
  SetROP2(*(HDC *)(param_1 + 4),
          (uint)*(ushort *)(&DAT_0047b59c + (uint)*(byte *)(*(int *)(param_1 + 0x10) + 0x18) * 2));
  return;
}

