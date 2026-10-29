/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a740 reviewed_launcher_0041a740
 * Signature and identifiers may be inferred. Body: 0041a740-0041a7a0
 * Decompiler message: 
 */

int reviewed_launcher_0041a740(int param_1)

{
  int iVar1;
  int iStack_20;
  int iStack_18;
  
  if (*(int *)(param_1 + 0x20) == 0) {
    FUN_0041a7f8(param_1);
  }
  iVar1 = *(int *)(param_1 + 0x20);
  if (*(short *)(iVar1 + 0x18) == 0) {
    if (*(HENHMETAFILE *)(iVar1 + 8) == (HENHMETAFILE)0x0) {
      iVar1 = *(int *)(iVar1 + 0x1c);
    }
    else {
      GetEnhMetaFileHeader(*(HENHMETAFILE *)(iVar1 + 8),100,(LPENHMETAHEADER)&stack0xffffff98);
      iVar1 = MulDiv(*(int *)(iVar1 + 0xc),iStack_20,iStack_18 * 100);
    }
  }
  else {
    iVar1 = MulDiv(*(int *)(iVar1 + 0xc),DAT_0047d654,0x9ec);
  }
  return iVar1;
}

