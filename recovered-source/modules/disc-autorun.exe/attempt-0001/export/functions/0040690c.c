/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040690c USER32.DLL::DeferWindowPos
 * Signature and identifiers may be inferred. Body: 0040690c-00406911
 * Decompiler message: 
 */

HDWP __stdcall
DeferWindowPos(HDWP hWinPosInfo,HWND hWnd,HWND hWndInsertAfter,int x,int y,int cx,int cy,UINT uFlags
              )

{
  HDWP pvVar1;
  
                    /* WARNING: Could not recover jumptable at 0x0040690c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pvVar1 = DeferWindowPos(hWinPosInfo,hWnd,hWndInsertAfter,x,y,cx,cy,uFlags);
  return pvVar1;
}

