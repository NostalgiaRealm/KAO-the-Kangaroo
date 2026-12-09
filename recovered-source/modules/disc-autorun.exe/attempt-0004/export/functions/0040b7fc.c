/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040b7fc FUN_0040b7fc
 * Signature and identifiers may be inferred. Body: 0040b7fc-0040b866
 * Decompiler message: 
 */

void FUN_0040b7fc(void)

{
  *(undefined1 *)(DAT_0047d5fc + 3) = 1;
  (**(code **)(*DAT_0047d5fc + -8))();
  DAT_0047d5fc = (int *)0x0;
  *(undefined1 *)(DAT_0047d600 + 3) = 1;
  FUN_00402e44(DAT_0047d600);
  DAT_0047d600 = (int *)0x0;
  *(undefined4 *)PTR_DAT_0047ca18 = 0;
  *(undefined4 *)PTR_DAT_0047cb44 = 0;
  *(undefined4 *)PTR_DAT_0047caa0 = 0;
  *(undefined4 *)PTR_DAT_0047cb20 = 0;
  *(undefined4 *)PTR_DAT_0047cb4c = 0;
  *(undefined4 *)PTR_DAT_0047cc84 = 0;
  return;
}

