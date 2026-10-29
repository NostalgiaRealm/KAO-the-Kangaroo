/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042570c reviewed_launcher_0042570c
 * Signature and identifiers may be inferred. Body: 0042570c-0042577e
 * Decompiler message: 
 */

void reviewed_launcher_0042570c(int param_1,undefined *param_2)

{
  undefined *lParam;
  HWND hWnd;
  LRESULT LVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *puStack_8;
  
  puStack_14 = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_0042577f;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  lParam = FUN_00403f2c(param_2);
  wParam = 0;
  Msg = 0x143;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar1 < 0) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047cad4,(int *)&puStack_8);
    piVar2 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',puStack_8);
    FUN_0040359c(piVar2);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00425786;
  puStack_18 = (undefined1 *)0x42577e;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

