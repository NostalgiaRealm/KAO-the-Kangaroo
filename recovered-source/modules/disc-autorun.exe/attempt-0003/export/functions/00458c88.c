/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458c88 FUN_00458c88
 * Signature and identifiers may be inferred. Body: 00458c88-00458d3c;00458d44-00458d4a
 * Decompiler message: 
 */

void FUN_00458c88(int *param_1,int param_2)

{
  HWND pHVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  tagRECT *lpRect;
  RECT *lpRect_00;
  BOOL BVar3;
  undefined1 local_34 [4];
  undefined4 local_30;
  int local_2c;
  undefined4 local_28;
  RECT local_24;
  tagRECT local_14;
  
  BVar3 = -1;
  lpRect = &local_14;
  pHVar1 = (HWND)FUN_00432394(param_1);
  BVar3 = GetUpdateRect(pHVar1,lpRect,BVar3);
  if (BVar3 != 0) {
    (**(code **)(*param_1 + 0x40))(param_1,local_34);
    FUN_0040ede8(local_2c + -3,local_30,local_2c,&local_24.left,local_28);
    BVar3 = IntersectRect(&local_14,&local_14,&local_24);
    if (BVar3 != 0) {
      BVar3 = -1;
      lpRect_00 = &local_24;
      pHVar1 = (HWND)FUN_00432394(param_1);
      InvalidateRect(pHVar1,lpRect_00,BVar3);
    }
  }
  if (DAT_0047bc3c != '\0') {
    (**(code **)(*param_1 + 0x74))();
    return;
  }
  DAT_0047bc3c = 1;
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffb4;
  FUN_004303c4(param_1,param_2);
  *in_FS_OFFSET = uVar2;
  DAT_0047bc3c = 0;
  return;
}

