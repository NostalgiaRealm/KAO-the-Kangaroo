/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00432154 reviewed_launcher_00432154
 * Signature and identifiers may be inferred. Body: 00432154-004321b2
 * Decompiler message: 
 */

void reviewed_launcher_00432154(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x24);
  if (iVar1 != 0) {
    if ((char)param_2 == '\0') {
      iVar2 = 0;
    }
    else {
      iVar2 = *(int *)(*(int *)(iVar1 + 0x180) + 8) + -1;
    }
    iVar3 = 0;
    if (*(int *)(iVar1 + 0x134) != 0) {
      iVar3 = *(int *)(*(int *)(iVar1 + 0x134) + 8);
    }
    FUN_0043207c(param_1,iVar2 + iVar3);
    return;
  }
  if (*(HWND *)(param_1 + 0x14c) != (HWND)0x0) {
    SetWindowPos(*(HWND *)(param_1 + 0x14c),(HWND)(uint)*(ushort *)((param_2 & 0x7f) * 2 + 0x47b7ac)
                 ,0,0,0,0,3);
  }
  return;
}

