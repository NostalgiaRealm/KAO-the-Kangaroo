/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425238 FUN_00425238
 * Signature and identifiers may be inferred. Body: 00425238-004252fe
 * Decompiler message: 
 */

void FUN_00425238(int param_1,byte *param_2)

{
  int iVar1;
  int iVar2;
  HWND hWnd;
  LRESULT LVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  UINT Msg;
  WPARAM wParam;
  uint *lParam;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_10;
  uint *local_c;
  uint *local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  local_c = (uint *)0x0;
  local_10 = (undefined4 *)0x0;
  puStack_20 = &LAB_004252ff;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_004081c8(param_2,(int *)&local_8);
  iVar1 = FUN_00403d68((int)local_8);
  iVar2 = FUN_0042c230(*(int *)(param_1 + 0xc));
  uVar5 = iVar1 == iVar2;
  if ((bool)uVar5) {
    FUN_0042c2bc(*(int *)(param_1 + 0xc),(int *)&local_c);
    FUN_00403e78(local_8,local_c);
    if ((bool)uVar5) goto LAB_004252d9;
  }
  wParam = 0;
  Msg = 0xc;
  lParam = local_8;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar3 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar3 == 0) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047cce0,(int *)&local_10);
    piVar4 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_10);
    FUN_0040359c(piVar4);
  }
  FUN_0042d260(*(int *)(param_1 + 0xc),0xb012,0,0);
LAB_004252d9:
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00425306;
  puStack_20 = (undefined1 *)0x4252ee;
  FUN_00403ae8((int *)&local_10);
  puStack_20 = (undefined1 *)0x4252f6;
  FUN_00403ae8((int *)&local_c);
  puStack_20 = (undefined1 *)0x4252fe;
  FUN_00403ae8((int *)&local_8);
  return;
}

