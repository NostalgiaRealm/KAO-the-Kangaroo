/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043ceb4 thunk_FUN_0043ceb8
 * Signature and identifiers may be inferred. Body: 0043ceb4-0043ceb5
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043ceb8(int param_1)

{
  int iVar1;
  
  do {
    iVar1 = param_1;
    param_1 = *(int *)(iVar1 + 0x58);
  } while (param_1 != 0);
  return *(undefined4 *)(iVar1 + 100);
}

