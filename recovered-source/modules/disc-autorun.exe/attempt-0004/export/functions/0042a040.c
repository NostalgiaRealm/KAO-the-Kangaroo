/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a040 FUN_0042a040
 * Signature and identifiers may be inferred. Body: 0042a040-0042a080
 * Decompiler message: 
 */

bool FUN_0042a040(void)

{
  undefined4 uVar1;
  HWND hWnd;
  HWND hWndParent;
  BOOL BVar2;
  int in_stack_00000004;
  
  uVar1 = FUN_00402fbc(*(int **)(in_stack_00000004 + -0x10),(int)&LAB_00428794);
  if ((char)uVar1 != '\0') {
    hWnd = (HWND)FUN_00432394(*(int **)(in_stack_00000004 + -0x14));
    hWndParent = (HWND)FUN_00432394(*(int **)(in_stack_00000004 + -0x10));
    BVar2 = IsChild(hWndParent,hWnd);
    return BVar2 != 0;
  }
  return false;
}

