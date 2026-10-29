/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041b308 FUN_0041b308
 * Signature and identifiers may be inferred. Body: 0041b308-0041b39b;0041b3a3-0041b3a6
 * Decompiler message: 
 */

void FUN_0041b308(int *param_1)

{
  HDC hdc;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (param_1[1] != 0) {
    puStack_10 = (undefined1 *)0x41b325;
    FUN_00417acc((int)param_1);
    puStack_14 = &LAB_0041b39c;
    uStack_18 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_18;
    puStack_10 = &stack0xfffffffc;
    if ((HGDIOBJ)param_1[0x17] != (HGDIOBJ)0x0) {
      puStack_10 = &stack0xfffffffc;
      SelectObject((HDC)param_1[1],(HGDIOBJ)param_1[0x17]);
    }
    if ((HPALETTE)param_1[0x18] != (HPALETTE)0x0) {
      SelectPalette((HDC)param_1[1],(HPALETTE)param_1[0x18],-1);
    }
    hdc = (HDC)param_1[1];
    FUN_00417fa4(param_1,0);
    DeleteDC(hdc);
    FUN_0040fc34(DAT_0047b5c4,(int)param_1);
    *in_FS_OFFSET = uStack_18;
    puStack_10 = (undefined1 *)0x41b3a3;
    puStack_14 = (undefined1 *)0x41b39b;
    FUN_00417e1c((int)param_1);
    return;
  }
  return;
}

