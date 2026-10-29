/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004319d0 reviewed_launcher_004319d0
 * Signature and identifiers may be inferred. Body: 004319d0-00431a0c
 * Decompiler message: 
 */

void reviewed_launcher_004319d0(int *param_1)

{
  HWND pHVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  tagPOINT tStack_c;
  
  pHVar1 = GetCapture();
  if (pHVar1 == (HWND)0x0) {
    GetCursorPos(&tStack_c);
    piVar2 = FUN_0042ad20(&tStack_c,0);
    if (param_1 == piVar2) {
      uVar4 = 1;
      iVar3 = FUN_00432394(param_1);
      FUN_0042d260((int)param_1,0x20,iVar3,uVar4);
    }
  }
  return;
}

