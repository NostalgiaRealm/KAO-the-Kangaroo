/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433624 reviewed_launcher_00433624
 * Signature and identifiers may be inferred. Body: 00433624-00433696
 * Decompiler message: 
 */

void reviewed_launcher_00433624(int *param_1)

{
  HWND pHVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  HDC hDC;
  tagRECT tStack_1c;
  HDC pHStack_c;
  int *piStack_8;
  
  piStack_8 = param_1;
  pHVar1 = (HWND)FUN_00432394(param_1);
  pHStack_c = GetWindowDC(pHVar1);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffd8;
  FUN_0040ede8(0,0,piStack_8[0xe],&tStack_1c.left,piStack_8[0xf]);
  DrawEdge(pHStack_c,&tStack_1c,1,0xf);
  *in_FS_OFFSET = uVar2;
  hDC = pHStack_c;
  pHVar1 = (HWND)FUN_00432394(piStack_8);
  ReleaseDC(pHVar1,hDC);
  return;
}

