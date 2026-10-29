/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433844 FUN_00433844
 * Signature and identifiers may be inferred. Body: 00433844-00433950
 * Decompiler message: 
 */

void FUN_00433844(int *param_1,int *param_2,uint *param_3)

{
  HWND hWnd;
  int iVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  UINT uFlags;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18 [4];
  int *local_8;
  
  puStack_28 = &stack0xfffffffc;
  piVar2 = local_18;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar2 = *param_2;
    param_2 = param_2 + 1;
    piVar2 = piVar2 + 1;
  }
  *(undefined1 *)(param_1 + 0x7e) = 1;
  puStack_2c = &LAB_00433951;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_1;
  FUN_0042c2ec((int)param_1,param_3);
  local_18[3] = local_18[3] + 4;
  FUN_0042d304((int)local_8,local_18);
  iVar1 = FUN_004481ac();
  if (iVar1 < local_8[0xf] + local_18[1]) {
    local_18[1] = FUN_004481ac();
    local_18[1] = local_18[1] - local_8[0xf];
  }
  iVar1 = FUN_004481b8();
  if (iVar1 < local_8[0xe] + local_18[0]) {
    local_18[0] = FUN_004481b8();
    local_18[0] = local_18[0] - local_8[0xe];
  }
  iVar1 = FUN_004481a0();
  if (local_18[0] < iVar1) {
    local_18[0] = FUN_004481a0();
  }
  iVar1 = FUN_00448194();
  if (local_18[3] < iVar1) {
    local_18[3] = FUN_00448194();
  }
  uFlags = 0x50;
  iVar1 = local_8[0xf];
  cx = local_8[0xe];
  hWndInsertAfter = (HWND)0xffffffff;
  X = local_18[0];
  Y = local_18[1];
  hWnd = (HWND)FUN_00432394(local_8);
  SetWindowPos(hWnd,hWndInsertAfter,X,Y,cx,iVar1,uFlags);
  (**(code **)(*local_8 + 0x74))();
  *in_FS_OFFSET = uStack_30;
  *(undefined1 *)(local_8 + 0x7e) = 0;
  return;
}

