/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425670 reviewed_launcher_00425670
 * Signature and identifiers may be inferred. Body: 00425670-004256d5
 * Decompiler message: 
 */

void reviewed_launcher_00425670(int param_1,WPARAM param_2)

{
  HWND hWnd;
  LRESULT LVar1;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *pbStack_8;
  
  puStack_18 = &stack0xfffffffc;
  pbStack_8 = (byte *)0x0;
  puStack_1c = &LAB_004256d6;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  lParam = 0;
  Msg = 0x150;
  wParam = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,wParam,lParam);
  if (LVar1 == -1) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047ccf8,(int *)&pbStack_8);
    FUN_004103a4(param_1,pbStack_8,param_2);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_004256dd;
  puStack_1c = (undefined1 *)0x4256d5;
  FUN_00403ae8((int *)&pbStack_8);
  return;
}

