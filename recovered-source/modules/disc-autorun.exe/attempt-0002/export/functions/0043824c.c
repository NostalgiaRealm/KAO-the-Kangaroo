/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043824c FUN_0043824c
 * Signature and identifiers may be inferred. Body: 0043824c-0043826c
 * Decompiler message: 
 */

int FUN_0043824c(int *param_1)

{
  bool bVar1;
  HIMAGELIST himl;
  int iVar2;
  
  bVar1 = FUN_00437d5c((int)param_1);
  if (bVar1) {
    himl = (HIMAGELIST)FUN_00437f30(param_1);
    iVar2 = ImageList_GetImageCount(himl);
    return iVar2;
  }
  return 0;
}

