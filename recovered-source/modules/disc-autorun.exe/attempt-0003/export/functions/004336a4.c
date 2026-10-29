/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004336a4 reviewed_launcher_004336a4
 * Signature and identifiers may be inferred. Body: 004336a4-00433731
 * Decompiler message: 
 */

void reviewed_launcher_004336a4(int *param_1)

{
  uint uVar1;
  LPCSTR lpchText;
  HDC hdc;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  int cchText;
  tagRECT *lprc;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined *puStack_18;
  tagRECT tStack_14;
  
  puStack_20 = &stack0xfffffffc;
  puStack_18 = (undefined *)0x0;
  puStack_24 = &LAB_00433732;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  (**(code **)(*param_1 + 0x40))(param_1,&tStack_14);
  tStack_14.left = tStack_14.left + 2;
  tStack_14.top = tStack_14.top + 2;
  FUN_00416ea8(*(int **)(param_1[0x7c] + 0xc),-0x7fffffe9,extraout_ECX);
  uVar1 = FUN_0042e1e8((int)param_1);
  uVar1 = uVar1 | 0x810;
  lprc = &tStack_14;
  cchText = -1;
  FUN_0042c2bc((int)param_1,(int *)&puStack_18);
  lpchText = FUN_00403f2c(puStack_18);
  hdc = (HDC)FUN_00417f24((int *)param_1[0x7c]);
  DrawTextA(hdc,lpchText,cchText,lprc,uVar1);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00433739;
  puStack_24 = (undefined1 *)0x433731;
  FUN_00403ae8((int *)&puStack_18);
  return;
}

