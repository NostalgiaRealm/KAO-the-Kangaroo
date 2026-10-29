/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044606c reviewed_launcher_0044606c
 * Signature and identifiers may be inferred. Body: 0044606c-004460e4
 * Decompiler message: 
 */

void reviewed_launcher_0044606c(int *param_1,int param_2)

{
  HWND pHVar1;
  BOOL BVar2;
  HDC hDC;
  HICON hIcon;
  tagPAINTSTRUCT *ptVar3;
  tagPAINTSTRUCT tStack_48;
  
  ptVar3 = &tStack_48;
  pHVar1 = (HWND)FUN_00432394(param_1);
  BVar2 = IsIconic(pHVar1);
  if (BVar2 == 0) {
    *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) | 0x100;
    FUN_004303c4(param_1,param_2);
    *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) & 0xfeff;
  }
  else {
    pHVar1 = (HWND)FUN_00432394(param_1);
    hDC = BeginPaint(pHVar1,ptVar3);
    ptVar3 = &tStack_48;
    hIcon = (HICON)FUN_00445eec((int)param_1);
    DrawIcon(hDC,0,0,hIcon);
    pHVar1 = (HWND)FUN_00432394(param_1);
    EndPaint(pHVar1,ptVar3);
  }
  return;
}

