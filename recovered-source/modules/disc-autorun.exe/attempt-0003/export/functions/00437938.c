/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437938 reviewed_launcher_00437938
 * Signature and identifiers may be inferred. Body: 00437938-0043795a
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00437938(int *param_1)

{
  char cVar1;
  
  (**(code **)(*param_1 + 0x44))();
  if (*(char *)((int)param_1 + 0x59) != '\0') {
    cVar1 = reviewed_launcher_00437080(param_1);
    if (cVar1 != '\0') {
      return 1;
    }
  }
  return 0;
}

