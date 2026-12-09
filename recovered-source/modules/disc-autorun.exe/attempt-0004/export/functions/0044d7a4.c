/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d7a4 FUN_0044d7a4
 * Signature and identifiers may be inferred. Body: 0044d7a4-0044d92c;0044d934-0044d93a
 * Decompiler message: 
 */

void FUN_0044d7a4(int *param_1)

{
  longlong lVar1;
  char cVar2;
  HDC hdc;
  HGDIOBJ pvVar3;
  int *piVar4;
  int iVar5;
  HWND hWnd;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int y;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  int cx;
  int cy;
  UINT uFlags;
  undefined4 uStack_74;
  tagTEXTMETRICA local_5c;
  int local_24;
  int local_20;
  HDWP local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  if ((*(int *)(param_1[0x7e] + 8) != 0) && ((char)param_1[0x82] == '\0')) {
    hdc = GetDC((HWND)0x0);
    pvVar3 = (HGDIOBJ)FUN_00416ebc(param_1[0x16]);
    uStack_74 = 0x44d7e4;
    pvVar3 = SelectObject(hdc,pvVar3);
    uStack_74 = 0x44d7f0;
    GetTextMetricsA(hdc,&local_5c);
    uStack_74 = 0x44d7f7;
    SelectObject(hdc,pvVar3);
    uStack_74 = 0x44d7ff;
    ReleaseDC((HWND)0x0,hdc);
    local_c = param_1[0x81];
    local_8 = (*(int *)(param_1[0x7e] + 8) + local_c + -1) / local_c;
    local_c = (param_1[0xe] + -10) / local_c;
    local_18 = (param_1[0xf] - local_5c.tmHeight) + -5;
    local_10 = local_18 / local_8;
    local_14 = local_18 % local_8 >> 1;
    if (local_14 < 0) {
      local_14 = local_14 + (uint)((local_18 % local_8 & 1U) != 0);
    }
    local_14 = local_14 + local_5c.tmHeight + 1;
    local_1c = BeginDeferWindowPos(*(int *)(param_1[0x7e] + 8));
    uStack_74 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_74;
    if (-1 < *(int *)(param_1[0x7e] + 8) + -1) {
      local_18 = 0;
      local_24 = *(int *)(param_1[0x7e] + 8);
      do {
        piVar4 = (int *)FUN_0040f860((undefined4 *)param_1[0x7e],local_18);
        (**(code **)(*piVar4 + 0x68))(piVar4,*(undefined1 *)((int)param_1 + 0x4f));
        lVar1 = (longlong)(local_18 / local_8) * (longlong)local_c;
        local_20 = (int)lVar1 + 8;
        cVar2 = FUN_00403020(piVar4,(int)((ulonglong)lVar1 >> 0x20),extraout_ECX);
        if (cVar2 != '\0') {
          iVar5 = FUN_0042bd20(param_1);
          local_20 = (iVar5 - local_20) - local_c;
        }
        uFlags = 0x14;
        y = (local_18 % local_8) * local_10 + local_14;
        hWndInsertAfter = (HWND)0x0;
        iVar5 = local_20;
        cx = local_c;
        cy = local_10;
        hWnd = (HWND)FUN_00432394(piVar4);
        local_1c = DeferWindowPos(local_1c,hWnd,hWndInsertAfter,iVar5,y,cx,cy,uFlags);
        FUN_0042c1d4(piVar4,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX_00);
        local_18 = local_18 + 1;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
    *in_FS_OFFSET = uStack_74;
    uStack_74 = 0x44d92c;
    EndDeferWindowPos(local_1c);
    return;
  }
  return;
}

