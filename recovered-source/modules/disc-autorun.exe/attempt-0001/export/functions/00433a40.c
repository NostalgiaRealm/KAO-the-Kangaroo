/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433a40 FUN_00433a40
 * Signature and identifiers may be inferred. Body: 00433a40-00433aff;00433b07-00433b0b
 * Decompiler message: 
 */

void FUN_00433a40(int param_1)

{
  UINT flags;
  int cx;
  HICON pHVar1;
  undefined4 *in_FS_OFFSET;
  int cy;
  undefined4 uVar2;
  int cInitial;
  int cGrow;
  POINT local_10;
  HIMAGELIST local_8;
  
  if (*(short *)(param_1 + 0x60) != -1) {
    cGrow = 1;
    cInitial = 0xe;
    flags = (**(code **)PTR_DAT_0047cb48)();
    cy = 0xd;
    cx = (**(code **)PTR_DAT_0047cb48)();
    local_8 = ImageList_Create(cx,cy,flags,cInitial,cGrow);
    uVar2 = *in_FS_OFFSET;
    *in_FS_OFFSET = &stack0xffffffd8;
    pHVar1 = (HICON)FUN_00448620(*(int *)PTR_DAT_0047cdc4,(int)*(short *)(param_1 + 0x60));
    FUN_0041e664(local_8,pHVar1);
    pHVar1 = (HICON)FUN_00448620(*(int *)PTR_DAT_0047cdc4,(int)*(short *)(param_1 + 0x60));
    FUN_0041e664(local_8,pHVar1);
    ImageList_SetDragCursorImage(local_8,0,0,0);
    ImageList_GetDragImage((POINT *)0x0,&local_10);
    ImageList_SetDragCursorImage(local_8,1,local_10.x,local_10.y);
    *in_FS_OFFSET = uVar2;
    ImageList_Destroy(local_8);
    return;
  }
  return;
}

