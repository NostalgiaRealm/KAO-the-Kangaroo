/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005c52 FUN_10005c52
 * Signature and identifiers may be inferred. Body: 10005c52-10005d0c;10005d12-10005d2f
 * Decompiler message: 
 */

LRESULT FUN_10005c52(HWND param_1,UINT param_2,WPARAM param_3,LPARAM param_4)

{
  HDC hdc;
  HDC hdc_00;
  tagRECT local_58;
  tagPAINTSTRUCT local_48;
  LRESULT local_8;
  
  local_8 = 0;
  if (param_2 == 0xf) {
    GetClientRect(param_1,&local_58);
    hdc = BeginPaint(param_1,&local_48);
    hdc_00 = CreateCompatibleDC(hdc);
    SelectObject(hdc_00,DAT_1001593c);
    BitBlt(hdc,0,0,local_58.right - local_58.left,local_58.bottom - local_58.top,hdc_00,0,0,0xcc0020
          );
    DeleteDC(hdc_00);
    EndPaint(param_1,&local_48);
  }
  else {
    local_8 = DefWindowProcA(param_1,param_2,param_3,param_4);
  }
  return local_8;
}

