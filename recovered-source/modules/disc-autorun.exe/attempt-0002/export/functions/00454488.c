/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454488 FUN_00454488
 * Signature and identifiers may be inferred. Body: 00454488-00454513
 * Decompiler message: 
 */

void FUN_00454488(int param_1,WPARAM param_2)

{
  HWND hWnd;
  LRESULT LVar1;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 **ppuVar2;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  WPARAM local_14;
  undefined1 local_10;
  byte *local_c;
  undefined4 *local_8;
  
  puStack_20 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  local_c = (byte *)0x0;
  puStack_24 = &LAB_00454514;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  lParam = 0;
  Msg = 0x1308;
  wParam = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,wParam,lParam);
  if (LVar1 == 0) {
    ppuVar2 = &local_8;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cc68,(int *)&local_c);
    local_10 = 0;
    local_14 = param_2;
    FUN_00408e40(local_c,&local_14,0,(int *)ppuVar2);
    FUN_00454400(local_8);
  }
  FUN_0045519c(*(int **)(param_1 + 0xc));
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0045451b;
  puStack_24 = (undefined1 *)0x454513;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

