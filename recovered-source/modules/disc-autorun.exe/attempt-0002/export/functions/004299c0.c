/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004299c0 FUN_004299c0
 * Signature and identifiers may be inferred. Body: 004299c0-004299d7
 * Decompiler message: 
 */

HWND FUN_004299c0(void)

{
  HWND hWnd;
  
  hWnd = FUN_00441c9c();
  SetCapture(hWnd);
  return hWnd;
}

