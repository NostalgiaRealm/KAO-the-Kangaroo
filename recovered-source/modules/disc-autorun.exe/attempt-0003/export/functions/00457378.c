/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457378 FUN_00457378
 * Signature and identifiers may be inferred. Body: 00457378-004573da
 * Decompiler message: 
 */

void FUN_00457378(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  HWND hWnd;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  UINT Msg;
  WPARAM wParam;
  
  FUN_00432370(*(int **)(param_1 + 4));
  bVar1 = FUN_00432690(*(int *)(param_1 + 4));
  if (bVar1) {
    cVar2 = FUN_00403020(*(int **)(param_1 + 4),extraout_EDX,extraout_ECX);
    if (cVar2 != '\0') {
      if (*(short *)(param_2 + 0x18) == 1) {
        *(undefined2 *)(param_2 + 0x18) = 2;
      }
      else if (*(short *)(param_2 + 0x18) == 2) {
        *(undefined2 *)(param_2 + 0x18) = 1;
      }
    }
    wParam = 0;
    Msg = 0x447;
    hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 4));
    SendMessageA(hWnd,Msg,wParam,param_2);
  }
  return;
}

