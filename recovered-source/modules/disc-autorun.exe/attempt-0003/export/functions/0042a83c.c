/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a83c FUN_0042a83c
 * Signature and identifiers may be inferred. Body: 0042a83c-0042a9e5;0042a9fc-0042aa02
 * Decompiler message: 
 */

void FUN_0042a83c(int *param_1,char param_2,undefined4 param_3)

{
  undefined4 uVar1;
  HWND hWnd;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  LPRECT lpRect;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int local_24 [2];
  int local_1c;
  int local_18;
  tagPOINT local_14;
  int *local_c;
  char local_5;
  
  bVar5 = 0;
  puStack_34 = &stack0xfffffffc;
  puStack_38 = &LAB_0042a9e6;
  uStack_3c = *in_FS_OFFSET;
  DAT_0047d758 = param_1;
  *in_FS_OFFSET = &uStack_3c;
  local_c = (int *)0x0;
  DAT_0047d760 = 0;
  local_5 = param_2;
  if (*(char *)((int)param_1 + 0x8b) == '\0') {
    puStack_34 = &stack0xfffffffc;
    FUN_00403020(param_1,&local_c,param_3);
    if (DAT_0047d758 == (int *)0x0) {
      *in_FS_OFFSET = uStack_3c;
      return;
    }
    if (local_c == (int *)0x0) {
      local_c = (int *)FUN_00429b38((int *)&PTR_FUN_00427780,'\x01',(int)param_1);
      DAT_0047d760 = 1;
    }
  }
  else {
    FUN_00403020(param_1,&local_c,param_3);
    if (DAT_0047d758 == (int *)0x0) {
      *in_FS_OFFSET = uStack_3c;
      return;
    }
    if (local_c == (int *)0x0) {
      local_c = FUN_00429c44((int *)&PTR_FUN_00427808,'\x01',(int)param_1);
      DAT_0047d760 = 1;
    }
    piVar3 = (int *)local_c[0xe];
    uVar1 = FUN_00402fbc(piVar3,(int)&LAB_00428794);
    if ((char)uVar1 == '\0') {
      piVar3 = (int *)local_c[0xe];
      if ((piVar3[9] == 0) && (uVar1 = FUN_00402fbc(piVar3,(int)&LAB_00428794), (char)uVar1 == '\0')
         ) {
        GetCursorPos(&local_14);
        local_c[0x11] = local_14.x;
        local_c[0x12] = local_14.y;
      }
      else {
        FUN_0040edd0(0,0,local_24);
        FUN_0042be34(piVar3,local_24,&local_1c);
        local_c[0x11] = local_1c;
        local_c[0x12] = local_18;
      }
      FUN_0040edd0(local_c[0x11] + *(int *)(local_c[0xe] + 0x38),
                   local_c[0x12] + *(int *)(local_c[0xe] + 0x3c),&local_1c);
      local_c[0x13] = local_1c;
      local_c[0x14] = local_18;
    }
    else {
      lpRect = (LPRECT)(local_c + 0x11);
      hWnd = (HWND)FUN_00432394(piVar3);
      GetWindowRect(hWnd,lpRect);
    }
    piVar3 = local_c + 0x11;
    piVar4 = local_c + 0x17;
    for (iVar2 = 4; iVar2 != 0; iVar2 = iVar2 + -1) {
      *piVar4 = *piVar3;
      piVar3 = piVar3 + (uint)bVar5 * -2 + 1;
      piVar4 = piVar4 + (uint)bVar5 * -2 + 1;
    }
  }
  FUN_0042a6cc(local_c,local_5,param_3);
  *in_FS_OFFSET = uStack_3c;
  return;
}

