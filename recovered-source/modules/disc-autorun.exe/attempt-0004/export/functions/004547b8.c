/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004547b8 reviewed_launcher_004547b8
 * Signature and identifiers may be inferred. Body: 004547b8-00454847
 * Decompiler message: 
 */

void reviewed_launcher_004547b8(int param_1,WPARAM param_2,undefined4 param_3)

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
  WPARAM WStack_30;
  undefined1 uStack_2c;
  byte *pbStack_28;
  undefined4 *puStack_24;
  undefined4 auStack_20 [6];
  undefined4 uStack_8;
  
  puStack_3c = &stack0xfffffffc;
  puStack_24 = (undefined4 *)0x0;
  pbStack_28 = (byte *)0x0;
  puStack_40 = &LAB_00454848;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  auStack_20[0] = 8;
  lParam = auStack_20;
  Msg = 0x1306;
  wParam = param_2;
  uStack_8 = param_3;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar1 == 0) {
    ppuVar2 = &puStack_24;
    FUN_0040545c((undefined4 *)PTR_PTR_0047ca34,(int *)&pbStack_28);
    uStack_2c = 0;
    WStack_30 = param_2;
    FUN_00408e40(pbStack_28,&WStack_30,0,(int *)ppuVar2);
    FUN_00454400(puStack_24);
  }
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0045484f;
  puStack_40 = (undefined1 *)0x454847;
  FUN_00403b0c((int *)&pbStack_28,2);
  return;
}

