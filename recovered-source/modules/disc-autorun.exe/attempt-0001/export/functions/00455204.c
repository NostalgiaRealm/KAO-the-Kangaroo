/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455204 FUN_00455204
 * Signature and identifiers may be inferred. Body: 00455204-004552ee
 * Decompiler message: 
 */

void FUN_00455204(int *param_1)

{
  int iVar1;
  HWND hWnd;
  LRESULT LVar2;
  WPARAM WVar3;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  undefined4 *puVar4;
  undefined4 **ppuVar5;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  byte *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  WPARAM local_30;
  undefined1 local_2c;
  undefined4 *local_28;
  undefined4 local_24 [5];
  undefined4 local_10;
  int local_8;
  
  puStack_50 = &stack0xfffffffc;
  local_28 = (undefined4 *)0x0;
  local_3c = 0;
  local_40 = (byte *)0x0;
  puStack_54 = &LAB_004552ef;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_24[0] = 2;
  iVar1 = (**(code **)(*(int *)param_1[0x84] + 0x14))();
  if (-1 < iVar1 + -1) {
    WVar3 = 0;
    local_8 = iVar1;
    do {
      local_10 = (**(code **)(*param_1 + 0xbc))(param_1,WVar3);
      puVar4 = local_24;
      Msg = 0x1306;
      wParam = WVar3;
      hWnd = (HWND)FUN_00432394(param_1);
      LVar2 = SendMessageA(hWnd,Msg,wParam,(LPARAM)puVar4);
      if (LVar2 == 0) {
        ppuVar5 = &local_28;
        (**(code **)(*(int *)param_1[0x84] + 0xc))((int *)param_1[0x84],WVar3,&local_3c);
        local_38 = local_3c;
        local_34 = 0xb;
        local_2c = 0;
        puVar4 = &local_38;
        local_30 = WVar3;
        FUN_0040545c((undefined4 *)PTR_PTR_0047cd10,(int *)&local_40);
        FUN_00408e40(local_40,puVar4,1,(int *)ppuVar5);
        FUN_00454400(local_28);
      }
      WVar3 = WVar3 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  FUN_0045519c(param_1);
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_004552f6;
  puStack_54 = (undefined1 *)0x4552e6;
  FUN_00403b0c((int *)&local_40,2);
  puStack_54 = (undefined1 *)0x4552ee;
  FUN_00403ae8((int *)&local_28);
  return;
}

