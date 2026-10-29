/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417acc FUN_00417acc
 * Signature and identifiers may be inferred. Body: 00417acc-00417af0
 * Decompiler message: 
 */

void FUN_00417acc(int param_1)

{
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d680);
  *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + 1;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d680);
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x38));
  return;
}

