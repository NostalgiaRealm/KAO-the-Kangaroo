/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446654 reviewed_launcher_00446654
 * Signature and identifiers may be inferred. Body: 00446654-004466e9
 * Decompiler message: 
 */

void reviewed_launcher_00446654(int *param_1,int param_2)

{
  BOOL BVar1;
  int iVar2;
  HWND pHVar3;
  
  if (*(int *)(param_2 + 8) == 1) {
    pHVar3 = (HWND)FUN_00432394(param_1);
    BVar1 = IsIconic(pHVar3);
    if (BVar1 == 0) {
      FUN_00432394(param_1);
      iVar2 = func_0x00406b9c();
      if (iVar2 == 0) {
        *(undefined1 *)(param_1 + 0x85) = 1;
      }
      else {
        *(undefined1 *)(param_1 + 0x85) = 3;
      }
    }
    else {
      *(undefined1 *)(param_1 + 0x85) = 2;
    }
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
    return;
  }
  if (*(int *)(param_2 + 8) == 3) {
    if ((char)param_1[0x85] != '\0') {
      iVar2 = *(int *)((uint)*(byte *)(param_1 + 0x85) * 4 + 0x47b9b8);
      pHVar3 = (HWND)FUN_00432394(param_1);
      ShowWindow(pHVar3,iVar2);
      *(undefined1 *)(param_1 + 0x85) = 0;
      return;
    }
  }
  else {
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
  }
  return;
}

