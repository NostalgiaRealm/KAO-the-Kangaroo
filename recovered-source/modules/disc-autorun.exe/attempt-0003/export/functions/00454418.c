/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454418 FUN_00454418
 * Signature and identifiers may be inferred. Body: 00454418-0045447b
 * Decompiler message: 
 */

void FUN_00454418(int param_1)

{
  HWND hWnd;
  LRESULT LVar1;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 *local_8;
  
  puStack_10 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_14 = &LAB_0045447c;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  lParam = 0;
  wParam = 0;
  Msg = 0x1309;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,wParam,lParam);
  if (LVar1 == 0) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047cc90,(int *)&local_8);
    FUN_00454400(local_8);
  }
  FUN_0045519c(*(int **)(param_1 + 0xc));
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00454483;
  puStack_14 = (undefined1 *)0x45447b;
  FUN_00403ae8((int *)&local_8);
  return;
}

