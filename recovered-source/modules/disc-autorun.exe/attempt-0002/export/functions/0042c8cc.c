/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c8cc FUN_0042c8cc
 * Signature and identifiers may be inferred. Body: 0042c8cc-0042c8e5
 * Decompiler message: 
 */

undefined4 FUN_0042c8cc(int param_1)

{
  int iVar1;
  
  if ((PTR_DAT_0047cde8[9] != '\0') &&
     (iVar1 = CONCAT31((int3)((uint)param_1 >> 8),*(undefined1 *)(param_1 + 0x4f)) + -1,
     (byte)iVar1 < 2)) {
    return CONCAT31((int3)((uint)iVar1 >> 8),1);
  }
  return 0;
}

