/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457900 reviewed_launcher_00457900
 * Signature and identifiers may be inferred. Body: 00457900-00457952
 * Decompiler message: 
 */

void reviewed_launcher_00457900(int param_1,WPARAM param_2,int *param_3)

{
  HWND hWnd;
  uint uVar1;
  UINT Msg;
  undefined4 *lParam;
  undefined4 uStack_100c;
  
  lParam = &uStack_100c;
  uStack_100c = CONCAT22((short)((uint)param_1 >> 0x10),0x1000);
  Msg = 0xc4;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  uVar1 = SendMessageA(hWnd,Msg,param_2,(LPARAM)lParam);
  if (((&stack0xffffeff2)[uVar1] == '\r') && ((&stack0xffffeff3)[uVar1] == '\n')) {
    uVar1 = uVar1 - 2;
  }
  FUN_00403bd0(param_3,&uStack_100c,uVar1);
  return;
}

