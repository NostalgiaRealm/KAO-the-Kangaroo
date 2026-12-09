/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454524 reviewed_launcher_00454524
 * Signature and identifiers may be inferred. Body: 00454524-0045460b
 * Decompiler message: 
 */

void reviewed_launcher_00454524(int param_1,WPARAM param_2,int *param_3)

{
  uint uVar1;
  HWND hWnd;
  LRESULT LVar2;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  uint *lParam;
  undefined4 **ppuVar3;
  undefined4 uStack_1048;
  undefined1 *puStack_1044;
  undefined1 *puStack_1040;
  WPARAM WStack_1030;
  undefined1 uStack_102c;
  byte *pbStack_1028;
  undefined4 *puStack_1024;
  char acStack_1020 [28];
  int iStack_1004;
  uint auStack_20 [3];
  char *pcStack_14;
  undefined4 uStack_10;
  
  puStack_1040 = &stack0xfffffffc;
  puStack_1024 = (undefined4 *)0x0;
  pbStack_1028 = (byte *)0x0;
  puStack_1044 = &LAB_0045460c;
  uStack_1048 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1048;
  iStack_1004 = param_1;
  uVar1 = FUN_0042c89c(*(int *)(param_1 + 0xc));
  auStack_20[0] = *(uint *)(&DAT_0047bbbc + (uVar1 & 0x7f) * 4) | 1;
  pcStack_14 = acStack_1020;
  uStack_10 = 0x1000;
  lParam = auStack_20;
  Msg = 0x1305;
  wParam = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar2 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar2 == 0) {
    ppuVar3 = &puStack_1024;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cc18,(int *)&pbStack_1028);
    uStack_102c = 0;
    WStack_1030 = param_2;
    FUN_00408e40(pbStack_1028,&WStack_1030,0,(int *)ppuVar3);
    FUN_00454400(puStack_1024);
  }
  FUN_00403d18(param_3,acStack_1020,0x1000);
  *in_FS_OFFSET = uStack_1048;
  puStack_1040 = &LAB_00454613;
  puStack_1044 = (undefined1 *)0x45460b;
  FUN_00403b0c((int *)&pbStack_1028,2);
  return;
}

