/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004037bc FUN_004037bc
 * Signature and identifiers may be inferred. Body: 004037bc-004037e0
 * Decompiler message: 
 */

void FUN_004037bc(void)

{
  int *piVar1;
  int *in_FS_OFFSET;
  
  piVar1 = (int *)*in_FS_OFFSET;
  if (DAT_0047d4a4 == piVar1) {
    *in_FS_OFFSET = *DAT_0047d4a4;
    return;
  }
  while( true ) {
    if (piVar1 == (int *)0xffffffff) {
      return;
    }
    if ((int *)*piVar1 == DAT_0047d4a4) break;
    piVar1 = (int *)*piVar1;
  }
  *piVar1 = *DAT_0047d4a4;
  return;
}

