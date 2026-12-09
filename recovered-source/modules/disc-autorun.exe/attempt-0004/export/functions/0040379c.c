/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040379c FUN_0040379c
 * Signature and identifiers may be inferred. Body: 0040379c-004037b9
 * Decompiler message: 
 */

void FUN_0040379c(void)

{
  int iVar1;
  int unaff_EBP;
  int *in_FS_OFFSET;
  
  DAT_0047d4a4 = (int *)(unaff_EBP + -0xc);
  iVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)DAT_0047d4a4;
  *DAT_0047d4a4 = iVar1;
  *(undefined1 **)(unaff_EBP + -8) = &LAB_00403700;
  *(int *)(unaff_EBP + -4) = unaff_EBP;
  return;
}

