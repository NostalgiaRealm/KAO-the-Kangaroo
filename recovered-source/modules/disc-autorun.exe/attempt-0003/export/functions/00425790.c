/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425790 reviewed_launcher_00425790
 * Signature and identifiers may be inferred. Body: 00425790-00425802
 * Decompiler message: 
 */

void reviewed_launcher_00425790(int param_1,WPARAM param_2,undefined *param_3)

{
  undefined *lParam;
  HWND hWnd;
  LRESULT LVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *puStack_8;
  
  puStack_18 = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_00425803;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  lParam = FUN_00403f2c(param_3);
  Msg = 0x14a;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  LVar1 = SendMessageA(hWnd,Msg,param_2,(LPARAM)lParam);
  if (LVar1 < 0) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047cad4,(int *)&puStack_8);
    piVar2 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',puStack_8);
    FUN_0040359c(piVar2);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0042580a;
  puStack_1c = (undefined1 *)0x425802;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

