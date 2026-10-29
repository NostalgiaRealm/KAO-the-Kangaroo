/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100056e4 FUN_100056e4
 * Signature and identifiers may be inferred. Body: 100056e4-100057df
 * Decompiler message: 
 */

HBITMAP __cdecl FUN_100056e4(HGLOBAL param_1,HPALETTE param_2,ushort param_3)

{
  ushort uVar1;
  HBITMAP pHVar2;
  BITMAPINFO *pbmih;
  HDC hdc;
  uint uVar3;
  BITMAPINFO *pbmi;
  HPALETTE local_14;
  
  uVar1 = param_3;
  _param_3 = (uint)param_3;
  if (param_1 == (HGLOBAL)0x0) {
    pHVar2 = (HBITMAP)0x0;
  }
  else {
    if (uVar1 == 0) {
      _param_3 = 0;
    }
    pbmih = GlobalLock(param_1);
    if (pbmih == (BITMAPINFO *)0x0) {
      pHVar2 = (HBITMAP)0x0;
    }
    else {
      hdc = GetDC((HWND)0x0);
      if (param_2 != (HPALETTE)0x0) {
        local_14 = SelectPalette(hdc,param_2,0);
        RealizePalette(hdc);
      }
      pbmi = pbmih;
      uVar3 = FUN_100053b9((int *)pbmih);
      pHVar2 = CreateDIBitmap(hdc,&pbmih->bmiHeader,4,
                              (void *)((int)&(((BITMAPINFO *)(pbmih->bmiColors + -10))->bmiHeader).
                                             biSize + (uVar3 & 0xffff) + (pbmih->bmiHeader).biSize),
                              pbmi,_param_3);
      if ((param_2 != (HPALETTE)0x0) && (local_14 != (HPALETTE)0x0)) {
        SelectPalette(hdc,local_14,0);
      }
      ReleaseDC((HWND)0x0,hdc);
      GlobalUnlock(param_1);
    }
  }
  return pHVar2;
}

