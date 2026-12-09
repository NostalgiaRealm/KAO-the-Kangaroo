/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004247a2 gap_routine_004247a2
 * Signature and identifiers may be inferred. Body: 004247a2-00424820
 * Decompiler message: 
 */

void gap_routine_004247a2(int *param_1,char param_2)

{
  bool bVar1;
  uint wParam;
  HWND hWnd;
  undefined *puVar2;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  LPARAM lParam;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined1 *puStack_10;
  undefined *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (undefined *)0x0;
  puStack_14 = &UNK_00424821;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (param_2 != *(char *)((int)param_1 + 0x1f5)) {
    *(char *)((int)param_1 + 0x1f5) = param_2;
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      lParam = 0;
      wParam = (uint)*(byte *)((int)param_1 + 0x1f5);
      Msg = 0xcc;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,wParam,lParam);
      FUN_0042c2bc((int)param_1,(int *)&puStack_8);
      puVar2 = FUN_00403f2c(puStack_8);
      FUN_0042c298((int)param_1,puVar2);
    }
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &UNK_00424828;
  puStack_14 = (undefined *)0x424820;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

