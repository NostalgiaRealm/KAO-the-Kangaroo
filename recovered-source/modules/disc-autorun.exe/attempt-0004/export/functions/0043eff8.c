/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043eff8 reviewed_launcher_0043eff8
 * Signature and identifiers may be inferred. Body: 0043eff8-0043f0ab
 * Decompiler message: 
 */

void reviewed_launcher_0043eff8(int *param_1,int param_2,int param_3)

{
  uint uVar1;
  HMENU hMenu;
  int nReserved;
  HWND hWnd;
  RECT *prcRect;
  int iStack_18;
  int iStack_14;
  
  FUN_0040edd0(param_2,param_3,&iStack_18);
  param_1[0x12] = iStack_18;
  param_1[0x13] = iStack_14;
  FUN_0043ef64(param_1);
  (**(code **)(*param_1 + 0x3c))(param_1,param_1);
  FUN_0043d464(param_1[10],'\0');
  FUN_0043d934(param_1[10],'\0');
  FUN_0043af14((int *)param_1[10]);
  FUN_0043e218(param_1);
  uVar1 = FUN_0043efac((int)param_1);
  uVar1 = (uint)(*(ushort *)
                  (&DAT_0047b90c + (uint)*(byte *)(param_1 + 0x14) * 2 + (uVar1 & 0x7f) * 6) |
                *(ushort *)(&DAT_0047b918 + (uint)*(byte *)(param_1 + 0x16) * 2)) |
          (uint)*(byte *)((int)param_1 + 0x59) << 10;
  prcRect = (RECT *)0x0;
  hWnd = *(HWND *)(DAT_0047d7c0 + 0x10);
  nReserved = 0;
  hMenu = (HMENU)FUN_0043aff8(param_1[10]);
  TrackPopupMenu(hMenu,uVar1,param_2,param_3,nReserved,hWnd,prcRect);
  return;
}

