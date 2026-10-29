/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438568 FUN_00438568
 * Signature and identifiers may be inferred. Body: 00438568-0043858e
 * Decompiler message: 
 */

int FUN_00438568(int *param_1)

{
  bool bVar1;
  HIMAGELIST himl;
  COLORREF CVar2;
  int iVar3;
  
  bVar1 = FUN_00437d5c((int)param_1);
  if (bVar1) {
    himl = (HIMAGELIST)FUN_00437f30(param_1);
    CVar2 = ImageList_GetBkColor(himl);
    iVar3 = FUN_00437b78(CVar2);
    return iVar3;
  }
  return param_1[0xe];
}

