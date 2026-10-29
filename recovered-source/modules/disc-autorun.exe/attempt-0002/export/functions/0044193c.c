/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044193c FUN_0044193c
 * Signature and identifiers may be inferred. Body: 0044193c-004419a7;004419c1-004419de
 * Decompiler message: 
 */

void FUN_0044193c(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  DWORD dwThreadId;
  undefined4 *in_FS_OFFSET;
  WNDENUMPROC lpfn;
  LPARAM lParam;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  uVar2 = DAT_0047b934;
  uVar1 = DAT_0047b928;
  puStack_20 = &stack0xfffffffc;
  puStack_2c = &stack0xfffffffc;
  DAT_0047b934 = 0;
  puStack_24 = &LAB_004419df;
  local_28 = *in_FS_OFFSET;
  DAT_0047b928 = param_1;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_004419a8;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  lParam = 0;
  lpfn = (WNDENUMPROC)&LAB_004418ec;
  dwThreadId = GetCurrentThreadId();
  EnumThreadWindows(dwThreadId,lpfn,lParam);
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  DAT_0047b934 = uVar2;
  DAT_0047b928 = uVar1;
  return;
}

