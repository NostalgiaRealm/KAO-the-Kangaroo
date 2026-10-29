/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454638 FUN_00454638
 * Signature and identifiers may be inferred. Body: 00454638-004546c7
 * Decompiler message: 
 */

void FUN_00454638(int param_1,WPARAM param_2)

{
  HWND hWnd;
  LRESULT LVar1;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  undefined4 *lParam;
  undefined4 **ppuVar2;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  WPARAM local_30;
  undefined1 local_2c;
  byte *local_28;
  undefined4 *local_24;
  undefined4 local_20 [7];
  
  puStack_3c = &stack0xfffffffc;
  local_24 = (undefined4 *)0x0;
  local_28 = (byte *)0x0;
  puStack_40 = &LAB_004546c8;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_20[0] = 8;
  lParam = local_20;
  Msg = 0x1305;
  wParam = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar1 == 0) {
    ppuVar2 = &local_24;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cc40,(int *)&local_28);
    local_2c = 0;
    local_30 = param_2;
    FUN_00408e40(local_28,&local_30,0,(int *)ppuVar2);
    FUN_00454400(local_24);
  }
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004546cf;
  puStack_40 = (undefined1 *)0x4546c7;
  FUN_00403b0c((int *)&local_28,2);
  return;
}

