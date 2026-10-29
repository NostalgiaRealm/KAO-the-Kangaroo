/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455d54 reviewed_launcher_00455d54
 * Signature and identifiers may be inferred. Body: 00455d54-00455da8
 * Decompiler message: 
 */

void reviewed_launcher_00455d54(int *param_1,int param_2,undefined4 param_3)

{
  HWND hWnd;
  int iVar1;
  tagRECT *ptVar2;
  LONG *pLVar3;
  byte bVar4;
  tagRECT tStack_14;
  
  bVar4 = 0;
  ptVar2 = &tStack_14;
  hWnd = (HWND)FUN_00432394(param_1);
  GetWindowRect(hWnd,ptVar2);
  ptVar2 = &tStack_14;
  pLVar3 = (LONG *)(param_2 + 0x44);
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pLVar3 = ptVar2->left;
    ptVar2 = (tagRECT *)((int)ptVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pLVar3 = pLVar3 + (uint)bVar4 * -2 + 1;
  }
  FUN_00403020(param_1,param_2,param_3);
  return;
}

