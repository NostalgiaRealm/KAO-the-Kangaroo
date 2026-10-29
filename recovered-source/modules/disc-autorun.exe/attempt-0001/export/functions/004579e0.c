/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004579e0 FUN_004579e0
 * Signature and identifiers may be inferred. Body: 004579e0-00457b47
 * Decompiler message: 
 */

void FUN_004579e0(int param_1,WPARAM param_2,undefined4 param_3)

{
  HWND pHVar1;
  LRESULT LVar2;
  undefined *lParam;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  undefined4 *in_FS_OFFSET;
  UINT UVar7;
  WPARAM WVar8;
  undefined4 *puVar9;
  LPARAM LVar10;
  WPARAM *lParam_00;
  undefined **ppuVar11;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 *local_24;
  byte *local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined *local_14;
  WPARAM local_10;
  WPARAM local_c;
  undefined4 local_8;
  
  puStack_34 = &stack0xfffffffc;
  local_24 = (undefined4 *)0x0;
  local_20 = (byte *)0x0;
  local_14 = (undefined *)0x0;
  puStack_38 = &LAB_00457b48;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = param_3;
  if ((int)param_2 < 0) goto LAB_00457b25;
  LVar10 = 0;
  UVar7 = 0xbb;
  WVar8 = param_2;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  local_10 = SendMessageA(pHVar1,UVar7,WVar8,LVar10);
  if ((int)local_10 < 0) {
    LVar10 = 0;
    WVar8 = param_2 - 1;
    UVar7 = 0xbb;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    WVar8 = SendMessageA(pHVar1,UVar7,WVar8,LVar10);
    local_10 = WVar8;
    if ((int)WVar8 < 0) goto LAB_00457b25;
    LVar10 = 0;
    UVar7 = 0xc1;
    pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    LVar2 = SendMessageA(pHVar1,UVar7,WVar8,LVar10);
    if (LVar2 == 0) goto LAB_00457b25;
    local_10 = local_10 + LVar2;
    pcVar6 = "\r\n%s";
  }
  else {
    pcVar6 = "%s\r\n";
  }
  local_c = local_10;
  lParam_00 = &local_10;
  WVar8 = 0;
  UVar7 = 0x437;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  SendMessageA(pHVar1,UVar7,WVar8,(LPARAM)lParam_00);
  ppuVar11 = &local_14;
  local_1c = local_8;
  local_18 = 0xb;
  puVar9 = &local_1c;
  FUN_00403ca0((int *)&local_20,pcVar6);
  FUN_00408e40(local_20,puVar9,0,(int *)ppuVar11);
  lParam = FUN_00403f2c(local_14);
  WVar8 = 0;
  UVar7 = 0xc2;
  pHVar1 = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  SendMessageA(pHVar1,UVar7,WVar8,(LPARAM)lParam);
  iVar3 = (**(code **)(**(int **)(param_1 + 0xc) + 0xbc))();
  iVar4 = FUN_00403d68((int)local_14);
  if (iVar3 != iVar4 + local_c) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047ca64,(int *)&local_24);
    piVar5 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',local_24);
    FUN_0040359c(piVar5);
  }
LAB_00457b25:
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00457b4f;
  puStack_38 = (undefined1 *)0x457b3f;
  FUN_00403b0c((int *)&local_24,2);
  puStack_38 = (undefined1 *)0x457b47;
  FUN_00403ae8((int *)&local_14);
  return;
}

