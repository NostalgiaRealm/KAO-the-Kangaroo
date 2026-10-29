/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445034 FUN_00445034
 * Signature and identifiers may be inferred. Body: 00445034-00445072
 * Decompiler message: 
 */

void FUN_00445034(int *param_1,byte param_2)

{
  HWND hWnd;
  int nCmdShow;
  
  if (((param_2 != *(byte *)((int)param_1 + 0x213)) &&
      (*(byte *)((int)param_1 + 0x213) = param_2, (*(byte *)(param_1 + 8) & 0x10) == 0)) &&
     ((char)param_1[0x5a] != '\0')) {
    nCmdShow = *(int *)(&DAT_0047b9b0 + (uint)param_2 * 4);
    hWnd = (HWND)FUN_00432394(param_1);
    ShowWindow(hWnd,nCmdShow);
  }
  return;
}

