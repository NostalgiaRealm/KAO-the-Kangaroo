/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a324 reviewed_launcher_0045a324
 * Signature and identifiers may be inferred. Body: 0045a324-0045a389
 * Decompiler message: 
 */

HPALETTE reviewed_launcher_0045a324(int param_1)

{
  HPALETTE pHVar1;
  HDC hdc;
  int iVar2;
  int iVar3;
  HPALETTE pHVar4;
  
  pHVar4 = (HPALETTE)0x0;
  if (*(int **)(param_1 + 0x24) == (int *)0x0) {
    pHVar1 = *(HPALETTE *)(param_1 + 0x30);
    if ((pHVar1 == (HPALETTE)0x0) && (pHVar1 = pHVar4, *(char *)(param_1 + 0x36) == '\0')) {
      hdc = GetDC((HWND)0x0);
      iVar2 = GetDeviceCaps(hdc,0xc);
      iVar3 = GetDeviceCaps(hdc,0xe);
      if (iVar2 * iVar3 < 9) {
        pHVar4 = CreateHalftonePalette(hdc);
        *(HPALETTE *)(param_1 + 0x30) = pHVar4;
      }
      ReleaseDC((HWND)0x0,hdc);
      pHVar1 = pHVar4;
    }
  }
  else {
    pHVar1 = (HPALETTE)(**(code **)(**(int **)(param_1 + 0x24) + 0x24))();
  }
  return pHVar1;
}

