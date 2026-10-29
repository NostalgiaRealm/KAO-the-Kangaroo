/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ab84 reviewed_launcher_0041ab84
 * Signature and identifiers may be inferred. Body: 0041ab84-0041abf4
 * Decompiler message: 
 */

void reviewed_launcher_0041ab84(int *param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iStack_20;
  int iStack_18;
  
  if (param_1[8] == 0) {
    FUN_0041a7f8((int)param_1);
  }
  iVar1 = param_1[8];
  if (*(short *)(iVar1 + 0x18) == 0) {
    if (*(HENHMETAFILE *)(iVar1 + 8) == (HENHMETAFILE)0x0) {
      *(int *)(iVar1 + 0x20) = param_2;
    }
    else {
      GetEnhMetaFileHeader(*(HENHMETAFILE *)(iVar1 + 8),100,(LPENHMETAHEADER)&stack0xffffff94);
      iVar1 = MulDiv(param_2,iStack_18 * 100,iStack_20);
      FUN_0041abf8(param_1,iVar1,extraout_ECX);
    }
  }
  else {
    iVar1 = MulDiv(param_2,0x9ec,DAT_0047d654);
    FUN_0041abf8(param_1,iVar1,extraout_ECX_00);
  }
  return;
}

