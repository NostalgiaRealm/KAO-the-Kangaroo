/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433cf4 FUN_00433cf4
 * Signature and identifiers may be inferred. Body: 00433cf4-00433d38
 * Decompiler message: 
 */

bool FUN_00433cf4(int param_1)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = FUN_00437d5c(param_1);
  if ((bVar1) && (*(char *)(param_1 + 0x62) != '\0')) {
    iVar2 = FUN_00433c5c(param_1);
    ImageList_EndDrag();
    bVar1 = iVar2 != 0;
    *(undefined1 *)(param_1 + 0x62) = 0;
    FUN_00433b54(param_1,-1);
    ShowCursor(-1);
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

