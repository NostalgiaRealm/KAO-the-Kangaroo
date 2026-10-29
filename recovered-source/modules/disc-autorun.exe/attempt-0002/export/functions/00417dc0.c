/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417dc0 FUN_00417dc0
 * Signature and identifiers may be inferred. Body: 00417dc0-00417e0b
 * Decompiler message: 
 */

void FUN_00417dc0(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d680);
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  if (*(int *)(param_1 + 0x50) == 0) {
    FUN_00417acc(param_1);
  }
  *in_FS_OFFSET = uStackY_18;
  uStackY_18 = 0x417e0b;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d680);
  return;
}

