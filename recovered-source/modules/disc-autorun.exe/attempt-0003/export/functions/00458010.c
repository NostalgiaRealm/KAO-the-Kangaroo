/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458010 reviewed_launcher_00458010
 * Signature and identifiers may be inferred. Body: 00458010-004580f3
 * Decompiler message: 
 */

void reviewed_launcher_00458010(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  HWND hWnd;
  int *piVar2;
  WPARAM wParam;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  int ***lParam;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 *puStack_24;
  int **ppiStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int *piStack_14;
  int *piStack_10;
  undefined4 uStack_c;
  int iStack_8;
  
  puStack_2c = &stack0xfffffffc;
  puStack_24 = (undefined4 *)0x0;
  puStack_30 = &LAB_00458111;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  piStack_14 = *(int **)(param_1 + 0x14);
  puVar1 = &stack0xfffffffc;
  iStack_8 = param_1;
  if (piStack_14 == (int *)0x0) {
    puStack_38 = (undefined1 *)0x458051;
    piStack_14 = (int *)FUN_00402e14(*(int **)(*(int *)(param_1 + 0xc) + 0x244),'\x01',0);
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  piStack_10 = piStack_14;
  puStack_3c = &LAB_004580f4;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  ppiStack_20 = &piStack_10;
  puStack_18 = &LAB_00457d5c;
  iStack_1c = 0;
  if (*(char *)(iStack_8 + 0x10) == '\0') {
    wParam = 2;
  }
  else {
    wParam = 1;
  }
  lParam = &ppiStack_20;
  Msg = 0x44a;
  puStack_38 = &stack0xfffffffc;
  uStack_c = param_2;
  hWnd = (HWND)FUN_00432394(*(int **)(iStack_8 + 0xc));
  SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (iStack_1c != 0) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047c9f0,(int *)&puStack_24);
    piVar2 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',puStack_24);
    FUN_0040359c(piVar2);
  }
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_004580fb;
  if (*(int *)(iStack_8 + 0x14) == 0) {
    puStack_3c = (undefined1 *)0x4580f3;
    FUN_00402e44(piStack_14);
  }
  return;
}

