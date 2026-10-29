/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454858 reviewed_launcher_00454858
 * Signature and identifiers may be inferred. Body: 00454858-00454929
 * Decompiler message: 
 */

void reviewed_launcher_00454858(int param_1,WPARAM param_2,undefined *param_3)

{
  uint uVar1;
  HWND hWnd;
  LRESULT LVar2;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  uint *lParam;
  undefined4 **ppuVar3;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined *puStack_38;
  undefined1 uStack_34;
  WPARAM WStack_30;
  undefined1 uStack_2c;
  byte *pbStack_28;
  undefined4 *puStack_24;
  uint auStack_20 [3];
  undefined *puStack_14;
  undefined4 uStack_c;
  
  puStack_48 = &stack0xfffffffc;
  puStack_24 = (undefined4 *)0x0;
  pbStack_28 = (byte *)0x0;
  puStack_4c = &LAB_0045492a;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  uVar1 = FUN_0042c89c(*(int *)(param_1 + 0xc));
  auStack_20[0] = *(uint *)(&DAT_0047bbcc + (uVar1 & 0x7f) * 4) | 3;
  puStack_14 = FUN_00403f2c(param_3);
  uStack_c = (**(code **)(**(int **)(param_1 + 0xc) + 0xbc))(*(int **)(param_1 + 0xc),param_2);
  lParam = auStack_20;
  Msg = 0x1307;
  wParam = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar2 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar2 < 0) {
    ppuVar3 = &puStack_24;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cd10,(int *)&pbStack_28);
    uStack_34 = 0xb;
    uStack_2c = 0;
    puStack_38 = param_3;
    WStack_30 = param_2;
    FUN_00408e40(pbStack_28,&puStack_38,1,(int *)ppuVar3);
    FUN_00454400(puStack_24);
  }
  FUN_0045519c(*(int **)(param_1 + 0xc));
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_00454931;
  puStack_4c = (undefined1 *)0x454929;
  FUN_00403b0c((int *)&pbStack_28,2);
  return;
}

