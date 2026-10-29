/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004546d8 FUN_004546d8
 * Signature and identifiers may be inferred. Body: 004546d8-004547a9
 * Decompiler message: 
 */

void FUN_004546d8(int param_1,WPARAM param_2,undefined *param_3)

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
  undefined *local_38;
  undefined1 local_34;
  WPARAM local_30;
  undefined1 local_2c;
  byte *local_28;
  undefined4 *local_24;
  uint local_20 [3];
  undefined *local_14;
  undefined4 local_c;
  
  puStack_48 = &stack0xfffffffc;
  local_24 = (undefined4 *)0x0;
  local_28 = (byte *)0x0;
  puStack_4c = &LAB_004547aa;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  uVar1 = FUN_0042c89c(*(int *)(param_1 + 0xc));
  local_20[0] = *(uint *)(&DAT_0047bbc4 + (uVar1 & 0x7f) * 4) | 3;
  local_14 = FUN_00403f2c(param_3);
  local_c = (**(code **)(**(int **)(param_1 + 0xc) + 0xbc))(*(int **)(param_1 + 0xc),param_2);
  lParam = local_20;
  Msg = 0x1306;
  wParam = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar2 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar2 == 0) {
    ppuVar3 = &local_24;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cd10,(int *)&local_28);
    local_34 = 0xb;
    local_2c = 0;
    local_38 = param_3;
    local_30 = param_2;
    FUN_00408e40(local_28,&local_38,1,(int *)ppuVar3);
    FUN_00454400(local_24);
  }
  FUN_0045519c(*(int **)(param_1 + 0xc));
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_004547b1;
  puStack_4c = (undefined1 *)0x4547a9;
  FUN_00403b0c((int *)&local_28,2);
  return;
}

